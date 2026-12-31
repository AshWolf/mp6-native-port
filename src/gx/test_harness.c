/* MP6 native port -- automated-testing harness (mods branch): a tick-indexed
 * video recorder, a control channel a test driver can write commands to, and
 * on-demand screenshots. Everything is env-gated and costs one test per tick
 * when unused. Driver: porting/starlit_ctl.py in the parent project.
 *
 * RECORDER (MP6_RECORD)
 *   MP6_RECORD=<file.mkv|file.mp4>  record the real per-tick frames (never the
 *                        Unlocked-FPS replay presents) through ffmpeg.
 *   MP6_RECORD_STRIDE=<n>  record every n-th tick (default 2: 30 fps of game time).
 *   MP6_RECORD_SCALE=<n>   divide the size by n in ffmpeg (default 1).
 *   MP6_RECORD_CRF=<n>     x264 quality (default 26; lower = better/larger).
 *   MP6_RECORD_FFMPEG=<path>  ffmpeg executable (default "ffmpeg" on PATH).
 *   <file>.csv gets one row per video frame: frame,tick,wall_ms -- video frame
 *   n shows game tick T, whatever the wall-clock pacing was (uncapped, hidden,
 *   slowed by the readback). .mkv survives a crash or a kill; .mp4 is written
 *   fragmented for the same reason.
 *
 * CONTROL CHANNEL (MP6_CONTROL)
 *   MP6_CONTROL=<file>  each tick, new complete lines appended to <file> run as
 *   developer-console commands (include/mp6_console.h), so every console
 *   command works, plus the ones registered here:
 *     pause | resume | step <ticks> | until <text> [maxTicks] | shot <png> [div]
 *     savestate save|load [path] | mark <text> | tick | quit [code]
 *   Each finished command appends "<n>\t<tick>\t<status>\t<command>\t<info>" to
 *   <file>.ack (n = 1-based line number). step and until finish when the game
 *   is paused again; until's info is the event that matched. While paused the
 *   main thread waits inside this hook (frames stop; the window may be marked
 *   unresponsive), still reading the control file, so shot works while paused.
 *
 * The frame readback (aurora-patches/0025, see include/mp6_frame_dump.h) stalls
 * for ~10 ms at 1280x960, so a recording slows a 60 Hz run a little; because
 * the video is indexed by tick, that never changes what a frame shows.
 *
 * HOST STATICS: all statics here describe this process's debug session (pipe
 * and file handles, buffers, the command table entries), never game state; the
 * file is in tools/build.py's HOST_STATE_SECTION_SOURCES like frame_dump.c. */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mp6_exit.h"
#include "mp6_host_section.h"

#if defined(MP6_HEADLESS_BUILD) || defined(__ANDROID__) || defined(__EMSCRIPTEN__)

void mp6_test_harness_tick(void) {}
void mp6_test_harness_event(const char *text) { (void)text; }

#else

#include "host.h"
#include "mp6_console.h"
#include "mp6_events.h"
#include "mp6_savestate.h"

#ifdef _WIN32
/* Not _popen: it runs cmd.exe, which opens a visible console from this GUI exe (one per test
 * run, stealing focus). The host helper starts ffmpeg directly with CREATE_NO_WINDOW. */
#define popen(cmd, mode) mp6_host_popen_hidden_wb(cmd)
#define pclose(f) mp6_host_pclose_hidden(f)
#endif

extern long mp6_tick_count;
extern unsigned int aurora_gx_debug_capture_present_frame(void *out, unsigned int outCapacity,
                                                          unsigned int rectX, unsigned int rectY,
                                                          unsigned int rectW, unsigned int rectH,
                                                          unsigned int *outSrcWidth,
                                                          unsigned int *outSrcHeight,
                                                          unsigned int *outWidth,
                                                          unsigned int *outHeight,
                                                          unsigned int *outFormat);

/* ---- frame readback ---- */

static unsigned char *s_buf;
static unsigned int s_bufBytes;
static unsigned int s_frameW, s_frameH, s_frameFmt; /* last capture */

