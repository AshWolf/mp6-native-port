/* Custom boards w30-w39: settings files and the active board. See mod_board.h.
 *
 * A settings file is plain text, one "key = value" per line; ';' or '#' starts a comment.
 *
 *   name        = Sample Board          ; shown in the board picker (default: w30)
 *   base        = treetop               ; MP6 board whose engine tables the board uses:
 *                                       ; orb list, shop stock, CPU timings (default treetop)
 *   music       = faire                 ; day music: an MP6 board name, a stream number, or
 *                                       ; mp4:N for MP4 song N (mp4:0x0D Toad's Midway Madness,
 *                                       ; 0x11 Goomba's Greedy Gala, 0x15 Shy Guy's Jungle Jam,
 *                                       ; 0x1C Boo's Haunted Bash, 0x21 Koopa's Seaside Soiree,
 *                                       ; 0x25 Bowser's Gnarly Party)
 *   night_music = faire                 ; night music (default: the night version of music)
 *   shop        = faire                 ; shop model: treetop, faire, castaway or clockwork, or none:
 *                                       ; the board's own models are the shop, only its keeper appears
 *   shop_scale  = 0.4                   ; shop size: model, shopkeeper and spacing (default 1)
 *   sky         = 110 170 235           ; day background colour (r g b)
 *   night_sky   = 20 26 60
 *   sun         = 255 250 235           ; day sun colour
 *   night_sun   = 120 130 190
 *   sun_dir     = 0.35 -1 -0.55         ; direction the sunlight travels
 *   picker      = A village by the sea.\nMind the ice!   ; gives it a card in Party Mode's board picker, with this text
 *   welcome     = Welcome to my board!\nHave fun!   ; opening greeting; \n = new line
 *   camera      = orbit                 ; orbit: the board camera swings round to look at the
 *                                       ; player from outside the board's centre (for boards
 *                                       ; with something tall in the middle); fixed (default):
 *                                       ; MP6's camera, always looking from the front (+z)
 *   camera_zoom = 1.2                   ; camera distance multiplier (default 1)
 *   camera_pitch = -10                  ; degrees added to the camera's tilt; negative looks
 *                                       ; down more steeply (default 0, MP6's -35)
 *   orbit_centre = 0 0                  ; orbit centre in Blender x y (default: the spaces' centre)
 *   orbit_radius = 600 1400             ; the orbit fades in between these distances from the
 *                                       ; centre (default: 20% and 40% of the board's size)
 *   wrap        = 3600 3600             ; the board wraps round: a link between spaces that are
 *                                       ; about this far apart in Blender x (y) is walked as one
 *                                       ; step across the edge (0 = no wrap on that axis)
 *   fog         = 1500 4500 40 36 20    ; fog start and end distance from the camera, colour
 *   light_grid  = 1200 -3600 -3600 6 6  ; room lighting: room size, Blender x y of the south-west
 *                                       ; corner, rooms east and north. A material named
 *                                       ; L<i>_<j>_... belongs to room i east, j north; one named
 *                                       ; P_... is padding (always dark)
 *   light_levels = 1.25 0.85 0.45 0.12  ; brightness of Star, next-to-Star, visited, unvisited rooms
 *   freelook_pad = 2400 1 2 4 4         ; free-look shows endless padding outside the board: model 1
 *                                       ; (the seam copies) is hidden; models 2..5 (4 variants) are
 *                                       ; 2400-square padding blocks, corner at 0 0, tiled outside the
 *                                       ; board in a 4 x 4 pattern; the view never comes back round
 *   freelook_pattern = 2 01.. ...2 .3.. ....  ; which padding block goes where in that pattern, one
 *                                       ; row per word ('.' none: just darkness); none within the
 *                                       ; first number of blocks of the board
 *   two_way = 1                         ; paths have no arrows: spaces link both ways and a player
 *                                       ; never turns back the way they came (dead ends need a loop)
 *   room_templates = 2 31               ; room lighting with templates: models 2..32 are rooms built at the
 *                                       ; origin; the board draws them itself, one per light_grid room, lit
 *                                       ; on its own (dark rooms are not drawn)
 *   room_cells = 0.1 4.0 ...            ; template.quarter-turns (anticlockwise from above) of every
 *                                       ; light_grid room, rows from the south-west going east
 *   day_models = 1                      ; models shown only by day (here the sun)
 *   night_models = 2 3                  ; models shown only by night (black hole, Rainbow Road)
 *   script = space                      ; board script (mp4/boards/custom/space.c: Aurora Lane
 *                                       ; Galaxy's rules; reads data/w3n.layout.json)
 *   stage = Dusk | fold=1100 350 | camera=14 1.3 | show=6 7
 *                                       ; one line per stage of the party, in order: how the board looks then
 *                                       ; (mp4/boards/custom/stages.c). when=day, night, last_night or after;
 *                                       ; none = spread over the party. fold=radius and level zone,
 *                                       ; camera=pitch and zoom, islands=0-1, sky=r g b, show/hide=models
 *   happening = fold | -1970 -384 | -1703 196
 *                                       ; which event (mp4/boards/custom/happenings.c) the Happening
 *                                       ; spaces at these Blender x y run; one line per event
 *   place = altar | 170 1310 112        ; a named point (Blender x y z) for those events
 *   boo = -1531 1054                    ; Boo is met in passing on the space nearest here, at night; it
 *                                       ; comes out at place "boo" (mp4/boards/custom/boo.c)
 *   present = 387 930 | 36 4            ; the shop space nearest here is the present shop (mp4/boards/custom/present.c);
 *                                       ; its presents and coal are files 36 to 39 of the .bin, place "present" its counter
 *   arm = 2300 20 -90 | 2230 100 88 | 13 19 0
 *                                       ; an arm out of the water by night: root, what it holds, post radius
 *                                       ; (0 free, below 0 over it), thickness, the stages' arms= it starts at
 *   loose = 11 | 170 1372 536 | 0 9 140 | 5 -12 3 | 0 1 225
 *                                       ; a model that comes loose by night: its number, place, drift, turn in
 *                                       ; degrees, then the stages' wake= it starts at, orbit and lift
 *   alive = 35 | -1080 -760 86 | breathe 0.03
 *                                       ; a model that stirs by night where it stands: its number, place, then
 *                                       ; breathe and how far, or watch / stare and the way it looks as built
 *                                       ; (degrees): after the player, stare only while it is out of sight
 *   orb = flutter | 30 50 20 | 0 0 0 0 | 0 3 5 8 | 0 4 6 10
 *                                       ; an orb the board offers; any of these replace the base board's
 *                                       ; list. Prices: day, night 1st, night 3rd-4th. Then the odds for
 *                                       ; 1st to 4th place: orb spaces before and after half time, shops
 *   islands = 0 0 10 20 30 2 ...        ; for the stages: six numbers an island (Blender centre x y,
 *                                       ; drift x y z, tilt); island_gap = blend width between two
 *   bowl = 150 -100                     ; the stages' fold is a bowl round this place (Blender x y): it
 *                                       ; stays put and the board turns as the player walks. Without
 *                                       ; it, the bowl follows the player. Stages: wobble=0-1 (nights)
 *   level_models = 3                    ; never folded (skies, things beyond the board)
 *   fold_sinks = 10                     ; sink out of sight while an event folds the board (mountains)
 *   shy_guy = 36                        ; the events' Shy Guys use this file of the .bin (not drawn as
 *                                       ; part of the board) instead of MP4's own
 *   vertex_light = 1                    ; the sun lights vertex-coloured materials (MP6 draws them unlit)
 *   road_model = 3                      ; for the script: the night-only road model
 *   station_model = 4                   ; for the script: the station model that turns
 *
 * MP6 board names: treetop, garage, faire, snowflake, castaway, clockwork. */
