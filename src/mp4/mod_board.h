/* Custom boards w30-w39 (Blender plugin output in the mod folder): their settings files and the
 * board picked for the current party.
 *
 * Each board n is data/w3n.bin in the mod folder (see include/mp4_data.h), optionally with a
 * settings file data/w3n.ini next to it. One overlay (modw30dll, mp4/boards/custom/board.c)
 * plays whichever board is active. The active board is remembered in the first bytes of
 * GwSystem.boardWork, so it survives minigames and saved parties.
 *
 * Plain types only: Party Mode's board picker (mdparty.c patch) includes this too. */
#ifndef MOD_BOARD_H
#define MOD_BOARD_H

#define MOD_BOARD_MAX 10 /* w30..w39 */
#define MOD_BOARD_NAME_MAX 40
#define MOD_BOARD_WELCOME_MAX 200

/* The custom board keeps its own save data in GwSystem.boardWork from this offset on; the bytes
 * before it hold the active-board tag. */
#define MOD_BOARD_WORK_OFS 4
#define MOD_BOARD_ISLAND_MAX 32
#define MOD_BOARD_STAGE_MAX 16
#define MOD_BOARD_HAPPENING_MAX 8
#define MOD_BOARD_HAPPENING_SPACE_MAX 8

/* When a "stage" line applies (mp4/boards/custom/stages.c). */
enum { MOD_STAGE_SPREAD, MOD_STAGE_DAY, MOD_STAGE_NIGHT, MOD_STAGE_LAST_NIGHT, MOD_STAGE_AFTER };
/* What it sets. */
#define MOD_STAGE_SET_FOLD 1
#define MOD_STAGE_SET_CAMERA 2
#define MOD_STAGE_SET_ISLANDS 4
#define MOD_STAGE_SET_SKY 8
#define MOD_STAGE_SET_EYE 16
#define MOD_STAGE_SET_BEAM 32
#define MOD_STAGE_SET_ARMS 64
#define MOD_STAGE_SET_WAKE 128
#define MOD_STAGE_SET_WOBBLE 256

typedef struct {
    char name[24];
    int when;
    int set;                           /* MOD_STAGE_SET_* */
    float foldRadius, foldLevel;       /* fold: bowl radius (0 = level), level zone round the player */
    float pitch, zoom;                 /* camera: degrees added, distance multiplier */
    float islands;                     /* islands: 0 whole .. 1 adrift */
    float eye;                         /* how far the eye at place "eye" opens on this stage's nights, 0..1 */
    float beam;                        /* the lamp at place "beam" is lit on this stage's nights; 0..1: how much it dwells on the player */
    float arms;                        /* how far the "arm" lines' arms have come on this stage's nights, 0..1 */
    float wobble;                      /* how much of the way a bowl that stays put follows the player on this stage's nights, 0..1 */
    float wake;                        /* how far the "loose" lines' things drift on this stage's nights, 0..1 */
    unsigned char sky[3];
    unsigned long long show, hide;     /* models (bit n = model n) */
} MODBOARDSTAGE;

/* A "happening" line: an event of mp4/boards/custom/happenings.c and the spaces that run it. */
typedef struct {
    char name[16];
    float at[MOD_BOARD_HAPPENING_SPACE_MAX][2]; /* Blender x y */
    int num;
} MODBOARDHAPPENING;
/* A "place" line: a named point of the board its events use. */
#define MOD_SHOP_NONE (-1) /* shop: no model, the board draws its own */
#define MOD_BOARD_PLACE_MAX 8
typedef struct {
    char name[16];
    float at[3]; /* Blender x y z */
} MODBOARDPLACE;
/* An "arm" line: an arm out of the water (mp4/boards/custom/arms.c). */
#define MOD_BOARD_ARM_MAX 24
typedef struct {
    float root[3], top[3]; /* where it leaves the water, and what it holds or leans to (Blender x y z) */
    float hold;            /* above 0: wound round a post of this radius; 0: stands free; below 0: lies over top, that high */
    float size;            /* its radius at the root when full-grown */
    float from;            /* the arms= at which it first shows */
} MODBOARDARM;
/* A "loose" line: a model that comes loose by night (mp4/boards/custom/loose.c). */
#define MOD_BOARD_LOOSE_MAX 40
typedef struct {
    int model;
    float at[3], to[3]; /* its place, and how far it drifts (Blender x y z) */
    float turn[3];      /* degrees about the game's x, y and z by then */
    float from;         /* the wake= at which it first stirs */
    float orbit, lift;  /* orbit 1 or -1: turns round the place "heart", which rises by lift */
    int life;           /* MOD_LIFE_*: an "alive" line instead; it stays where it is */
    float much;         /* breathe: how far it swells; the others: the way it looks as built, in degrees */
} MODBOARDLOOSE;
#define MOD_LIFE_BREATHE 1 /* swells and sinks, slowly */
#define MOD_LIFE_WATCH 2   /* turns after the player whose turn it is */
#define MOD_LIFE_STARE 3   /* the same, but only while nobody sees it */
/* An "orb" line: an orb the board offers, in place of the "base" board's list. The layout of
 * capsule.c's CAPSULE_LIST. */