/* Reads the frame just presented into s_buf (w*h*4). Returns 1 on success. */
static int th_capture(void)
{
    unsigned int srcW = 0, srcH = 0, w = 0, h = 0, fmt = 0;
    unsigned int need = aurora_gx_debug_capture_present_frame(NULL, 0, 0, 0, 0, 0, &srcW, &srcH, &w, &h, &fmt);
    if (need == 0 || w == 0 || h == 0) return 0;
    if (need > s_bufBytes) {
        unsigned char *p = (unsigned char *)realloc(s_buf, need);
        if (p == NULL) return 0;
        s_buf = p;
        s_bufBytes = need;
    }
    if (aurora_gx_debug_capture_present_frame(s_buf, s_bufBytes, 0, 0, 0, 0, &srcW, &srcH, &w, &h, &fmt) == 0) {
        return 0;
    }
    s_frameW = w;
    s_frameH = h;
    s_frameFmt = fmt;
    return 1;
}

static int th_fmt_is_bgra(unsigned int fmt) { return fmt == 3 || fmt == 4; }

/* ---- PNG writer (stored deflate: no compression library needed) ---- */

static unsigned int s_crcTable[256];

static unsigned int th_crc(unsigned int crc, const unsigned char *p, size_t n)
{
    size_t i;
    if (s_crcTable[1] == 0) {
        unsigned int c, k;
        int j;
        for (k = 0; k < 256; k++) {
            c = k;
            for (j = 0; j < 8; j++) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            s_crcTable[k] = c;
        }
    }
    for (i = 0; i < n; i++) crc = s_crcTable[(crc ^ p[i]) & 0xff] ^ (crc >> 8);
    return crc;
}

static void th_be32(unsigned char *p, unsigned int v)
{
    p[0] = (unsigned char)(v >> 24); p[1] = (unsigned char)(v >> 16);
    p[2] = (unsigned char)(v >> 8);  p[3] = (unsigned char)v;
}

static void th_chunk(FILE *f, const char *type, const unsigned char *data, unsigned int len)
{
    unsigned char hdr[8];
    unsigned char tail[4];
    unsigned int crc;
    th_be32(hdr, len);
    memcpy(hdr + 4, type, 4);
    fwrite(hdr, 1, 8, f);
    if (len) fwrite(data, 1, len, f);
    crc = th_crc(0xffffffffu, (const unsigned char *)type, 4);
    if (len) crc = th_crc(crc, data, len);
    th_be32(tail, crc ^ 0xffffffffu);
    fwrite(tail, 1, 4, f);
}

/* Writes s_buf (as last captured) to an RGB PNG, point-downscaled by div. */
static int th_write_png(const char *path, int div)
{
    unsigned int w, h, x, y, rowBytes, rawBytes, blocks, zBytes, pos, a = 1, b = 0;
    unsigned char *z;
    unsigned char ihdr[13];
    FILE *f;
    int bgra = th_fmt_is_bgra(s_frameFmt);

    if (div < 1) div = 1;
    w = s_frameW / (unsigned)div;
    h = s_frameH / (unsigned)div;
    if (w == 0 || h == 0) return 0;
    rowBytes = 1 + w * 3;
    rawBytes = rowBytes * h;
    blocks = (rawBytes + 65534) / 65535;
    zBytes = 2 + rawBytes + blocks * 5 + 4;
    z = (unsigned char *)malloc(zBytes);
    if (z == NULL) return 0;
    z[0] = 0x78; z[1] = 0x01;
    pos = 2;
    {
        /* Build the filtered scanlines into place, block by block. */
        unsigned char *raw = (unsigned char *)malloc(rawBytes);
        unsigned int done = 0;
        if (raw == NULL) { free(z); return 0; }
        for (y = 0; y < h; y++) {
            unsigned char *row = raw + y * rowBytes;
            const unsigned char *src = s_buf + (size_t)(y * (unsigned)div) * s_frameW * 4;
            row[0] = 0;
            for (x = 0; x < w; x++) {
                const unsigned char *px = src + (size_t)(x * (unsigned)div) * 4;
                row[1 + x * 3 + 0] = bgra ? px[2] : px[0];
                row[1 + x * 3 + 1] = px[1];
                row[1 + x * 3 + 2] = bgra ? px[0] : px[2];
            }
        }
        for (x = 0; x < rawBytes; x++) {
            a = (a + raw[x]) % 65521u;
            b = (b + a) % 65521u;
        }
        while (done < rawBytes) {
            unsigned int n = rawBytes - done;
            if (n > 65535) n = 65535;
            z[pos++] = (done + n == rawBytes) ? 1 : 0;
            z[pos++] = (unsigned char)(n & 0xff);
            z[pos++] = (unsigned char)(n >> 8);
            z[pos++] = (unsigned char)(~n & 0xff);
            z[pos++] = (unsigned char)((~n >> 8) & 0xff);
            memcpy(z + pos, raw + done, n);
            pos += n;
            done += n;
        }
        free(raw);
    }
    th_be32(z + pos, (b << 16) | a);
    pos += 4;

    f = fopen(path, "wb");
    if (f == NULL) { free(z); return 0; }
    fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
    th_be32(ihdr, w);
    th_be32(ihdr + 4, h);
    ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
    th_chunk(f, "IHDR", ihdr, 13);
    th_chunk(f, "IDAT", z, pos);
    th_chunk(f, "IEND", NULL, 0);
    fclose(f);
    free(z);
    return 1;
}