#include "dolphin.h"
#include "game/gamework.h"
#include "mp4_data.h"
#include "mod_board.h"
#include "mp4_board.h"
#include "mp4_music.h"
#include "mp7_data.h" /* MP5_STREAM_BASE */
#include "mp4_dvd.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD_BOARD_INI_MAX 16384

static const char *const mp6BoardNames[MOD_MP6_BOARD_NUM] = {
    "treetop", "garage", "faire", "snowflake", "castaway", "clockwork"
};

/* Board music streams (board/audio.c boardMusData): day, night. */
static const int mp6BoardMusic[MOD_MP6_BOARD_NUM][2] = {
    { 13, 14 }, { 15, 16 }, { 17, 18 }, { 19, 20 }, { 21, 22 }, { 23, 24 }
};

static MODBOARDINFO boardInfo[MOD_BOARD_MAX];
static int boardPresent[MOD_BOARD_MAX];
static int boardScanned;

static int boardPending = -1;
static char pickerText[MOD_BOARD_WELCOME_MAX * 2];

static const unsigned char modTag[3] = { 'M', 'O', 'D' };

static char *Trim(char *s)
{
    char *end;

    while (*s && isspace((unsigned char)*s)) {
        s++;
    }
    end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1])) {
        *--end = '\0';
    }
    return s;
}

/* An MP6 board name (or a slot number 0-5) -> slot, else -1. */
static int BoardNameParse(const char *value)
{
    char lower[64];
    size_t i;
    int n;

    for (i = 0; value[i] && i < sizeof(lower) - 1; i++) {
        lower[i] = (char)tolower((unsigned char)value[i]);
    }
    lower[i] = '\0';
    for (n = 0; n < MOD_MP6_BOARD_NUM; n++) {
        if (strstr(lower, mp6BoardNames[n]) != NULL) {
            return n;
        }
    }
    if (isdigit((unsigned char)lower[0])) {
        n = atoi(lower);
        if (n >= 0 && n < MOD_MP6_BOARD_NUM) {
            return n;
        }
    }
    return -1;
}

/* Music: a board name -> that board's stream for the given time of day; a number -> that stream;
 * "mp4:N" -> MP4 song N (MusyX, src/mp4/mp4_music.c), e.g. mp4:0x0D; "mp5:N" -> MP5 stream N, -1 without its disc. */
