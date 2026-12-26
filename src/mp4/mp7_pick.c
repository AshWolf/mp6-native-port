/* MP7's pick screen (its board's EventCharSelectMulti), for eight-player play: one two-sided
 * medallion per team, a teammate's portrait on each face. The stick flips it, A confirms, 20
 * seconds at most (counted down for the last 10); computers flip it a few times. The medallion
 * and portraits are MP7's own, read from its disc (capsule.bin 0x55, 0x56). */
#include "dolphin.h"
#include "game/animdata.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/board/audio.h"
#include "game/board/window.h"
#include "mp7_board.h"
#include "mp7_data.h"
#include "msm_se.h"
#include "mp6_world_bend.h"
#include "mp6_texture.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define TIME_MAX (20 * 60)
#define TIME_SHOWN (10 * 60)
#define DEPTH 500.0f
#define APPEAR 18
#define FLIP 12

typedef struct {
    HU3D_MODELID model;
    HU3D_ANIMID front, back;
    int face;          /* 0: the first teammate shows */
    float from, to;    /* the flip, degrees */
    int flipT, doneT;
    int done;
    int flips, wait;   /* a computer's: flips left, frames to the next move */
    int held;          /* a stick was already over */
} PANEL;

/* MP7's portrait banks: Mario..Toad, Boo, Toadette, two more. No Koopa Kid: only a costume of his has a picture. */
#define FACES 12
#define FACE_W 56

extern void *mp6_costume_card(int charNo); /* src/audio/costume_voice.c: 128 wide, RGB5A3, the portrait on top */

static int Bank(int charNo) { return charNo == 10 ? 9 : charNo == 9 ? FACES - 1 : charNo; }

int mp7_pick_has_art(int charNo)
{
    return charNo >= 0 && charNo <= 10 && (charNo != 9 || mp6_costume_card(charNo) != NULL);
}

static u32 Be(const u8 *p, int n)
{
    u32 v = 0;

    while (n-- > 0) v = v << 8 | *p++;
    return v;
}

/* A costume's own portrait: what is inside its card's frame, on the round face of the medallion. */
static void FacePut(u8 *pic, int bank, const u8 *card)
{
    int x, y, i, u, v;

    for (y = 0; y < FACE_W; y++) for (x = 0; x < FACE_W; x++) {
        float dx = x + 0.5f - FACE_W / 2, dy = y + 0.5f - FACE_W / 2, sum[3] = { 0.0f, 0.0f, 0.0f };

        if (dx * dx + dy * dy > 27.0f * 27.0f) {
            mp6_rgb5a3_put(pic, FACE_W, x, bank * FACE_W + y, 0x8000);
            continue;
        }
        for (i = 0; i < 9; i++) {
            int c;

            u = (int)(64.0f + (dx + (i % 3 - 1) / 3.0f) * 1.68f);
            v = (int)(64.0f + (dy + (i / 3 - 1) / 3.0f) * 1.68f);
            c = mp6_rgb5a3_get(card, 128, u, v);
            for (int k = 0; k < 3; k++) {
                sum[k] += c & 0x8000 ? (float)(c >> (10 - 5 * k) & 31) : (float)(c >> (8 - 4 * k) & 15) * 31.0f / 15.0f;
            }
        }
        mp6_rgb5a3_put(pic, FACE_W, x, bank * FACE_W + y,
            0x8000 | (int)(sum[0] / 9.0f + 0.5f) << 10 | (int)(sum[1] / 9.0f + 0.5f) << 5 | (int)(sum[2] / 9.0f + 0.5f));
    }
}

