/* A custom board's own pictures in MP6's menus, where its base board's would be. All are files of the mod folder, and
 * a board without one keeps the base board's picture. w3n is what the board says they start with (MBEXTINFO files):
 *
 *   data/w3n_logo.tex         the logo that starts a party and heads the pause screen
 *   data/w3n_card.tex         its card in the board picker: day and night (the back) side by side, 512x256
 *   data/w3n_menu_day.tex     the paint splash behind Party Mode's menu, 256x256
 *   data/w3n_menu_night.tex
 *
 * The files: "RPIC" (result_picture.c), width and height (big-endian 16 bit), RGB5A3 texels as the GameCube lays them
 * out; the logo is "CPIC", with 256 RGB5A3 colours between the size and its texels of a byte each, as MP6's logos are.
 * Sizes must be MP6's own. The sign with the board's name needs
 * no file: it is lettered here (src/gx/ui/board_banner.cpp). */
#include "dolphin.h"
#include "game/animdata.h"
#include "datadir_enum.h"

#include "mp6_board_ext.h"
#include "mp4_data.h" /* mod_file_read */

#include <stdio.h>
#include <string.h>

#define BP_HEAD 8
#define BP_BOARD_NUM 6 /* MP6's party boards */
#define LOGO_W 256
#define LOGO_H 192
#define LOGO_FIRST 68 /* board.bin: the logos of MP6's six party boards, in board order */
#define PAL_BYTES 512

enum { P_CARD, P_DAY, P_NIGHT, P_SIGN, P_NUM }; /* the card is a seventh, the others stand in for the base board's */

static const struct {
    const char *name;
    int w, h;
} pictureTbl[P_SIGN] = { { "card", 512, 256 }, { "menu_day", 256, 256 }, { "menu_night", 256, 256 } };

#define P_BYTES (512 * 256 * 2)

/* Outside the game's heap: MP6 frees its own pictures with their files, never these. */
static _Alignas(32) unsigned char own[P_NUM][P_BYTES];
static void *retail[P_NUM]; /* what the picture now replaced by own[] showed */
static unsigned char fileBuf[BP_HEAD + P_BYTES];

static int PictureRead(int board, const char *name, const char *magic, int w, int h, int bytes)
{
    char path[48];
    int size;

    snprintf(path, sizeof(path), "%s_%s.tex", mbExtInfoGet(board)->files, name);
    size = mod_file_read(path, fileBuf, sizeof(fileBuf));
    if (size <= 0) return 0; /* the board has none */
    if (size != BP_HEAD + bytes || memcmp(fileBuf, magic, 4) || (fileBuf[4] << 8 | fileBuf[5]) != w || (fileBuf[6] << 8 | fileBuf[7]) != h) {
        printf("[CUSTOM] cannot use %s: not a %s of %dx%d\n", path, magic, w, h);
        return 0;
    }
    printf("[CUSTOM] picture: %s\n", path);
    return 1;
}

static u32 Be32(const unsigned char *p)
{
    return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}

/* Whether the party's custom board has a logo: only then does its party start with one (board/opening.c). */
int mp6_board_logo_has(void)
{
    char path[48];
    const MBEXTINFO *info = mbExtActiveInfo();

    if (info == NULL) return 0;
    snprintf(path, sizeof(path), "%s_logo.tex", info->files);
    return mod_file_read(path, NULL, 0) > 0;
}

/* Called with every file just unpacked, still as on the disc (costume_voice.c): the logo goes in over the base
 * board's, which MP6 loads by the board's number. */