static int MusicParse(const char *value, int night)
{
    int board;

    if (strncmp(value, "mp4:", 4) == 0) {
        long song = strtol(value + 4, NULL, 0);
        return (song >= 0 && song < MP4_MUS_STREAM_MAX) ? MP4_MUS_STREAM_BASE + (int)song : -1;
    }
    if (strncmp(value, "mp5:", 4) == 0) {
        long song = strtol(value + 4, NULL, 0);
        return (song > 0 && song < MP5_STREAM_MAX && mp5_dvd_path_to_entrynum("/sound/MP5_Str.pdt") >= 0) ? MP5_STREAM_BASE + (int)song : -1;
    }
    if (isdigit((unsigned char)value[0])) {
        return atoi(value);
    }
    board = BoardNameParse(value);
    return board < 0 ? -1 : mp6BoardMusic[board][night];
}

static void ColorParse(const char *value, unsigned char *rgb)
{
    int r, g, b;

    if (sscanf(value, "%d %d %d", &r, &g, &b) == 3 || sscanf(value, "%d,%d,%d", &r, &g, &b) == 3) {
        rgb[0] = (unsigned char)(r < 0 ? 0 : r > 255 ? 255 : r);
        rgb[1] = (unsigned char)(g < 0 ? 0 : g > 255 ? 255 : g);
        rgb[2] = (unsigned char)(b < 0 ? 0 : b > 255 ? 255 : b);
    }
}

static void TextCopy(char *dst, size_t cap, const char *src)
{
    size_t n = 0;

    while (*src && n + 1 < cap) {
        if (src[0] == '\\' && src[1] == 'n') {
            dst[n++] = '\n';
            src += 2;
            continue;
        }
        dst[n++] = *src++;
    }
    dst[n] = '\0';
}

static void InfoDefaults(MODBOARDINFO *info, int n)
{
    memset(info, 0, sizeof(*info));
    sprintf(info->id, "w3%d", n);
    sprintf(info->name, "Custom board %s", info->id);
    info->base = MOD_MP6_TREETOP;
    info->music[0] = info->music[1] = -1;
    info->shop = MOD_MP6_TREETOP;
    info->shopScale = 1.0f;
    info->sky[0][0] = 110; info->sky[0][1] = 170; info->sky[0][2] = 235;
    info->sky[1][0] = 20;  info->sky[1][1] = 26;  info->sky[1][2] = 60;
    info->sun[0][0] = 255; info->sun[0][1] = 250; info->sun[0][2] = 235;
    info->sun[1][0] = 120; info->sun[1][1] = 130; info->sun[1][2] = 190;
    info->sunDir[0] = 0.35f;
    info->sunDir[1] = -1.0f;
    info->sunDir[2] = -0.55f;
    info->cameraZoom = 1.0f;
    info->lightLevels[0] = 1.25f;
    info->lightLevels[1] = 0.85f;
    info->lightLevels[2] = 0.45f;
    info->lightLevels[3] = 0.12f;
    info->freelookModel[0] = info->freelookModel[1] = -1;
    info->roomTemplateFirst = -1;
    info->freelookPadVariants = info->freelookPadTile = 1;
    info->roadModel = info->stationModel = info->shyGuyFile = -1;
    info->islandGap = 210.0f;
}

/* "1 3 4": model numbers (0-63) as a bit mask. */
static unsigned long long ModelMaskRead(const char *p)
{
    unsigned long long mask = 0;
    char *end;

    while (*p != '\0') {
        long n = strtol(p, &end, 10);
        if (end == p) {
            p++;
            continue;
        }
        if (n >= 0 && n < 64) {
            mask |= 1ULL << n;
        }
        p = end;
    }
    return mask;
}