/* MP7's portraits; with a costume among the two, a copy with the costumes' own. */
static void *Portraits(int a, int b)
{
    u8 *disc = HuDataSelHeapReadNum(MP7_DATANUM(0x000F0056), HU_MEMNUM_OVL, HEAP_MODEL), *own, *bmp;
    const int both[2] = { a, b };
    u32 head, bytes = FACE_W * FACE_W * FACES * 2;
    int i;

    if (disc == NULL || (mp6_costume_card(a) == NULL && mp6_costume_card(b) == NULL)) return disc;
    bmp = disc + Be(disc + 16, 4);
    head = Be(bmp + 16, 4);
    if ((bmp[1] & 0xF) != ANIM_BMP_CMPR || Be(bmp + 4, 2) != FACE_W || Be(bmp + 6, 2) != FACE_W * FACES || head > 0x1000) {
        return disc;
    }
    own = HuMemDirectMallocNum(HEAP_MODEL, head + bytes, HU_MEMNUM_OVL);
    if (own == NULL) return disc;
    memcpy(own, disc, head);
    for (i = 0; i < FACE_W * FACE_W * FACES; i++) {
        mp6_rgb5a3_put(own + head, FACE_W, i % FACE_W, i / FACE_W, mp6_cmpr_get(disc + head, FACE_W, i % FACE_W, i / FACE_W));
    }
    for (i = 0; i < 2; i++) {
        if (mp6_costume_card(both[i]) != NULL) FacePut(own + head, Bank(both[i]), mp6_costume_card(both[i]));
    }
    bmp = own + Be(own + 16, 4);
    bmp[0] = 16;
    bmp[1] = (u8)((bmp[1] & 0xF0) | ANIM_BMP_RGB5A3);
    for (i = 0; i < 4; i++) bmp[8 + i] = (u8)(bytes >> (24 - 8 * i));
    HuDataClose(disc);
    return own;
}

static void PanelCreate(PANEL *p, int a, int b)
{
    void *data;

    p->model = Hu3DModelCreateData(MP7_DATANUM(0x000F0055));
    Hu3DModelLayerSet(p->model, 7);
    Hu3DModelCameraSet(p->model, HU3D_CAM0);
    mp6_world_bend_straight(p->model, 1); /* it belongs to the screen, not to a folded board */
    /* One read each: killing an animation frees its data. */
    data = Portraits(a, b);
    p->front = Hu3DAnimCreate(data, p->model, "s3_ev6601");
    p->back = Hu3DAnimLink(p->front, p->model, "s3_ev8001");
    Hu3DAnmNoSet(p->front, Bank(a));
    Hu3DAnmNoSet(p->back, Bank(b));
}

/* Stands the panel at screen (x, y), facing the camera, at `size` of its full size. */
static void PanelPlace(PANEL *p, float x, float y, float size)
{
    const HU3D_CAMERA *cam = &Hu3DCamera[0];
    float dx = cam->pos.x - cam->target.x, dy = cam->pos.y - cam->target.y, dz = cam->pos.z - cam->target.z;
    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    float angle, k = p->flipT < FLIP ? sinf(1.5707963f * (float)p->flipT / FLIP) : 1.0f;
    HuVecF screen, world;
    Mtx turn;

    screen.x = x;
    screen.y = y;
    screen.z = DEPTH;
    Hu3D2Dto3D(&screen, HU3D_CAM0, &world);
    Hu3DModelPosSet(p->model, world.x, world.y, world.z);
    if (len > 0.0f) {
        Hu3DModelRotSet(p->model, -asinf(dy / len) * 57.29578f, atan2f(dx, dz) * 57.29578f, 0.0f);
    }
    angle = p->from + (p->to - p->from) * k;
    MTXRotDeg(turn, 'y', angle);
    Hu3DModelMtxSet(p->model, &turn);
    size *= 0.5f * DEPTH / 1000.0f; /* MP7 stands them at depth 1000; its camera is narrower */
    Hu3DModelScaleSet(p->model, size, size, size);
}

static void Flip(PANEL *p, int way)
{
    p->face ^= 1;
    p->from = p->to;
    p->to += 180.0f * way;
    p->flipT = 0;
    mbAudFXPlay(MSM_SE_CMN_01);
}