/* ---- recorder ---- */

static int s_recState = -2; /* -2 unparsed, -1 off, 0 waiting for first frame, 1 running, 2 failed */
static char s_recPath[900];
static int s_recStride = 2, s_recScale = 1, s_recCrf = 26;
static FILE *s_recPipe, *s_recCsv;
static unsigned int s_recW, s_recH, s_recFrames;
static uint64_t s_recStartNs;

static int th_env_int(const char *name, int fallback, int lo, int hi)
{
    const char *v = getenv(name);
    int n;
    if (v == NULL || v[0] == '\0') return fallback;
    n = atoi(v);
    return (n < lo || n > hi) ? fallback : n;
}

static void th_rec_close(void)
{
    if (s_recPipe != NULL) {
        pclose(s_recPipe);
        s_recPipe = NULL;
        printf("[RECORD] closed '%s' after %u frames\n", s_recPath, s_recFrames);
        fflush(stdout);
    }
    if (s_recCsv != NULL) {
        fclose(s_recCsv);
        s_recCsv = NULL;
    }
}

static void th_rec_parse(void)
{
    const char *path = getenv("MP6_RECORD");
    if (path == NULL || path[0] == '\0' || strlen(path) >= sizeof(s_recPath)) {
        s_recState = -1;
        return;
    }
    strcpy(s_recPath, path);
    s_recStride = th_env_int("MP6_RECORD_STRIDE", 2, 1, 600);
    s_recScale = th_env_int("MP6_RECORD_SCALE", 1, 1, 16);
    s_recCrf = th_env_int("MP6_RECORD_CRF", 26, 0, 51);
    s_recState = 0;
}

static void th_rec_start(void)
{
    char cmd[2400];
    char csvPath[920];
    const char *ffmpeg = getenv("MP6_RECORD_FFMPEG");
    size_t len = strlen(s_recPath);
    int mp4 = len > 4 && (strcmp(s_recPath + len - 4, ".mp4") == 0 || strcmp(s_recPath + len - 4, ".MP4") == 0);
    int fps = 60 / s_recStride;

    if (ffmpeg == NULL || ffmpeg[0] == '\0') ffmpeg = "ffmpeg";
    if (fps < 1) fps = 1;
    s_recW = s_frameW;
    s_recH = s_frameH;
    /* On Windows a CreateProcess command line: no cmd.exe in between (see popen above), so no
     * extra outer quotes. */
    snprintf(cmd, sizeof(cmd),
             "\"%s\" -hide_banner -loglevel error -y -f rawvideo -pix_fmt %s -s %ux%u -r %d -i - -an "
             "-vf scale=trunc(iw/%d/2)*2:trunc(ih/%d/2)*2 -c:v libx264 -preset veryfast -crf %d "
             "-pix_fmt yuv420p %s \"%s\"",
             ffmpeg, th_fmt_is_bgra(s_frameFmt) ? "bgra" : "rgba", s_recW, s_recH, fps, s_recScale,
             s_recScale, s_recCrf, mp4 ? "-movflags +frag_keyframe+empty_moov" : "", s_recPath);
    s_recPipe = popen(cmd, "wb");
    if (s_recPipe == NULL) {
        printf("[RECORD] could not start ffmpeg (%s) -- recording off\n", ffmpeg);
        fflush(stdout);
        s_recState = 2;
        return;
    }
    snprintf(csvPath, sizeof(csvPath), "%s.csv", s_recPath);
    s_recCsv = fopen(csvPath, "w");
    if (s_recCsv != NULL) fprintf(s_recCsv, "frame,tick,wall_ms\n");
    s_recStartNs = mp6_host_monotonic_ns();
    s_recState = 1;
    mp6_at_exit(th_rec_close);
    printf("[RECORD] recording %ux%u every %d ticks (%d fps of game time) to '%s'\n", s_recW, s_recH,
           s_recStride, fps, s_recPath);
    fflush(stdout);
}