/* "Dusk | when=night | fold=1100 350 | ...": one more stage. */
static void StageRead(MODBOARDINFO *info, char *value)
{
    static const char *const whenNames[] = { "", "day", "night", "last_night", "after" };
    MODBOARDSTAGE *s;
    char *part, *next;
    int first = 1;

    if (info->stageNum >= MOD_BOARD_STAGE_MAX) {
        OSReport("[CUSTOM] %s.ini: more than %d stages\n", info->id, MOD_BOARD_STAGE_MAX);
        return;
    }
    s = &info->stage[info->stageNum++];
    s->zoom = 1.0f;
    for (part = value; part != NULL; part = next, first = 0) {
        char *eq, *key, *arg;
        int i, ok = 1;

        next = strchr(part, '|');
        if (next != NULL) {
            *next++ = '\0';
        }
        if (first) {
            TextCopy(s->name, sizeof(s->name), Trim(part));
            continue;
        }
        eq = strchr(part, '=');
        if (eq == NULL) {
            OSReport("[CUSTOM] %s.ini: stage \"%s\": \"%s\" has no =\n", info->id, s->name, part);
            continue;
        }
        *eq = '\0';
        key = Trim(part);
        arg = Trim(eq + 1);
        if (strcmp(key, "when") == 0) {
            for (ok = 0, i = 1; i < 5; i++) {
                if (strcmp(arg, whenNames[i]) == 0) {
                    s->when = i;
                    ok = 1;
                }
            }
        } else if (strcmp(key, "fold") == 0) {
            s->foldLevel = 900.0f;
            ok = sscanf(arg, "%f %f", &s->foldRadius, &s->foldLevel) >= 1;
            s->set |= MOD_STAGE_SET_FOLD;
        } else if (strcmp(key, "camera") == 0) {
            ok = sscanf(arg, "%f %f", &s->pitch, &s->zoom) >= 1 && s->zoom > 0.0f;
            s->set |= MOD_STAGE_SET_CAMERA;
        } else if (strcmp(key, "islands") == 0) {
            s->islands = (float)atof(arg);
            s->set |= MOD_STAGE_SET_ISLANDS;
        } else if (strcmp(key, "sky") == 0) {
            ColorParse(arg, s->sky);
            s->set |= MOD_STAGE_SET_SKY;
        } else if (strcmp(key, "eye") == 0) {
            s->eye = (float)atof(arg);
            s->set |= MOD_STAGE_SET_EYE;
        } else if (strcmp(key, "beam") == 0) {
            s->beam = (float)atof(arg);
            s->set |= MOD_STAGE_SET_BEAM;
        } else if (strcmp(key, "arms") == 0) {
            s->arms = (float)atof(arg);
            s->set |= MOD_STAGE_SET_ARMS;
        } else if (strcmp(key, "wobble") == 0) {
            s->wobble = (float)atof(arg);
            s->set |= MOD_STAGE_SET_WOBBLE;
        } else if (strcmp(key, "wake") == 0) {
            s->wake = (float)atof(arg);
            s->set |= MOD_STAGE_SET_WAKE;
        } else if (strcmp(key, "show") == 0) {
            s->show = ModelMaskRead(arg);
        } else if (strcmp(key, "hide") == 0) {
            s->hide = ModelMaskRead(arg);
        } else {
            ok = 0;
        }
        if (!ok) {
            OSReport("[CUSTOM] %s.ini: stage \"%s\": cannot read %s=%s\n", info->id, s->name, key, arg);
        }
    }
}

static void HappeningRead(MODBOARDINFO *info, char *value)
{
    MODBOARDHAPPENING *h;
    char *part, *next;

    if (info->happeningNum >= MOD_BOARD_HAPPENING_MAX) {
        OSReport("[CUSTOM] %s.ini: more than %d happenings\n", info->id, MOD_BOARD_HAPPENING_MAX);
        return;
    }
    h = &info->happening[info->happeningNum++];
    for (part = value; part != NULL; part = next) {
        next = strchr(part, '|');
        if (next != NULL) {
            *next++ = '\0';
        }
        if (part == value) {
            TextCopy(h->name, sizeof(h->name), Trim(part));
        } else if (h->num >= MOD_BOARD_HAPPENING_SPACE_MAX ||
                   sscanf(part, "%f %f", &h->at[h->num][0], &h->at[h->num][1]) != 2) {
            OSReport("[CUSTOM] %s.ini: happening %s: cannot use \"%s\"\n", info->id, h->name, part);
        } else {
            h->num++;
        }
    }
}

static void PlaceRead(MODBOARDINFO *info, char *value)
{
    MODBOARDPLACE *p = &info->place[info->placeNum];
    char *at = strchr(value, '|');

    if (info->placeNum >= MOD_BOARD_PLACE_MAX || at == NULL ||
        sscanf(at + 1, "%f %f %f", &p->at[0], &p->at[1], &p->at[2]) != 3) {
        OSReport("[CUSTOM] %s.ini: cannot use place \"%s\"\n", info->id, value);
        return;
    }
    *at = '\0';
    TextCopy(p->name, sizeof(p->name), Trim(value));
    info->placeNum++;
}

static void ArmRead(MODBOARDINFO *info, const char *value)
{
    MODBOARDARM *a = &info->arm[info->armNum];

    if (info->armNum >= MOD_BOARD_ARM_MAX ||
        sscanf(value, "%f %f %f | %f %f %f | %f %f %f", &a->root[0], &a->root[1], &a->root[2], &a->top[0], &a->top[1], &a->top[2],
            &a->hold, &a->size, &a->from) != 9 || a->from >= 1.0f) {
        OSReport("[CUSTOM] %s.ini: cannot use arm \"%s\"\n", info->id, value);
        return;
    }
    info->armNum++;
}

static void LooseRead(MODBOARDINFO *info, const char *value)
{
    MODBOARDLOOSE *l = &info->loose[info->looseNum];

    if (info->looseNum >= MOD_BOARD_LOOSE_MAX ||
        sscanf(value, "%d | %f %f %f | %f %f %f | %f %f %f | %f %f %f", &l->model, &l->at[0], &l->at[1], &l->at[2], &l->to[0], &l->to[1],
            &l->to[2], &l->turn[0], &l->turn[1], &l->turn[2], &l->from, &l->orbit, &l->lift) != 13 || l->from >= 1.0f) {
        OSReport("[CUSTOM] %s.ini: cannot use loose \"%s\"\n", info->id, value);
        return;
    }
    info->looseNum++;
}