void mp6_board_logo_patch(int dataNum, void *data)
{
    unsigned char *anim = data, *bmp;
    int dir = dataNum & ~0xFFFF, no = (dataNum & 0xFFFF) - LOGO_FIRST;
    const MBEXTINFO *info;

    if (no < 0 || no >= BP_BOARD_NUM || (dir != DATA_board && dir != DATA_board_us) || anim == NULL) return;
    info = mbExtActiveInfo();
    if (info == NULL || info->base != no || Be32(anim + 16) > 0x1000) return;
    bmp = anim + Be32(anim + 16);
    /* 256 colours, and as many texels as ours: anything else is not the picture this expects */
    if ((bmp[1] & 0xF) != 3 || (((bmp[2] << 8 | bmp[3]) & 0x7FFF) != 256) || Be32(bmp + 8) != LOGO_W * LOGO_H) return;
    if (!PictureRead(mbExtActiveGet(), "logo", "CPIC", LOGO_W, LOGO_H, PAL_BYTES + LOGO_W * LOGO_H)) return;
    memcpy(anim + Be32(bmp + 12), fileBuf + BP_HEAD, PAL_BYTES);
    memcpy(anim + Be32(bmp + 16), fileBuf + BP_HEAD + PAL_BYTES, LOGO_W * LOGO_H);
}

static ANIMBMP *PictureBmp(int k, int slot, ANIMDATA **pictures)
{
    return pictures[k == P_SIGN ? 15 + slot : 2 + k + 2 * slot]->bmp;
}

/* Board n's card for the picker: its base board's (`cards` is the menu's six) with its own picture, if it has one.
 * Good as long as the menu's own are; never freed. */
ANIMDATA *mp6_menu_board_card(int n, ANIMDATA **cards)
{
    static ANIMDATA card;
    static ANIMBMP bmp;
    int w = pictureTbl[P_CARD].w, h = pictureTbl[P_CARD].h;

    card = *cards[mbExtInfoGet(n)->base];
    bmp = *card.bmp;
    card.bmp = &bmp;
    card.useNum = 0x4000; /* the models that show it count down when they go */
    if ((bmp.dataFmt & 0xF) == 2 && bmp.sizeX == w && bmp.sizeY == h && PictureRead(n, pictureTbl[P_CARD].name, "RPIC", w, h, w * h * 2)) {
        memcpy(own[P_CARD], fileBuf + BP_HEAD, w * h * 2);
        DCStoreRange(own[P_CARD], P_BYTES);
        bmp.data = own[P_CARD];
        GXInvalidateTexAll();
    }
    return &card;
}

/* Party Mode's menu: board n's pictures in place of its base board's, or all of MP6's back for -1. `pictures` is
 * the menu's own table (mdparty.c): a day and a night splash for each board from 3 on, and the six signs from 15 on.
 * Only what is in it now is touched, so a menu closed while dressed needs nothing. */
void mp6_menu_board_dress(int n, ANIMDATA **pictures)
{
    int slot, k;

    /* MP6's all back first: the next board may stand on another one's place */
    for (slot = 0; slot < BP_BOARD_NUM; slot++) {
        for (k = P_DAY; k < P_NUM; k++) {
            ANIMBMP *bmp = PictureBmp(k, slot, pictures);

            if (bmp->data == own[k]) bmp->data = retail[k];
        }
    }
    if (n >= 0) {
        slot = mbExtInfoGet(n)->base;
        for (k = P_DAY; k < P_NUM; k++) {
            ANIMBMP *bmp = PictureBmp(k, slot, pictures);

            if ((bmp->dataFmt & 0xF) != 2) continue;
            if (k == P_SIGN) {
#ifndef MP6_HEADLESS_BUILD
                extern int mp6_board_sign_paint(void *sign, int w, int h, const char *name);
                int bytes = bmp->sizeX * bmp->sizeY * 2;

                if (bytes > P_BYTES) continue;
                memcpy(own[k], bmp->data, bytes);
                if (!mp6_board_sign_paint(own[k], bmp->sizeX, bmp->sizeY, mbExtInfoGet(n)->name)) continue;
#else
                continue;
#endif
            } else {
                int w = pictureTbl[k].w, h = pictureTbl[k].h;

                if (bmp->sizeX != w || bmp->sizeY != h || !PictureRead(n, pictureTbl[k].name, "RPIC", w, h, w * h * 2)) continue;
                memcpy(own[k], fileBuf + BP_HEAD, w * h * 2);
            }
            DCStoreRange(own[k], P_BYTES);
            retail[k] = bmp->data;
            bmp->data = own[k];
        }
    }
    GXInvalidateTexAll();
}