static void Confirm(PANEL *p, int team, int human)
{
    p->done = 1;
    p->doneT = 0;
    mbAudFXPlay(MSM_SE_CMN_03);
    if (human) omVibrate((s16)team, 20, 4, 4);
}

void mp7_pick_run(const int first[4], const int second[4], const int plays[4], int pick[4])
{
    static char prompt[96];
    PANEL panel[4];
    int i, t, shown = -1, win, left = 4, out = 0, num = 0, at;

    OSReport("[MP7] pick screen\n");
    for (i = 0; i < 4; i++) {
        PANEL *p = &panel[i];
        pick[i] = first[i];
        if (!plays[i]) continue;
        num++;
        PanelCreate(p, first[i], second[i]);
        p->face = 0;
        p->from = p->to = 0.0f;
        p->flipT = FLIP;
        p->doneT = 0;
        p->done = 0;
        p->held = 1;
        p->flips = mbRandMod(3);
        p->wait = 30 + mbRandMod(60);
    }
    /* \016\001 is the stick's picture, \016\003 the A button's */
    snprintf(prompt, sizeof(prompt), "\016\001\020Choose\020\020\020\020\016\003\020Confirm");
    win = mbWinCreateHelp((u32)(uintptr_t)prompt);

    for (t = 0; out < 15; t++) {
        float grow = t < APPEAR ? sinf(1.5707963f * (float)t / APPEAR) : 1.0f;
        int time = TIME_MAX - t;

        for (at = 0, i = 0; i < 4; i++) {
            if (!plays[i]) continue;
            PANEL *p = &panel[i];
            int human = !GwPlayer[i].comF, pad = GwPlayer[i].padNo;
            float size = grow;

            if (p->flipT < FLIP) p->flipT++;
            if (p->done) {
                if (++p->doneT < 16) size *= 1.0f + 0.25f * sinf(3.14159265f * p->doneT / 16.0f);
            } else if (t >= APPEAR && human) {
                int way = 0, stick = HuPadSubStkX[pad] > 32 ? 1 : HuPadSubStkX[pad] < -32 ? -1 : 0;
                if (HuPadDStkRep[pad] & PAD_BUTTON_LEFT) way = -1;
                else if (HuPadDStkRep[pad] & PAD_BUTTON_RIGHT) way = 1;
                else if (stick != 0 && !p->held) way = stick; /* the second teammate's stick */
                p->held = stick != 0;
                if (HuPadBtnDown[pad] & PAD_BUTTON_A) Confirm(p, i, 1);
                else if (way != 0 && p->flipT >= FLIP) Flip(p, way);
                else if (time <= 0) Confirm(p, i, 1);
            } else if (t >= APPEAR && --p->wait <= 0) {
                if (p->flips > 0) {
                    p->flips--;
                    Flip(p, mbRandMod(2) ? 1 : -1);
                    p->wait = 20 + mbRandMod(60);
                } else {
                    Confirm(p, i, 0);
                }
            }
            if (out > 0) size *= 1.0f - (float)out / 15.0f;
            PanelPlace(p, 576.0f * ++at / (num + 1), 170.0f, size);
        }
        for (left = 0, i = 0; i < 4; i++) left += plays[i] && (!panel[i].done || panel[i].doneT < 30);
        if (left == 0) out++;
        /* The last ten seconds, in the prompt. */
        if (left > 0 && time <= TIME_SHOWN && time > 0 && (time + 59) / 60 != shown) {
            shown = (time + 59) / 60;
            mbWinKill((s16)win);
            snprintf(prompt, sizeof(prompt), "\016\001\020Choose\020\020\020\020\016\003\020Confirm\020\020\020\020%d", shown);
            win = mbWinCreateHelp((u32)(uintptr_t)prompt);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        if (!plays[i]) continue;
        pick[i] = panel[i].face ? second[i] : first[i];
        Hu3DAnimKill(panel[i].back);
        Hu3DAnimKill(panel[i].front);
        Hu3DModelKill(panel[i].model);
    }
    mbWinKill((s16)win);
}