static void AliveRead(MODBOARDINFO *info, const char *value)
{
    static const char *const life[] = { "", "breathe", "watch", "stare" };
    MODBOARDLOOSE *l = &info->loose[info->looseNum];
    char how[16];

    if (info->looseNum >= MOD_BOARD_LOOSE_MAX) {
        return;
    }
    memset(l, 0, sizeof(*l));
    if (sscanf(value, "%d | %f %f %f | %15s %f", &l->model, &l->at[0], &l->at[1], &l->at[2], how, &l->much) == 6) {
        for (l->life = MOD_LIFE_STARE; l->life > 0 && strcmp(how, life[l->life]) != 0; l->life--) {
        }
    }
    if (l->life == 0) {
        OSReport("[CUSTOM] %s.ini: cannot use alive \"%s\"\n", info->id, value);
        return;
    }
    info->looseNum++;
}

static void OrbRead(MODBOARDINFO *info, char *value)
{
    static const struct { const char *name; int id; } orbTbl[] = {
        { "mushroom", 0 }, { "super", 1 }, { "sluggish", 2 }, { "metal", 3 }, { "bullet_bill", 4 },
        { "warp_pipe", 5 }, { "flutter", 6 }, { "spiny", 10 }, { "goomba", 11 }, { "piranha", 12 },
        { "klepto", 13 }, { "toady", 15 }, { "kamek", 16 }, { "blizzard", 17 }, { "podoboo", 20 },
        { "zap", 21 }, { "tweester", 22 }, { "thwomp", 23 }, { "bob_omb", 24 }, { "koopa", 25 },
        { "snack", 30 }, { "boo_away", 31 },
        { "storm_trap", 18 }, { "storm_gate", 26 } /* only on a board with a terraformer (boards/custom/space.c) */
    };
    MODBOARDORB *orb = &info->orb[info->orbNum];
    char *bar = strchr(value, '|');
    int v[15], i, id = -1;

    if (bar != NULL) {
        *bar = '\0';
        value = Trim(value);
        for (i = 0; i < (int)(sizeof(orbTbl) / sizeof(orbTbl[0])); i++) {
            if (strcmp(value, orbTbl[i].name) == 0) {
                id = orbTbl[i].id;
            }
        }
    }
    if (id < 0 || info->orbNum >= MOD_BOARD_ORB_MAX ||
        sscanf(bar + 1, "%d %d %d | %d %d %d %d | %d %d %d %d | %d %d %d %d", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5],
            &v[6], &v[7], &v[8], &v[9], &v[10], &v[11], &v[12], &v[13], &v[14]) != 15) {
        OSReport("[CUSTOM] %s.ini: cannot use orb \"%s\"\n", info->id, value);
        return;
    }
    for (i = 0; i < 15; i++) {
        if (v[i] < (i < 3 ? 1 : 0) || v[i] > 100) {
            OSReport("[CUSTOM] %s.ini: orb %s: prices are 1 to 100, odds 0 to 100\n", info->id, value);
            return;
        }
    }
    orb->id = (signed char)id;
    for (i = 0; i < 3; i++) {
        orb->price[i] = (signed char)v[i];
    }
    for (i = 0; i < 12; i++) {
        orb->odds[i / 4][i % 4] = (signed char)v[3 + i];
    }
    info->orbNum++;
    info->orb[info->orbNum].id = -1;
}

