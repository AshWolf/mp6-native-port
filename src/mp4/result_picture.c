/* A custom board's own picture behind the results screen that follows a minigame, instead of MP6's scrolling checker
 * (compat/decomp/src/REL/resultDll). It is data/w3n_result_day.tex or _night.tex of the mod folder; a board without
 * them, and MP6's own boards, keep the checker.
 *
 * The file: "RPIC", then width and height (big-endian 16 bit, both multiples of 4, at most 1024), then the texels as
 * the GameCube lays out RGB5A3 (4x4 tiles, big-endian). porting/village/result_picture.py makes Chrismouth's. It is
 * drawn centred and large enough to cover the screen, its shape kept: 16:10 covers a 16:9 window.
 */
#include "dolphin.h"
#include "game/memory.h"
#include "game/sprite.h"

#include "mod_board.h"
#include "mp6_board_ext.h"
#include "mp4_data.h" /* mod_file_read */
#include "mp6_widescreen.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RP_HEAD 8
#define RP_MAX_SIDE 1024
#define RP_SCREEN_W 576.0f
#define RP_SCREEN_H 480.0f

static HUSPR_GROUPID pictureGroup = HUSPR_GROUP_NONE; /* game state, as the sprite it names */

void mp6_result_picture_kill(void);

/* The screen's picture for the party's board, if it has one: 1 and it is drawn where the checker's tiles go (their
 * priority and draw number), 0 otherwise. */
int mp6_result_picture_show(int nightF)
{
    const char *test = getenv("MP6_TEST_RESULT_BOARD"); /* as mod_board.c: the screen alone, for w3n */
    int board = test != NULL ? atoi(test) : mbExtActiveGet();
    unsigned char head[RP_HEAD], *file;
    char path[48];
    int size, w, h;
    u32 bytes;
    ANIMDATA *anim;
    void *texels;
    HUSPRID sprite;
    float scale, cover;

    pictureGroup = HUSPR_GROUP_NONE;
    if (board < 0 || board >= MOD_BOARD_MAX) return 0;
    snprintf(path, sizeof(path), "data/w3%d_result_%s.tex", board, nightF ? "night" : "day");
    size = mod_file_read(path, NULL, 0);
    if (size <= 0) return 0; /* the board has none */
    if (size < RP_HEAD || size > RP_HEAD + RP_MAX_SIDE * RP_MAX_SIDE * 2 || (file = (unsigned char *)malloc((size_t)size)) == NULL) {
        printf("[CUSTOM] results picture: cannot use %s\n", path);
        return 0;
    }
    w = h = 0;
    if (mod_file_read(path, file, size) == size) {
        memcpy(head, file, RP_HEAD);
        if (!memcmp(head, "RPIC", 4)) {
            w = head[4] << 8 | head[5];
            h = head[6] << 8 | head[7];
        }
    }
    bytes = (u32)w * (u32)h * 2;
    if (w < 4 || h < 4 || w > RP_MAX_SIDE || h > RP_MAX_SIDE || (w & 3) || (h & 3) || (u32)(size - RP_HEAD) != bytes) {
        printf("[CUSTOM] results picture: cannot use %s\n", path);
        free(file);
        return 0;
    }
    texels = HuMemDirectMalloc(HEAP_MODEL, bytes);
    anim = texels != NULL ? HuSprAnimMake((s16)w, (s16)h, ANIM_BMP_RGB5A3) : NULL;
    if (anim == NULL) {
        if (texels != NULL) HuMemDirectFree(texels);
        free(file);
        return 0;
    }
    memcpy(texels, file + RP_HEAD, bytes);
    free(file);
    DCFlushRange(texels, bytes);
    anim->bmp->data = texels; /* freed with the sprite */

    pictureGroup = HuSprGrpCreate(1);
    sprite = pictureGroup != HUSPR_GROUP_NONE ? HuSprCreate(anim, 256, 0) : HUSPR_NONE;
    if (sprite == HUSPR_NONE) {
        HuSprAnimKill(anim);
        mp6_result_picture_kill();
        return 0;
    }
    HuSprGrpMemberSet(pictureGroup, 0, sprite);
    HuSprDrawNoSet(pictureGroup, 0, 64);
    scale = (RP_SCREEN_W + 2.0f * mp6_widescreen_half_width_delta()) / w;
    cover = RP_SCREEN_H / h;
    if (cover > scale) scale = cover;
    HuSprPosSet(pictureGroup, 0, RP_SCREEN_W / 2, RP_SCREEN_H / 2);
    HuSprScaleSet(pictureGroup, 0, scale, scale);
    printf("[CUSTOM] results picture: %s\n", path);
    return 1;
}

void mp6_result_picture_kill(void)
{
    if (pictureGroup != HUSPR_GROUP_NONE) {
        HuSprGrpKill(pictureGroup);
        pictureGroup = HUSPR_GROUP_NONE;
    }
}