static void th_rec_tick(void)
{
    if (s_recState == -2) th_rec_parse();
    if (s_recState < 0 || s_recState == 2) return;
    if (mp6_tick_count % s_recStride != 0) return;
    if (!th_capture()) return;
    if (s_recState == 0) {
        th_rec_start();
        if (s_recState != 1) return;
    }
    if (s_frameW != s_recW || s_frameH != s_recH) {
        static int warned;
        if (!warned) {
            warned = 1;
            printf("[RECORD] frame size changed to %ux%u (recording %ux%u) -- skipping such frames\n",
                   s_frameW, s_frameH, s_recW, s_recH);
            fflush(stdout);
        }
        return;
    }
    if (fwrite(s_buf, 1, (size_t)s_recW * s_recH * 4, s_recPipe) != (size_t)s_recW * s_recH * 4) {
        printf("[RECORD] ffmpeg stopped taking frames -- recording off\n");
        fflush(stdout);
        th_rec_close();
        s_recState = 2;
        return;
    }
    if (s_recCsv != NULL) {
        fprintf(s_recCsv, "%u,%ld,%llu\n", s_recFrames, mp6_tick_count,
                (unsigned long long)((mp6_host_monotonic_ns() - s_recStartNs) / 1000000u));
        if ((s_recFrames & 31) == 0) fflush(s_recCsv);
    }
    s_recFrames++;
}

/* ---- control channel ---- */

enum { WAIT_NONE, WAIT_STEP, WAIT_UNTIL };

static int s_ctlState = -2; /* -2 unparsed, -1 off, 1 on */
static char s_ctlPath[900];
static char s_ackPath[920];
static long s_ctlOffset;
static char s_ctlPartial[1024];
static int s_ctlLineNo;
static int s_inHook;
static int s_paused;
static int s_wait = WAIT_NONE;
static long s_waitLeft;          /* step: ticks left; until: ticks before giving up (-1 = never) */
static char s_untilText[160];
static int s_waitLine;
static char s_waitCmd[256];
static int s_curLine;            /* line number of the command being run */
static char s_curCmd[256];
static char s_curStatus[16];
static char s_curInfo[256];
static int s_curDeferred;        /* the command finishes later (step/until) */
static char s_shotPending[900];
static int s_shotDiv = 1;
static int s_quitPending = -1;

static void th_ack(int line, const char *status, const char *cmd, const char *info)
{
    FILE *f;
    if (s_ctlState != 1) return;
    f = fopen(s_ackPath, "a");
    if (f == NULL) return;
    fprintf(f, "%d\t%ld\t%s\t%s\t%s\n", line, mp6_tick_count, status, cmd, info ? info : "");
    fclose(f);
}

static void th_reply(const char *status, const char *fmt, ...)
{
    va_list ap;
    snprintf(s_curStatus, sizeof(s_curStatus), "%s", status);
    va_start(ap, fmt);
    vsnprintf(s_curInfo, sizeof(s_curInfo), fmt, ap);
    va_end(ap);
    mp6_console_log("%s %s", status, s_curInfo);
    printf("[CONTROL] %s %s\n", status, s_curInfo);
    fflush(stdout);
}

static void th_defer(int kind)
{
    s_wait = kind;
    s_waitLine = s_curLine;
    snprintf(s_waitCmd, sizeof(s_waitCmd), "%s", s_curCmd);
    s_curDeferred = 1;
}

static void th_finish_wait(const char *status, const char *info)
{
    printf("[CONTROL] %s (line %d) at tick %ld: %s\n", s_waitCmd, s_waitLine, mp6_tick_count, info);
    fflush(stdout);
    th_ack(s_waitLine, status, s_waitCmd, info);
    s_wait = WAIT_NONE;
    s_paused = 1;
}