static void IniRead(MODBOARDINFO *info)
{
    static char text[MOD_BOARD_INI_MAX + 1]; /* static: board processes have small stacks */
    char path[32];
    char *line;
    char *next;
    int nightMusicSet = 0;
    int len;

    sprintf(path, "data/%s.ini", info->id);
    len = mod_file_read(path, text, MOD_BOARD_INI_MAX);
    if (len < 0) {
        OSReport("[CUSTOM] %s: no settings file (data/%s.ini), using defaults\n", info->id, info->id);
        info->music[0] = mp6BoardMusic[info->base][0];
        info->music[1] = mp6BoardMusic[info->base][1];
        return;
    }
    text[len] = '\0';
    for (line = text; line != NULL; line = next) {
        char *eq;
        char *key;
        char *value;
        char *comment;

        next = strchr(line, '\n');
        if (next != NULL) {
            *next++ = '\0';
        }
        comment = strpbrk(line, ";#");
        if (comment != NULL) {
            *comment = '\0';
        }
        eq = strchr(line, '=');
        if (eq == NULL) {
            continue;
        }
        *eq = '\0';
        key = Trim(line);
        value = Trim(eq + 1);
        for (comment = key; *comment; comment++) {
            *comment = (char)tolower((unsigned char)*comment);
        }
        if (strcmp(key, "name") == 0) {
            if (value[0]) {
                TextCopy(info->name, sizeof(info->name), value);
            }
        } else if (strcmp(key, "base") == 0) {
            int board = BoardNameParse(value);
            if (board >= 0) info->base = board;
        } else if (strcmp(key, "music") == 0) {
            info->music[0] = MusicParse(value, 0);
            if (!nightMusicSet) info->music[1] = MusicParse(value, 1);
        } else if (strcmp(key, "night_music") == 0) {
            int music = MusicParse(value, 1);

            if (music >= 0) { /* a song of a game that isn't here leaves the day's music on */
                info->music[1] = music;
                nightMusicSet = 1;
            }
        } else if (strcmp(key, "shop") == 0) {
            int board = BoardNameParse(value);
            if (board >= 0) info->shop = board;
            else if (strcmp(value, "none") == 0) info->shop = MOD_SHOP_NONE;
        } else if (strcmp(key, "sky") == 0) {
            ColorParse(value, info->sky[0]);
        } else if (strcmp(key, "night_sky") == 0) {
            ColorParse(value, info->sky[1]);
        } else if (strcmp(key, "sun") == 0) {
            ColorParse(value, info->sun[0]);
        } else if (strcmp(key, "night_sun") == 0) {
            ColorParse(value, info->sun[1]);
        } else if (strcmp(key, "sun_dir") == 0) {
            float x, y, z;
            if (sscanf(value, "%f %f %f", &x, &y, &z) == 3 && (x != 0.0f || y != 0.0f || z != 0.0f)) {
                info->sunDir[0] = x;
                info->sunDir[1] = y;
                info->sunDir[2] = z;
            }
        } else if (strcmp(key, "picker") == 0) {
            TextCopy(info->picker, sizeof(info->picker), value);
        } else if (strcmp(key, "welcome") == 0) {
            TextCopy(info->welcome, sizeof(info->welcome), value);
        } else if (strcmp(key, "camera") == 0) {
            info->cameraOrbit = tolower((unsigned char)value[0]) == 'o';
        } else if (strcmp(key, "camera_zoom") == 0) {
            float zoom = (float)atof(value);
            if (zoom >= 0.3f && zoom <= 4.0f) info->cameraZoom = zoom;
        } else if (strcmp(key, "camera_pitch") == 0) {
            float pitch = (float)atof(value);
            if (pitch >= -50.0f && pitch <= 30.0f) info->cameraPitch = pitch;
        } else if (strcmp(key, "orbit_centre") == 0 || strcmp(key, "orbit_center") == 0) {
            float x, y;
            if (sscanf(value, "%f %f", &x, &y) == 2) {
                info->orbitCentre[0] = x;
                info->orbitCentre[1] = y;
                info->orbitCentreSet = 1;
            }
        } else if (strcmp(key, "orbit_radius") == 0) {
            float inner, outer;
            if (sscanf(value, "%f %f", &inner, &outer) == 2 && inner >= 0.0f && outer > inner) {
                info->orbitRadius[0] = inner;
                info->orbitRadius[1] = outer;
            }
        } else if (strcmp(key, "wrap") == 0) {
            float w, d;
            if (sscanf(value, "%f %f", &w, &d) == 2 && w >= 0.0f && d >= 0.0f) {
                info->wrap[0] = w;
                info->wrap[1] = d;
            }
        } else if (strcmp(key, "fog") == 0) {
            float start, end;
            int r, g, b;
            if (sscanf(value, "%f %f %d %d %d", &start, &end, &r, &g, &b) == 5 && end > start) {
                info->fog[0] = start;
                info->fog[1] = end;
                info->fogColor[0] = (unsigned char)(r < 0 ? 0 : r > 255 ? 255 : r);
                info->fogColor[1] = (unsigned char)(g < 0 ? 0 : g > 255 ? 255 : g);
                info->fogColor[2] = (unsigned char)(b < 0 ? 0 : b > 255 ? 255 : b);
                info->fogSet = 1;
            }
        } else if (strcmp(key, "light_grid") == 0) {
            float size, x, y;
            int nx, ny;
            if (sscanf(value, "%f %f %f %d %d", &size, &x, &y, &nx, &ny) == 5 && size > 0.0f && nx > 0 &&
                ny > 0 && nx * ny <= MOD_BOARD_ROOM_MAX) {
                info->lightGrid[0] = size;
                info->lightGrid[1] = x;
                info->lightGrid[2] = y;
                info->lightGridNum[0] = nx;
                info->lightGridNum[1] = ny;
            }
        } else if (strcmp(key, "light_levels") == 0) {
            float l[4];
            if (sscanf(value, "%f %f %f %f", &l[0], &l[1], &l[2], &l[3]) == 4) {
                memcpy(info->lightLevels, l, sizeof(l));
            }
        } else if (strcmp(key, "freelook_pattern") == 0) {
            char *p = value;
            int near = (int)strtol(p, &p, 10), n = 0;
            info->freelookNear = near < 0 ? 0 : near;
            while (*p != '\0' && n < 64) {
                if (*p == '.' || (*p >= '0' && *p <= '9')) {
                    info->freelookPattern[n++] = *p;
                }
                p++;
            }
            info->freelookPattern[n] = '\0';
        } else if (strcmp(key, "two_way") == 0) {
            info->twoWay = atoi(value) != 0;
        } else if (strcmp(key, "script") == 0) {
            TextCopy(info->script, sizeof(info->script), value);
        } else if (strcmp(key, "day_models") == 0) {
            info->dayModels = ModelMaskRead(value);
        } else if (strcmp(key, "night_models") == 0) {
            info->nightModels = ModelMaskRead(value);
        } else if (strcmp(key, "stage") == 0) {
            StageRead(info, value);
        } else if (strcmp(key, "happening") == 0) {
            HappeningRead(info, value);
        } else if (strcmp(key, "place") == 0) {
            PlaceRead(info, value);
        } else if (strcmp(key, "arm") == 0) {
            ArmRead(info, value);
        } else if (strcmp(key, "loose") == 0) {
            LooseRead(info, value);
        } else if (strcmp(key, "alive") == 0) {
            AliveRead(info, value);
        } else if (strcmp(key, "orb") == 0) {
            OrbRead(info, value);
        } else if (strcmp(key, "level_models") == 0) {
            info->levelModels = ModelMaskRead(value);
        } else if (strcmp(key, "fold_sinks") == 0) {
            info->foldSinks = ModelMaskRead(value);
        } else if (strcmp(key, "shy_guy") == 0) {
            info->shyGuyFile = atoi(value);
        } else if (strcmp(key, "vertex_light") == 0) {
            info->vertexLight = atoi(value) != 0;
        } else if (strcmp(key, "boo") == 0) {
            info->booF = sscanf(value, "%f %f", &info->boo[0], &info->boo[1]) == 2;
        } else if (strcmp(key, "boo_once") == 0) {
            info->booOnceF = atoi(value) != 0;
        } else if (strcmp(key, "present") == 0) {
            if (sscanf(value, "%f %f | %d %d", &info->present[0], &info->present[1], &info->presentFile, &info->presentFileNum) != 4) {
                info->presentFileNum = 0;
            }
        } else if (strcmp(key, "item_files") == 0) {
            if (sscanf(value, "%d %d", &info->itemFile, &info->itemFileNum) != 2) {
                info->itemFileNum = 0;
            }
        } else if (strcmp(key, "aim_ticks") == 0) {
            int t[3];
            if (sscanf(value, "%d %d %d", &t[0], &t[1], &t[2]) == 3 && t[0] >= 1 && t[0] <= 600 && t[1] >= 1 &&
                t[1] <= 600 && t[2] >= 1 && t[2] <= 600) {
                memcpy(info->aimTicks, t, sizeof(t));
            } else {
                OSReport("[CUSTOM] %s.ini: aim_ticks needs three numbers from 1 to 600\n", info->id);
            }
        } else if (strcmp(key, "bowl") == 0) {
            info->bowlF = sscanf(value, "%f %f", &info->bowl[0], &info->bowl[1]) == 2;
        } else if (strcmp(key, "island_gap") == 0) {
            info->islandGap = (float)atof(value);
        } else if (strcmp(key, "islands") == 0) {
            float *out = info->island[0];
            char *end;
            int n = 0;

            while (n < MOD_BOARD_ISLAND_MAX * 6) {
                out[n] = strtof(value, &end);
                if (end == value) {
                    break;
                }
                value = end;
                n++;
            }
            info->islandNum = n / 6;
        } else if (strcmp(key, "road_model") == 0) {
            info->roadModel = atoi(value);
        } else if (strcmp(key, "shop_scale") == 0) {
            info->shopScale = (float)atof(value);
            if (info->shopScale <= 0.0f) {
                info->shopScale = 1.0f;
            }
        } else if (strcmp(key, "station_model") == 0) {
            info->stationModel = atoi(value);
        } else if (strcmp(key, "room_templates") == 0) {
            int first, num;
            if (sscanf(value, "%d %d", &first, &num) == 2 && first >= 0 && num > 0) {
                info->roomTemplateFirst = first;
                info->roomTemplateNum = num;
            }
        } else if (strcmp(key, "room_cells") == 0) {
            /* template.rotation per room, in light_grid order; read after light_grid */
            char *p = value;
            int n = 0, want = info->lightGridNum[0] * info->lightGridNum[1];
            while (*p != '\0' && n < MOD_BOARD_ROOM_MAX) {
                long t = strtol(p, &p, 10);
                long r = 0;
                if (*p == '.') {
                    r = strtol(p + 1, &p, 10);
                }
                info->roomTemplate[n] = (unsigned char)(t < 0 ? 0 : t > 255 ? 255 : t);
                info->roomRot[n] = (unsigned char)(r & 3);
                n++;
                while (*p == ' ' || *p == '\t') {
                    p++;
                }
            }
            info->roomCellsSet = want > 0 && n == want;
            if (!info->roomCellsSet) {
                OSReport("[CUSTOM] %s.ini: room_cells has %d rooms, light_grid has %d\n", info->id, n, want);
            }
        } else if (strcmp(key, "freelook_pad") == 0) {
            float pad;
            int hide, first, variants = 1, tile = 1;
            if (sscanf(value, "%f %d %d %d %d", &pad, &hide, &first, &variants, &tile) >= 3 && pad >= 0.0f &&
                variants >= 1 && tile >= 1) {
                info->freelookPad = pad;
                info->freelookModel[0] = hide;
                info->freelookModel[1] = first;
                info->freelookPadVariants = variants;
                info->freelookPadTile = tile;
            }
        } else {
            OSReport("[CUSTOM] %s.ini: unknown setting \"%s\"\n", info->id, key);
        }
    }
    if (info->music[0] < 0) info->music[0] = mp6BoardMusic[info->base][0];
    if (info->music[1] < 0) info->music[1] = mp6BoardMusic[info->base][1];
    OSReport("[CUSTOM] %s.ini: \"%s\", base %s, music %d/%d, shop %s\n", info->id, info->name,
        mp6BoardNames[info->base], info->music[0], info->music[1], info->shop == MOD_SHOP_NONE ? "none" : mp6BoardNames[info->shop]);
    if (info->cameraOrbit || info->cameraZoom != 1.0f || info->cameraPitch != 0.0f) {
        OSReport("[CUSTOM] %s.ini: camera %s, zoom x%.2f, pitch %+.0f\n", info->id,
            info->cameraOrbit ? "orbit" : "fixed", info->cameraZoom, info->cameraPitch);
    }
}

