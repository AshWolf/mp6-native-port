/* Whose face and name the borrowed minigames show.
 *
 * MP4 and MP7 keep the faces of their HUDs in their own mgconst.bin, by their own characters. MP4 has no Toad, Boo,
 * Koopa Kid or Toadette, so those play in somebody else's body (mp4/src/mp4_runtime.c), and MP7 has no Koopa Kid, so its
 * list is one off from there. None of them knows a costume. So before such a game the faces are read out of MP6's own
 * file, which brings the costumes with it (src/audio/costume_voice.c), and written over theirs as they are loaded:
 * all three games keep them as 32x32 pictures in RGB5A3 (but MP6's Toad has a palette). game/data.c calls the patch with every file it has unpacked. */
#include "dolphin.h"
#include "datanum/mgconst.h"
#include "game/data.h"
#include "game/memory.h"
#include "mp4_data.h"
#include "mp6_texture.h"
#include "mp7_data.h"
#include <string.h>

#define CHARS 11                /* MP6's */
#define BODIES 8                /* MP4's */
#define FACE_W 32
#define FACE_BYTES (FACE_W * FACE_W * 2)
#define SMALL_W 24
#define MP4_DIR_MGCONST 97      /* MP4 DATADIR order */
#define MP4_DIR_M447 78
#define MP7_DIR_MGCONST 0xBA

extern char *mp6_costume_banner_name(int charNo);

static u8 face[CHARS][FACE_BYTES];
static BOOL faceF[CHARS];
static int body[BODIES] = { -1, -1, -1, -1, -1, -1, -1, -1 }; /* the MP6 character in it, -1 nobody */

static u32 Be32(const u8 *p)
{
    return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}

/* The first bitmap of an ANIM as it is on disc: its header, or NULL if it is not a w x w picture of `bytes`. */
static u8 *Bitmap(u8 *anim, int w, u32 bytes)
{
    u32 at = Be32(anim + 16);
    u8 *bmp = anim + at;

    if (at > 0x1000 || (bmp[4] << 8 | bmp[5]) != w || (bmp[6] << 8 | bmp[7]) != w || Be32(bmp + 8) != bytes) {
        return NULL;
    }
    return bmp;
}

void mp6_mg_faces_load(void)
{
    int i;

    for (i = 0; i < CHARS; i++) {
        u8 *anim = HuDataReadNum(DATANUM(DATA_mgconst, i), HU_MEMNUM_OVL), *bmp;

        faceF[i] = FALSE;
        if (anim == NULL) {
            continue;
        }
        bmp = Bitmap(anim, FACE_W, FACE_BYTES);
        if (bmp != NULL) {
            memcpy(face[i], anim + Be32(bmp + 16), FACE_BYTES);
            faceF[i] = TRUE;
        } else if ((bmp = Bitmap(anim, FACE_W, FACE_W * FACE_W)) != NULL && (bmp[1] & 0xF) == 3) { /* Toad's */
            const u8 *colour = anim + Be32(bmp + 12), *from = anim + Be32(bmp + 16);
            int x, y;

            for (y = 0; y < FACE_W; y++) {
                for (x = 0; x < FACE_W; x++) {
                    int k = from[(y / 4 * (FACE_W / 8) + x / 8) * 32 + y % 4 * 8 + x % 8];

                    memcpy(face[i] + 2 * ((y / 4 * (FACE_W / 4) + x / 4) * 16 + y % 4 * 4 + x % 4), colour + 2 * k, 2);
                }
            }
            faceF[i] = TRUE;
        }
        HuDataClose(anim);
    }
}

void mp6_mg_body_set(int bodyNo, int charNo)
{
    if (bodyNo >= 0 && bodyNo < BODIES) {
        body[bodyNo] = charNo < CHARS ? charNo : -1;
    }
}

/* What MP4's "... WON!" calls whoever is in this body; NULL: its own name is right. Capitals, digits and spaces only. */
char *mp6_mg_body_name(int bodyNo)
{
    static const char *const only6[] = { "TOAD", "BOO", "KOOPA KID", "TOADETTE" }; /* 7 to 10 */
    static char name[32];
    const char *from;
    int n = 0;

    if (bodyNo < 0 || bodyNo >= BODIES || body[bodyNo] < 0) {
        return NULL;
    }
    from = mp6_costume_banner_name(body[bodyNo]);
    if (from == NULL) {
        from = body[bodyNo] >= 7 ? only6[body[bodyNo] - 7] : NULL;
    }
    if (from == NULL) {
        return NULL;
    }
    for (; *from != '\0' && n < 31; from++) {
        if ((*from >= 'A' && *from <= 'Z') || (*from >= '0' && *from <= '9') || *from == '?') {
            name[n++] = *from;
        } else if (n > 0 && name[n - 1] != ' ' && (*from == ' ' || *from == '-')) {
            name[n++] = ' ';
        }
    }
    name[n] = '\0';
    return n > 0 ? name : NULL;
}

static void Texel(const u8 *pic, int x, int y, float *rgba) /* colour times opacity, opacity */
{
    const u8 *p = pic + 2 * ((y / 4 * (FACE_W / 4) + x / 4) * 16 + y % 4 * 4 + x % 4);
    int v = p[0] << 8 | p[1], i;
    float a = v & 0x8000 ? 1.0f : (float)(v >> 12 & 7) / 7.0f;

    for (i = 0; i < 3; i++) {
        rgba[i] = a * (v & 0x8000 ? (float)(v >> (10 - 5 * i) & 31) / 31.0f : (float)(v >> (8 - 4 * i) & 15) / 15.0f);
    }
    rgba[3] = a;
}