static void cmd_pause(int argc, const char *const *argv)
{
    (void)argc; (void)argv;
    s_paused = 1;
    th_reply("ok", "paused at tick %ld", mp6_tick_count);
}

static void cmd_resume(int argc, const char *const *argv)
{
    (void)argc; (void)argv;
    s_paused = 0;
    th_reply("ok", "running from tick %ld", mp6_tick_count);
}

static void cmd_step(int argc, const char *const *argv)
{
    long n = argc > 1 ? atol(argv[1]) : 1;
    if (n < 1) n = 1;
    s_waitLeft = n;
    s_paused = 0;
    th_defer(WAIT_STEP);
    th_reply("ok", "stepping %ld ticks", n);
}

static void cmd_until(int argc, const char *const *argv)
{
    if (argc < 2) {
        th_reply("error", "until <event text> [maxTicks]");
        return;
    }
    snprintf(s_untilText, sizeof(s_untilText), "%s", argv[1]);
    s_waitLeft = argc > 2 ? atol(argv[2]) : -1;
    s_paused = 0;
    th_defer(WAIT_UNTIL);
    th_reply("ok", "running until an event contains '%s'", s_untilText);
}

static void cmd_shot(int argc, const char *const *argv)
{
    if (argc < 2) {
        th_reply("error", "shot <file.png> [downscale]");
        return;
    }
    snprintf(s_shotPending, sizeof(s_shotPending), "%s", argv[1]);
    s_shotDiv = argc > 2 ? atoi(argv[2]) : 1;
    if (s_inHook) {
        /* Right after a present: the frame is the one on screen. */
        if (th_capture() && th_write_png(s_shotPending, s_shotDiv)) {
            th_reply("ok", "%s %ux%u", s_shotPending, s_frameW / (unsigned)(s_shotDiv < 1 ? 1 : s_shotDiv),
                     s_frameH / (unsigned)(s_shotDiv < 1 ? 1 : s_shotDiv));
        } else {
            th_reply("error", "could not capture or write %s", s_shotPending);
        }
        s_shotPending[0] = '\0';
    } else {
        th_reply("ok", "shot queued for the next frame: %s", s_shotPending);
    }
}

static void cmd_savestate(int argc, const char *const *argv)
{
    const char *path = argc > 2 ? argv[2] : NULL;
    if (argc < 2 || (strcmp(argv[1], "save") != 0 && strcmp(argv[1], "load") != 0)) {
        th_reply("error", "savestate save|load [path]");
        return;
    }
    if (argv[1][0] == 's') {
        mp6_savestate_request_save_path(path);
    } else {
        mp6_savestate_request_load_path(path);
    }
    /* Serviced at the next frame boundary: let one tick run, then pause. */
    s_waitLeft = 1;
    s_paused = 0;
    th_defer(WAIT_STEP);
    th_reply("ok", "savestate %s queued (%s)", argv[1], path ? path : "default slot");
}

static void cmd_mark(int argc, const char *const *argv)
{
    char text[200];
    size_t n = 0;
    int i;
    text[0] = '\0';
    for (i = 1; i < argc && n + 2 < sizeof(text); i++) {
        n += (size_t)snprintf(text + n, sizeof(text) - n, i > 1 ? "_%s" : "%s", argv[i]);
    }
    mp6_event_post("test.mark", 0, text);
    th_reply("ok", "mark %s", text);
}

static void cmd_tick(int argc, const char *const *argv)
{
    (void)argc; (void)argv;
    th_reply("ok", "%ld%s", mp6_tick_count, s_paused ? " paused" : "");
}

static void cmd_quit(int argc, const char *const *argv)
{
    s_quitPending = argc > 1 ? atoi(argv[1]) : 0;
    th_reply("ok", "quitting with code %d", s_quitPending);
}