int ModBoardScan(void)
{
    char path[32];
    int count = 0;
    int n;

    boardScanned = 1;
    for (n = 0; n < MOD_BOARD_MAX; n++) {
        sprintf(path, "data/w3%d.bin", n);
        boardPresent[n] = mod_file_exists(path);
        InfoDefaults(&boardInfo[n], n);
        if (boardPresent[n]) {
            IniRead(&boardInfo[n]);
            count++;
        }
    }
    OSReport("[CUSTOM] %d custom board(s) in the mod folder\n", count);
    return count;
}

const MODBOARDINFO *ModBoardInfoGet(int n)
{
    if (!boardScanned) {
        ModBoardScan();
    }
    if (n < 0 || n >= MOD_BOARD_MAX || !boardPresent[n]) {
        return NULL;
    }
    return &boardInfo[n];
}

int ModBoardListIndex(int n)
{
    int i;
    int listIndex = 0;

    if (!boardScanned) {
        ModBoardScan();
    }
    if (n < 0 || n >= MOD_BOARD_MAX || !boardPresent[n]) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        listIndex += boardPresent[i];
    }
    return listIndex;
}

int ModBoardListBoard(int listIndex)
{
    int n;

    if (!boardScanned) {
        ModBoardScan();
    }
    for (n = 0; n < MOD_BOARD_MAX; n++) {
        if (boardPresent[n] && listIndex-- == 0) {
            return n;
        }
    }
    return -1;
}