#define MOD_BOARD_ORB_MAX 32
typedef struct {
    signed char id;         /* MP6's orb number; -1 ends the list */
    signed char price[3];   /* by day and for 2nd place, 1st place at night, 3rd and 4th at night */
    signed char odds[3][4]; /* 1st..4th place: orb spaces in the first half, in the second half, shops */
} MODBOARDORB;
#define MOD_BOARD_ROOM_MAX 256 /* light_grid rooms: up to 16x16 */

/* MP6 board slots, as used by the "base", "music" and "shop" settings. */
enum {
    MOD_MP6_TREETOP,   /* Towering Treetop */
    MOD_MP6_GARAGE,    /* E. Gadd's Garage */
    MOD_MP6_FAIRE,     /* Faire Square */
    MOD_MP6_SNOWFLAKE, /* Snowflake Lake */
    MOD_MP6_CASTAWAY,  /* Castaway Bay */
    MOD_MP6_CLOCKWORK, /* Clockwork Castle */
    MOD_MP6_BOARD_NUM
};

typedef struct {
    char id[4];                        /* "w30" */
    char name[MOD_BOARD_NAME_MAX];     /* shown in the board picker */
    int base;                          /* MP6 board whose engine tables are used (orbs, ...) */
    int music[2];                      /* day/night music stream numbers */
    int shop;                          /* MP6 board whose shop model is used */
    float shopScale;                   /* shop_scale: the shop's size (model, shopkeeper, spacing); 1 as MP6 */
    unsigned char sky[2][3];           /* day/night background colour */
    unsigned char sun[2][3];           /* day/night sun colour */
    float sunDir[3];                   /* sun direction */
    char picker[MOD_BOARD_WELCOME_MAX];  /* its text in Party Mode's board picker; empty: it has no card there */
    char welcome[MOD_BOARD_WELCOME_MAX]; /* opening greeting (plain text, newlines kept) */
    int cameraOrbit;                   /* camera = orbit: view from outside, round the centre */
    float cameraZoom;                  /* camera_zoom: distance multiplier (1 = MP6's) */
    float cameraPitch;                 /* camera_pitch: degrees added to MP6's -35 (negative = steeper) */
    int orbitCentreSet;                /* orbit_centre given (else the spaces' centre) */
    float orbitCentre[2];              /* orbit_centre: Blender x y (game x, -z) */
    float orbitRadius[2];              /* orbit_radius: inner, outer; 0 0 = from the board size */
    float wrap[2];                     /* wrap: the board repeats every wrap[0] in Blender x and
                                        * wrap[1] in Blender y (game x, z); 0 = no wrap */
    int fogSet;                        /* fog given */
    float fog[2];                      /* fog: start and end distance from the camera */
    unsigned char fogColor[3];         /* fog colour */
    float lightGrid[3];                /* light_grid: room size, then the Blender x y of the grid's
                                        * south-west corner; size 0 = no room lighting */
    int lightGridNum[2];               /* light_grid: rooms east, rooms north */
    float lightLevels[4];              /* light_levels: bright, lit, dim, dark brightness */
    float freelookPad;                 /* freelook_pad: padding block size */
    int freelookModel[2];              /* freelook_pad: model hidden in free-look, first padding block model */
    int freelookPadVariants;           /* freelook_pad: padding block models */
    int freelookPadTile;               /* freelook_pad: the blocks repeat every this many blocks */
    int freelookNear;                  /* freelook_pattern: no padding blocks this many blocks from the board */
    char freelookPattern[65];          /* freelook_pattern: tile x tile block models, '.' none, "" any */
    int twoWay;                        /* two_way: links go both ways; players never turn back */
    int roomTemplateFirst;             /* room_templates: model number of template 0; -1 = no templates */
    int roomTemplateNum;               /* room_templates: how many template models */
    int roomCellsSet;                  /* room_cells given for every light_grid room */
    unsigned char roomTemplate[MOD_BOARD_ROOM_MAX]; /* room_cells: template of each room (light_grid order) */
    unsigned char roomRot[MOD_BOARD_ROOM_MAX];      /* room_cells: quarter turns anticlockwise (seen from above) */
    char script[16];                   /* script: board script name ("space"), "" none */
    unsigned long long dayModels;      /* day_models: models (bit n = model n) shown only by day */
    unsigned long long nightModels;    /* night_models: models shown only by night */
    MODBOARDSTAGE stage[MOD_BOARD_STAGE_MAX]; /* stage lines, in order */
    int stageNum;
    MODBOARDHAPPENING happening[MOD_BOARD_HAPPENING_MAX]; /* happening lines */
    int happeningNum;
    MODBOARDPLACE place[MOD_BOARD_PLACE_MAX]; /* place lines */
    int placeNum;
    int booF;                          /* boo = x y: Boo is met on the space nearest here (Blender), at night, and comes from place "boo" */
    float boo[2];
    int booOnceF;                      /* boo_once = 1: each player meets it once a night, however often they pass */
    float present[2];                  /* present = x y | file num: the present shop is the shop space nearest here (Blender) */
    int itemFile, itemFileNum;         /* item_files: models of the .bin a board script loads itself, never part of the scene */
    int aimTicks[3];                   /* aim_ticks: ticks the "space" script's travel target stays on a space for 1, 20 and 50 coins; 0 = its own */
    int presentFile, presentFileNum;   /* files of the .bin with its presents and, last, its coal; 0: no such shop */
    MODBOARDARM arm[MOD_BOARD_ARM_MAX]; /* arm lines */
    int armNum;
    MODBOARDLOOSE loose[MOD_BOARD_LOOSE_MAX]; /* loose lines */
    int looseNum;
    MODBOARDORB orb[MOD_BOARD_ORB_MAX + 1]; /* orb lines */
    int orbNum;                        /* 0: the base board's orbs */
    unsigned long long levelModels;    /* level_models: never bent (skies, the god) */
    unsigned long long foldSinks;      /* fold_sinks: go below the ground while an event folds the board */
    int vertexLight;                   /* vertex_light: the sun lights vertex-coloured materials too */
    float island[MOD_BOARD_ISLAND_MAX][6]; /* islands: Blender centre x y, drift x y z, tilt in degrees */
    int islandNum;
    int bowlF;                         /* bowl = x y: the stages' fold is a bowl round this place (Blender), not round the player */
    float bowl[2];
    float islandGap;                   /* island_gap: how wide the blend between two islands is */
    int roadModel;                     /* road_model: the script's night road model; -1 none */
    int shyGuyFile;                    /* shy_guy: file of the .bin with the events' Shy Guy; -1 MP4's own */
    int stationModel;                  /* station_model: the script's turning station model; -1 none */
} MODBOARDINFO;

