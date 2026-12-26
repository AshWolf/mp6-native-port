/* MP7's pick screen (its board's EventCharSelectMulti), for eight-player play: one two-sided
 * medallion per team, a teammate's portrait on each face. The stick flips it, A confirms, 20
 * seconds at most (counted down for the last 10); computers flip it a few times. The medallion
 * and portraits are MP7's own, read from its disc (capsule.bin 0x55, 0x56). */
#include "dolphin.h"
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

#include <math.h>
#include <stdio.h>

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

/* MP7's portrait banks: Mario..Toad, Boo, Toadette (no Koopa Kid). */
static int Bank(int charNo) { return charNo == 10 ? 9 : charNo; }

int mp7_pick_has_art(int charNo) { return charNo >= 0 && charNo <= 10 && charNo != 9; }

static void PanelCreate(PANEL *p, int a, int b)
{
    void *data;

    p->model = Hu3DModelCreateData(MP7_DATANUM(0x000F0055));
    Hu3DModelLayerSet(p->model, 7);
    Hu3DModelCameraSet(p->model, HU3D_CAM0);
    mp6_world_bend_straight(p->model, 1); /* it belongs to the screen, not to a folded board */
    /* One read each: killing an animation frees its data. */
    data = HuDataSelHeapReadNum(MP7_DATANUM(0x000F0056), HU_MEMNUM_OVL, HEAP_MODEL);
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