int ModBoardActiveGet(void)
{
    const unsigned char *tag = (const unsigned char *)GwSystem.boardWork;

    if (memcmp(tag, modTag, sizeof(modTag)) != 0 || tag[3] >= MOD_BOARD_MAX) {
        return -1;
    }
    return tag[3];
}

void ModBoardActiveSet(int n)
{
    unsigned char *tag = (unsigned char *)GwSystem.boardWork;

    if (n < 0 || n >= MOD_BOARD_MAX) {
        if (memcmp(tag, modTag, sizeof(modTag)) == 0) {
            memset(tag, 0, MOD_BOARD_WORK_OFS);
        }
        return;
    }
    memcpy(tag, modTag, sizeof(modTag));
    tag[3] = (unsigned char)n;
}

void ModBoardPendingSet(int n)
{
    boardPending = (n >= 0 && n < MOD_BOARD_MAX) ? n : -1;
}

int ModBoardPendingGet(void)
{
    return boardPending;
}

int ModBoardFeaturedGet(void)
{
    int n;

    ModBoardScan();
    for (n = 0; n < MOD_BOARD_MAX; n++) {
        if (boardPresent[n] && boardInfo[n].picker[0]) {
            Mp4TextEncode(pickerText, boardInfo[n].picker);
            return n;
        }
    }
    return -1;
}

unsigned int ModBoardPickerMes(void)
{
    return (unsigned int)(uintptr_t)pickerText;
}

/* The party results screen's heading shows the board as a picture, one 136x40 plate per MP6 board,
 * stacked in one RGB5A3 bitmap (src/gx/ui/board_banner.cpp). A custom board plays as its base
 * board, so letter its own name over that plate. */
void mp6_result_board_name(void *bmpData, int width, int height, int dataFmt, int boardNo)
{
#ifndef MP6_HEADLESS_BUILD
    extern int mp6_board_banner_paint(void *plate, const char *name);
    const char *test = getenv("MP6_TEST_RESULT_BOARD"); /* as host.c: the screen alone, for w3n */
    const MODBOARDINFO *info;

    if (test != NULL && !boardScanned) {
        ModBoardScan();
    }
    info = ModBoardInfoGet(test != NULL ? atoi(test) : ModBoardActiveGet());
    if (info == NULL || width != 136 || (dataFmt & 0xF) != 1 || boardNo < 0 || (boardNo + 1) * 40 > height) {
        return;
    }
    if (mp6_board_banner_paint((unsigned char *)bmpData + boardNo * 40 * width * 2, info->name)) {
        OSReport("[CUSTOM] results heading: \"%s\"\n", info->name);
    }
#else
    (void)bmpData; (void)width; (void)height; (void)dataFmt; (void)boardNo;
#endif
}

int ModBoardDataDirGet(void)
{
    int n = ModBoardActiveGet();

    return n < 0 ? -1 : MOD_DATANUM(n, 0);
}

int ModBoardBaseGet(int n)
{
    const MODBOARDINFO *info = ModBoardInfoGet(n);

    return info != NULL ? info->base : 0;
}