/* Looks for data/w30.bin .. w39.bin and (re)reads their settings files. Returns how many exist. */
int ModBoardScan(void);

/* Settings of board n (0-9), or NULL when data/w3n.bin was not found by the last scan. Scans
 * once on first use. */
const MODBOARDINFO *ModBoardInfoGet(int n);

/* Board n's index in the list of existing boards, and the reverse. -1 when out of range. */
int ModBoardListIndex(int n);
int ModBoardListBoard(int listIndex);

/* The custom board picked for the current party (0-9), or -1 when the party is on an MP6 board.
 * ModBoardActiveSet(-1) clears it. Call it after mbSaveInit, which clears boardWork. */
int ModBoardActiveGet(void);
void ModBoardActiveSet(int n);

/* Party Mode's board picker (mdparty.c patch). The board chosen from the custom list waits here
 * until the party's save data is set up (-1 = an MP6 board). */
void ModBoardPendingSet(int n);
int ModBoardPendingGet(void);

/* The custom board with a card in the picker, after MP6's six: the first whose settings have a "picker" line, or -1.
 * Reads the settings again. */
int ModBoardFeaturedGet(void);

/* That board's "picker" text as a window message (a pointer, as a message number). */
unsigned int ModBoardPickerMes(void);

/* MP6 board slot whose tables board n uses (its "base" setting); 0 when there is no board n. */
int ModBoardBaseGet(int n);

/* Data directory number (MOD_DATANUM(n, 0)) of the active board, or -1. */
int ModBoardDataDirGet(void);

#endif