static const struct {
    const char *name;
    const char *help;
    Mp6ConsoleCmdFn fn;
} kHarnessCmds[] = {
    { "pause", "pause -- stop the game at this tick (test harness)", cmd_pause },
    { "resume", "resume -- run again after pause", cmd_resume },
    { "step", "step <ticks> -- run that many ticks, then pause", cmd_step },
    { "until", "until <text> [maxTicks] -- run until an event line contains text, then pause", cmd_until },
    { "shot", "shot <file.png> [downscale] -- save the current frame as PNG", cmd_shot },
    { "savestate", "savestate save|load [path] -- save or load a state", cmd_savestate },
    { "mark", "mark <text> -- post a test.mark event (shows in the log and timeline)", cmd_mark },
    { "tick", "tick -- report the current tick", cmd_tick },
    { "quit", "quit [code] -- exit the game (closes the recording cleanly)", cmd_quit },
};
#define HARNESS_CMD_NUM ((int)(sizeof(kHarnessCmds) / sizeof(kHarnessCmds[0])))

/* Also offered in the in-game console (its tokens are short, so paths there are
 * limited; the control file uses this file's own tokenizer). */
static void th_ctl_register(void)
{
    int i;
    for (i = 0; i < HARNESS_CMD_NUM; i++) {
        mp6_console_register(kHarnessCmds[i].name, kHarnessCmds[i].help, kHarnessCmds[i].fn);
    }
}

/* Relative paths in commands are taken from the control file's folder. */
static void th_resolve(char *out, size_t cap, const char *path)
{
    const char *slash;
    if (path[0] == '/' || path[0] == '\\' || (path[0] != '\0' && path[1] == ':')) {
        snprintf(out, cap, "%s", path);
        return;
    }
    slash = strrchr(s_ctlPath, '/');
    {
        const char *bs = strrchr(s_ctlPath, '\\');
        if (bs != NULL && (slash == NULL || bs > slash)) slash = bs;
    }
    if (slash == NULL) {
        snprintf(out, cap, "%s", path);
    } else {
        snprintf(out, cap, "%.*s%s", (int)(slash - s_ctlPath + 1), s_ctlPath, path);
    }
}

/* Runs a harness command with long tokens; returns 0 if the name isn't one. */
static int th_exec_harness(const char *line)
{
    static char tokens[8][900];
    const char *argv[8];
    int argc = 0, i;
    const char *p = line;
    while (*p != '\0' && argc < 8) {
        size_t n;
        const char *start;
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;
        if (*p == '"') {
            start = ++p;
            while (*p != '\0' && *p != '"') p++;
        } else {
            start = p;
            while (*p != '\0' && *p != ' ' && *p != '\t') p++;
        }
        n = (size_t)(p - start);
        if (n >= sizeof(tokens[0])) n = sizeof(tokens[0]) - 1;
        memcpy(tokens[argc], start, n);
        tokens[argc][n] = '\0';
        argv[argc] = tokens[argc];
        argc++;
        if (*p == '"') p++;
    }
    if (argc == 0) return 0;
    for (i = 0; i < HARNESS_CMD_NUM; i++) {
        if (strcmp(kHarnessCmds[i].name, tokens[0]) == 0) {
            if ((strcmp(tokens[0], "shot") == 0 && argc > 1) ||
                (strcmp(tokens[0], "savestate") == 0 && argc > 2)) {
                static char resolved[900];
                int arg = tokens[0][0] == 's' && tokens[0][1] == 'h' ? 1 : 2;
                th_resolve(resolved, sizeof(resolved), tokens[arg]);
                argv[arg] = resolved;
            }
            kHarnessCmds[i].fn(argc, argv);
            return 1;
        }
    }
    return 0;
}

static void th_ctl_parse(void)
{
    const char *path = getenv("MP6_CONTROL");
    FILE *f;
    s_ctlState = -1;
    if (path == NULL || path[0] == '\0' || strlen(path) >= sizeof(s_ctlPath)) return;
    strcpy(s_ctlPath, path);
    snprintf(s_ackPath, sizeof(s_ackPath), "%s.ack", s_ctlPath);
    /* Start from an empty channel: commands from an earlier run never replay. */
    f = fopen(s_ctlPath, "w");
    if (f != NULL) fclose(f);
    f = fopen(s_ackPath, "w");
    if (f != NULL) fclose(f);
    s_ctlState = 1;
    th_ctl_register();
    printf("[CONTROL] reading commands from '%s', acks in '%s'\n", s_ctlPath, s_ackPath);
    fflush(stdout);
    mp6_event_post("test.control", 0, "ready");
}