/* The same face, 24x24, row by row. */
static void Shrink(const u8 *pic, u16 *out)
{
    int x, y, i, u, v;

    for (y = 0; y < SMALL_W; y++) {
        for (x = 0; x < SMALL_W; x++) {
            float sum[4] = { 0.0f, 0.0f, 0.0f, 0.0f }, t[4];
            int c[3];

            for (v = 0; v < 4; v++) { /* a pixel covers 4 x 4 thirds of theirs */
                for (u = 0; u < 4; u++) {
                    Texel(pic, (x * 4 + u) / 3, (y * 4 + v) / 3, t);
                    for (i = 0; i < 4; i++) {
                        sum[i] += t[i] / 16.0f;
                    }
                }
            }
            for (i = 0; i < 3; i++) {
                c[i] = sum[3] > 0.01f ? (int)(sum[i] / sum[3] * (sum[3] > 0.93f ? 31.0f : 15.0f) + 0.5f) : 0;
            }
            *out++ = (u16)(sum[3] > 0.93f ? 0x8000 | c[0] << 10 | c[1] << 5 | c[2]
                                          : (int)(sum[3] * 7.0f + 0.5f) << 12 | c[0] << 8 | c[1] << 4 | c[2]);
        }
    }
}

static void SmallPut(u8 *anim, const u8 *pic)
{
    static u16 px[SMALL_W * SMALL_W], colour[256];
    u8 *bmp = Bitmap(anim, SMALL_W, SMALL_W * SMALL_W), *to;
    int x, y, i, k, num, max, loss;

    Shrink(pic, px);
    if (bmp == NULL) { /* Peach's is in full colour */
        bmp = Bitmap(anim, SMALL_W, SMALL_W * SMALL_W * 2);
        if (bmp != NULL) {
            to = anim + Be32(bmp + 16);
            for (y = 0; y < SMALL_W; y++) {
                for (x = 0; x < SMALL_W; x++) {
                    u8 *p = to + 2 * ((y / 4 * (SMALL_W / 4) + x / 4) * 16 + y % 4 * 4 + x % 4);

                    p[0] = (u8)(px[y * SMALL_W + x] >> 8);
                    p[1] = (u8)px[y * SMALL_W + x];
                }
            }
        }
        return;
    }
    if ((bmp[1] & 0xF) != 3) {
        return;
    }
    max = (bmp[2] << 8 | bmp[3]) & 0x7FFF;
    max = max > 256 ? 256 : max;
    for (loss = 0; loss < 5; loss++) { /* fewer shades until they fit its palette */
        int solid = 31 >> loss << loss, clear = 15 >> loss << loss;

        for (num = i = 0; i < SMALL_W * SMALL_W && num <= max; i++) {
            px[i] &= px[i] & 0x8000 ? 0x8000 | solid << 10 | solid << 5 | solid : 0x7000 | clear << 8 | clear << 4 | clear;
            for (k = 0; k < num && colour[k] != px[i]; k++) {
            }
            if (k == num) {
                if (num < max) {
                    colour[num] = px[i];
                }
                num++;
            }
        }
        if (num <= max) {
            break;
        }
    }
    if (loss == 5) {
        return;
    }
    to = anim + Be32(bmp + 12);
    for (k = 0; k < num; k++) {
        to[2 * k] = (u8)(colour[k] >> 8);
        to[2 * k + 1] = (u8)colour[k];
    }
    to = anim + Be32(bmp + 16);
    for (y = 0; y < SMALL_W; y++) {
        for (x = 0; x < SMALL_W; x++) {
            for (k = 0; colour[k] != px[y * SMALL_W + x]; k++) {
            }
            to[(y / 4 * (SMALL_W / 8) + x / 8) * 32 + y % 4 * 8 + x % 8] = (u8)k;
        }
    }
}

void mp6_mg_faces_patch(int dataNum, void *data)
{
    int dir = (int)((u32)dataNum >> 16), file = dataNum & 0xFFFF, who = -1;
    BOOL smallF = FALSE;
    u8 *bmp;

    mp6_battle_card_patch(data);
    if (data == NULL) {
        return;
    }
    if (dir == MP7_DIR_BASE + MP7_DIR_MGCONST) {
        who = file < CHARS ? file : -1;
    } else if (dir == MP4_DIR_BASE + MP4_DIR_MGCONST) {
        smallF = file >= 12 && file < 12 + BODIES;
        who = file < BODIES ? body[file] : smallF ? body[file - 12] : -1;
    } else if (dir == MP4_DIR_BASE + MP4_DIR_M447) {
        who = file >= 44 && file < 44 + BODIES ? body[file - 44] : -1;
    }
    if (who < 0 || !faceF[who]) {
        return;
    }
    if (smallF) {
        SmallPut(data, face[who]);
    } else if ((bmp = Bitmap(data, FACE_W, FACE_BYTES)) != NULL) {
        memcpy((u8 *)data + Be32(bmp + 16), face[who], FACE_BYTES);
    }
}