static void th_run_line(const char *line)
{
    while (*line == ' ' || *line == '\t') line++;
    if (*line == '\0' || *line == '#') {
        return;
    }
    snprintf(s_curCmd, sizeof(s_curCmd), "%s", line);
    snprintf(s_curStatus, sizeof(s_curStatus), "ok");
    s_curInfo[0] = '\0';
    s_curDeferred = 0;
    printf("[CONTROL] > %s (line %d, tick %ld)\n", line, s_curLine, mp6_tick_count);
    fflush(stdout);
    if (!th_exec_harness(line) && mp6_console_exec(line) == 0 && s_curInfo[0] == '\0') {
        snprintf(s_curStatus, sizeof(s_curStatus), "error");
        snprintf(s_curInfo, sizeof(s_curInfo), "unknown command");
    }
    if (!s_curDeferred) {
        th_ack(s_curLine, s_curStatus, s_curCmd, s_curInfo);
    }
}

static void th_ctl_poll(void)
{
    FILE *f;
    long size;
    char chunk[4096];
    size_t got;

    if (s_ctlState != 1) return;
    f = fopen(s_ctlPath, "rb");
    if (f == NULL) return;
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    if (size < s_ctlOffset) s_ctlOffset = 0; /* file was truncated: start over */
    if (size == s_ctlOffset) {
        fclose(f);
        return;
    }
    fseek(f, s_ctlOffset, SEEK_SET);
    while ((got = fread(chunk, 1, sizeof(chunk) - 1, f)) > 0) {
        size_t i, start = 0;
        s_ctlOffset += (long)got;
        chunk[got] = '\0';
        for (i = 0; i < got; i++) {
            if (chunk[i] == '\n') {
                size_t have = strlen(s_ctlPartial);
                size_t n = i - start;
                if (have + n >= sizeof(s_ctlPartial)) n = sizeof(s_ctlPartial) - 1 - have;
                memcpy(s_ctlPartial + have, chunk + start, n);
                s_ctlPartial[have + n] = '\0';
                if (have + n > 0 && s_ctlPartial[have + n - 1] == '\r') s_ctlPartial[have + n - 1] = '\0';
                s_curLine = ++s_ctlLineNo;
                th_run_line(s_ctlPartial);
                s_ctlPartial[0] = '\0';
                start = i + 1;
            }
        }
        if (start < got) {
            size_t have = strlen(s_ctlPartial);
            size_t n = got - start;
            if (have + n >= sizeof(s_ctlPartial)) n = sizeof(s_ctlPartial) - 1 - have;
            memcpy(s_ctlPartial + have, chunk + start, n);
            s_ctlPartial[have + n] = '\0';
        }
    }
    fclose(f);
}

void mp6_test_harness_event(const char *text)
{
    if (s_wait == WAIT_UNTIL && text != NULL && strstr(text, s_untilText) != NULL) {
        char info[200];
        snprintf(info, sizeof(info), "%s", text);
        th_finish_wait("ok", info);
    }
}

/* Called once per tick, right after the frame is presented (aurora_bridge.c). */
void mp6_test_harness_tick(void)
{
    if (s_ctlState == -2) th_ctl_parse();
    s_inHook = 1;
    th_rec_tick();
    if (s_shotPending[0] != '\0') {
        const char *argv[3];
        char div[16];
        snprintf(div, sizeof(div), "%d", s_shotDiv);
        argv[0] = "shot"; argv[1] = s_shotPending; argv[2] = div;
        cmd_shot(3, argv);
    }
    if (s_wait == WAIT_STEP && --s_waitLeft <= 0) {
        th_finish_wait("ok", "stepped");
    } else if (s_wait == WAIT_UNTIL && s_waitLeft > 0 && --s_waitLeft == 0) {
        th_finish_wait("timeout", "no matching event");
    }
    th_ctl_poll();
    while (s_paused && s_quitPending < 0 && s_ctlState == 1) {
        mp6_host_sleep_ns(15u * 1000u * 1000u);
        th_ctl_poll();
    }
    s_inHook = 0;
    if (s_quitPending >= 0) {
        int code = s_quitPending;
        printf("[CONTROL] quit at tick %ld\n", mp6_tick_count);
        fflush(stdout);
        th_rec_close();
        exit(code);
    }
}

#endif
