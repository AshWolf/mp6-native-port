#include "REL/m782DLL.h"
#include "REL/m782DLL_vec.h"
#include "game/sprite.h"

static inline void *M782_VecData(M782_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M782_VecFree(M782_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_F210(data);
}

/* ---- controllers.cpp: the pad and the computer ---- */

struct M782_TABLE_s *lbl_1_bss_0; /* the card table */


extern void *lbl_1_data_60[];
extern void *lbl_1_data_70[];
extern void *lbl_1_data_80[];
extern void *lbl_1_data_90[];
extern void *lbl_1_data_A0[];


M782_PTMF lbl_1_data_0 = { 0, -1, fn_1_7C0 };
M782_PTMF lbl_1_data_C = { 0, -1, fn_1_8D4 };
M782_PTMF lbl_1_data_18 = { 0, -1, fn_1_918 };
M782_PTMF lbl_1_data_24 = { 0, -1, fn_1_95C };
M782_PTMF lbl_1_data_30 = { 0, -1, fn_1_610 };
M782_PTMF lbl_1_data_3C = { 0, -1, fn_1_614 };
M782_PTMF lbl_1_data_48 = { 0, -1, fn_1_610 };
M782_PTMF lbl_1_data_54 = { 0, -1, fn_1_610 };

#define M782_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))

M782_CTRL *fn_1_0(M782_CTRL *ctrl, M782_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_80;
    ctrl->player = player;
    return ctrl;
}

M782_CTRL *fn_1_14(M782_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_80;
        if (del > 0) {
            fn_1_F210(ctrl);
        }
    }
    return ctrl;
}

void fn_1_6C(M782_CTRL *ctrl)
{
    ctrl->input[0] = 0;
    ctrl->input[1] = 0;
    ((void (*)(M782_CTRL *, u8 *))ctrl->vtbl[3])(ctrl, ctrl->input);
}

M782_CTRL *fn_1_BC(M782_CTRL *ctrl, M782_GPLAYER *player)
{
    ctrl->vtbl = lbl_1_data_80;
    ctrl->player = player;
    ctrl->vtbl = lbl_1_data_70;
    return ctrl;
}

M782_CTRL *fn_1_DC(M782_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_70;
        if (ctrl) {
            ctrl->vtbl = lbl_1_data_80;
        }
        if (del > 0) {
            fn_1_F210(ctrl);
        }
    }
    return ctrl;
}

/* The pad: two buttons. */
void fn_1_148(M782_CTRL *ctrl, u8 *input)
{
    s32 stick = fn_1_1F9B8(&ctrl->player->player);

    input[0] = (fn_1_1FEF8(&ctrl->player->player) & 0x4000) ? TRUE : FALSE;
    input[1] = (fn_1_1FEF8(&ctrl->player->player) & 0x2000) ? TRUE : FALSE;
}

static inline void M782_Bind(M782_EVDISPATCH *disp, M782_PTMF *ptmf, void *obj, s32 key)
{
    M782_BOUND bound;

    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_1074(disp, &bound, key);
}

M782_COMCTRL *fn_1_1F4(M782_COMCTRL *ctrl, M782_GPLAYER *player, s32 comDif, s32 side)
{
    M782_PTMF ptmf;

    ctrl->base.vtbl = lbl_1_data_80;
    ctrl->base.player = player;
    ctrl->base.vtbl = lbl_1_data_60;
    ctrl->comDif = comDif;
    ctrl->side = side;
    ctrl->sel = 0;
    fn_1_184BC(&ctrl->disp0, 0);
    fn_1_184BC(&ctrl->disp1, 1);
    ptmf = lbl_1_data_0;
    M782_Bind(&ctrl->disp0, &ptmf, ctrl, 0);
    ptmf = lbl_1_data_C;
    M782_Bind(&ctrl->disp0, &ptmf, ctrl, 2);
    ptmf = lbl_1_data_18;
    M782_Bind(&ctrl->disp0, &ptmf, ctrl, 3);
    ptmf = lbl_1_data_24;
    M782_Bind(&ctrl->disp1, &ptmf, ctrl, 2);
    ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(3.0f));
    fn_1_BD4(ctrl);
    {
        M782_PTMF next = lbl_1_data_30;
        ctrl->state = next;
    }
    return ctrl;
}

M782_COMCTRL *fn_1_53C(M782_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_60;
        fn_1_18550(&ctrl->disp1, -1);
        fn_1_18550(&ctrl->disp0, -1);
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_80;
        }
        if (del > 0) {
            fn_1_F210(ctrl);
        }
    }
    return ctrl;
}

void fn_1_5C0(M782_COMCTRL *ctrl, u8 *input)
{
    if (fn_1_EFC8(&ctrl->state)) {
        M782_CALLPTMF2(ctrl->state, ctrl, input);
    }
}

void fn_1_610(M782_COMCTRL *ctrl, u8 *input) { }

/* Presses its button when the stage's pointer reaches the slot it wants. */
void fn_1_614(M782_COMCTRL *ctrl, u8 *input)
{
    s32 slot = ctrl->base.player->slot;
    s32 side = ctrl->side;
    u8 *press = side == 0 ? input : input + 1;
    M782_TABLE *stage = lbl_1_bss_0;
    s32 mode = fn_1_71E8(stage, slot, side);
    s32 at = fn_1_72E8(stage, slot, side);
    BOOL found;
    s32 i;

    switch (mode) {
        case 1:
            if (--ctrl->timer > 0) {
                break;
            }
            if (ctrl->count > 0) {
                if (at == ctrl->target) {
                    break;
                }
                *press = TRUE;
                ctrl->count--;
                found = FALSE;
                for (i = 0; i < 3; i++) {
                    if (ctrl->wants[i] == ctrl->vals[at]) {
                        found = TRUE;
                        break;
                    }
                }
                if (found) {
                    fn_1_ED0(ctrl);
                }
                else {
                    fn_1_D2C(ctrl);
                }
            }
            else if (at == ctrl->target) {
                *press = TRUE;
                fn_1_D2C(ctrl);
            }
            break;
        case 0:
            if (at != ctrl->target && --ctrl->timer <= 0) {
                *press = TRUE;
                fn_1_D2C(ctrl);
            }
            break;
    }
}

static inline s32 M782_TargetOf(M782_COMCTRL *ctrl, s32 want)
{
    s32 i;
    float n;

    for (i = 0; i < 5; i++) {
        if (ctrl->vals[i] == want) {
            break;
        }
    }
    if (ctrl->side == 0) {
        n = 5.0f;
    }
    else {
        n = 5.0f;
    }
    return (i + (s32)n) % 5;
}

/* Round start: reads the values and what it wants. */
void fn_1_7C0(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    M782_TABLE *stage = lbl_1_bss_0;
    s32 slot = ctrl->base.player->slot;
    s32 side = ctrl->side;

    fn_1_7230(stage, slot, side, ctrl->vals);
    fn_1_72A4(stage, slot, ctrl->wants);
    ctrl->target = M782_TargetOf(ctrl, ctrl->wants[0]);
}

void fn_1_8D4(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    {
        M782_PTMF next = lbl_1_data_3C;
        ctrl->state = next;
    }
}

void fn_1_918(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    {
        M782_PTMF next = lbl_1_data_48;
        ctrl->state = next;
    }
}

/* A slot stopped: crosses off what it got, then picks the next target. */
void fn_1_95C(M782_COMCTRL *ctrl, M782_EVMSG *msg)
{
    s32 slot = *(s32 *)(size_t)(u32)msg->p2;
    s32 at;
    BOOL done;
    s32 i;

    if (slot != ctrl->base.player->slot) {
        return;
    }
    at = fn_1_72E8(lbl_1_bss_0, slot, ctrl->side);
    if (at == ctrl->target) {
        ctrl->wants[ctrl->sel] = -1;
        for (i = 0; i < 3; i++) {
            if (ctrl->wants[i] != -1) {
                ctrl->sel = i;
                break;
            }
        }
    }
    else {
        for (i = 0; i < 3; i++) {
            if (ctrl->vals[at] == ctrl->wants[i]) {
                ctrl->wants[i] = -1;
            }
        }
    }
    done = TRUE;
    for (i = 0; i < 3; i++) {
        if (ctrl->wants[i] >= 0) {
            done = FALSE;
        }
    }
    if (done) {
        {
            M782_PTMF next = lbl_1_data_54;
            ctrl->state = next;
        }
        return;
    }
    ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
    fn_1_BD4(ctrl);
    ctrl->target = M782_TargetOf(ctrl, ctrl->wants[ctrl->sel]);
}

/* How many wrong presses it makes before the right one. */
void fn_1_BD4(M782_COMCTRL *ctrl)
{
    switch (ctrl->comDif) {
        case 0:
            ctrl->count = fn_1_20E24() % 3 > 0 ? 3 : 2;
            break;
        case 1:
            ctrl->count = fn_1_20E24() % 2 + 2;
            break;
        case 2:
            ctrl->count = fn_1_20E24() % 3 > 0 ? 2 : 1;
            break;
        case 3:
            ctrl->count = fn_1_20E24() % 2;
            break;
        default:
            ctrl->count = fn_1_20E24() % 3 > 0 ? 3 : 2;
            break;
    }
}

void fn_1_D2C(M782_COMCTRL *ctrl)
{
    switch (ctrl->comDif) {
        case 0:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(3.0f));
            break;
        case 1:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
            break;
        case 2:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
            break;
        case 3:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(2.0f));
            break;
        default:
            ctrl->timer = 60.0f * (1.0f + fn_1_20ED0(3.0f));
            break;
    }
}

void fn_1_ED0(M782_COMCTRL *ctrl)
{
    switch (ctrl->comDif) {
        case 0:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(3.0f));
            break;
        case 1:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(2.0f));
            break;
        case 2:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(2.0f));
            break;
        case 3:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(2.0f));
            break;
        default:
            ctrl->timer = 60.0 * (2.5 + fn_1_20ED0(3.0f));
            break;
    }
}

/* Registers a member function of obj with the dispatcher for key. */
void fn_1_1074(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key)
{
    M782_PTMFHANDLER *handler = fn_1_F110(sizeof(M782_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        handler->vtbl = lbl_1_data_90;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_18690(disp, (M782_EVHANDLER *)handler, key);
}

M782_PTMFHANDLER *fn_1_1124(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

M782_PTMFHANDLER *fn_1_117C(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_90;
        if (handler) {
            handler->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

void fn_1_11E8(M782_PTMFHANDLER *handler, M782_EVMSG *msg)
{
    M782_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void *lbl_1_data_60[4] = { NULL, NULL, fn_1_53C, fn_1_5C0 };
void *lbl_1_data_70[4] = { NULL, NULL, fn_1_DC, fn_1_148 };
void *lbl_1_data_80[4] = { NULL, NULL, fn_1_14, NULL };
void *lbl_1_data_90[4] = { NULL, NULL, fn_1_117C, fn_1_11E8 };
void *lbl_1_data_A0[4] = { NULL, NULL, fn_1_1124, NULL };

/* ---- game.cpp: the factory and the minigame script ---- */

extern void *lbl_1_data_B0[];
extern void *lbl_1_data_C0[];


M782_FACTORY *lbl_1_bss_8;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
s32 lbl_1_bss_18;
float lbl_1_bss_1C;
s8 lbl_1_bss_20;

static const u32 lbl_1_rodata_48[4] = { MP7_DATANUM(0xA00000), MP7_DATANUM(0xA00001), MP7_DATANUM(0xA00002), MP7_DATANUM(0xA00003) };
static const HuVecF lbl_1_rodata_58 = { 0.0f, 4500.0f, 2000.0f };
static const HuVecF lbl_1_rodata_64 = { 0.0f, 0.0f, 0.0f };
static const GXColor lbl_1_rodata_70 = { 0xFF, 0xFF, 0xFF, 0xFF };

M782_FACTORY *fn_1_1234(M782_FACTORY *factory)
{
    s32 num;
    s32 i;

    lbl_1_bss_8 = factory;
    fn_1_13C58(&factory->base);
    factory->base.vtbl = lbl_1_data_B0;
    factory->anims.cap = 0;
    factory->anims.size = 0;
    factory->anims.data = NULL;
    factory->models.cap = 0;
    factory->models.size = 0;
    factory->models.data = NULL;
    num = factory->models.size;
    for (i = 0; i < num; i++) {
        fn_1_1D1FC(((M782_MODEL **)factory->models.data)[i], 1);
    }
    fn_1_13D60(&factory->base, 0);
    fn_1_13D60(&factory->base, 2);
    return factory;
}

M782_VECTOR *fn_1_131C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_13B0(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_143C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_14D0(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_FACTORY *fn_1_155C(M782_FACTORY *factory, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (factory) {
        factory->base.vtbl = lbl_1_data_B0;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)factory->anims.data + factory->anims.size;
        for (it = (ANIMDATA **)factory->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_1AFC(&factory->models);
        if (&factory->models && &factory->models && &factory->models && M782_VecData(&factory->models)) {
            M782_VecFree(&factory->models);
        }
        if (&factory->anims && &factory->anims && &factory->anims && M782_VecData(&factory->anims)) {
            M782_VecFree(&factory->anims);
        }
        fn_1_13C74(&factory->base, 0);
        if (factory) {
            lbl_1_bss_8 = NULL;
        }
        if (del > 0) {
            fn_1_F210(factory);
        }
    }
    return factory;
}

/* The four players and their shadows. */
void fn_1_16E8(M782_FACTORY *factory)
{
    u32 dataNum[4];
    HuVecF pos;
    HuVecF target;
    HuVecF dir;
    HuVecF shadowPos;
    HuVecF up;
    GXColor color;
    M782_GPLAYER *player;
    s32 i;

    dataNum[0] = lbl_1_rodata_48[0];
    dataNum[1] = lbl_1_rodata_48[1];
    dataNum[2] = lbl_1_rodata_48[2];
    dataNum[3] = lbl_1_rodata_48[3];
    for (i = 0; i < 4; i++) {
        player = fn_1_F110(2 * (0x54));
        if (player) {
            player = (M782_GPLAYER *)fn_1_46D8((M782_STATION *)player, dataNum[i], i);
        }
        factory->players[i] = player;
        if (i == 0) {
            fn_1_1D6B4((M782_MODEL *)&factory->players[i]->player, 0);
        }
    }
    Hu3DBGColorSet(0, 0, 0);
    pos = lbl_1_rodata_58;
    target = lbl_1_rodata_64;
    color = lbl_1_rodata_70;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(30.0f, 1000.0f, 8000.0f, 15);
    PSVECScale(&dir, &shadowPos, -2000.0f);
    PSVECAdd(&shadowPos, &target, &shadowPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&shadowPos, &up, &target, 15);
    Hu3DShadowMultiColSet(0, 0, 0x40, 15);
    Hu3DShadowMultiTPLvlSet(0.3f, 15);
    Hu3DShadowMultiSizeSet(0x80, 15);
}

/* The eight cards, dealt from a shuffled deck. */
void fn_1_1918(M782_FACTORY *factory)
{
    s32 deck[8];
    void *card;
    s32 i;

    fn_1_8F00(deck);
    for (i = 0; i < 8; i++) {
        card = fn_1_F110(2 * (0x78));
        if (card) {
            card = fn_1_7B00(card, i, deck[i]);
        }
    }
}

void fn_1_1990(M782_FACTORY *factory) { }

void fn_1_1994(M782_FACTORY *factory) { }

void fn_1_1998(M782_FACTORY *factory) { }

void fn_1_199C(M782_FACTORY *factory, M782_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_1A14(factory, msg);
            break;
        case 2:
            fn_1_1A18(factory, msg);
            break;
    }
}

void fn_1_1A14(M782_FACTORY *factory, M782_EVMSG *msg) { }

void fn_1_1A18(M782_FACTORY *factory, M782_EVMSG *msg) { }

M782_VECTOR *fn_1_1A1C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

void *fn_1_1AA0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

/* Deletes the models. */
void fn_1_1AFC(M782_VECTOR *vec)
{
    M782_MODEL **it = (M782_MODEL **)vec->data;
    M782_MODEL **end = (M782_MODEL **)vec->data + vec->size;
    M782_MODEL *model;

    while (it != end) {
        model = *it++;
        if (model) {
            if (model) {
                fn_1_1D1B4(model, -1);
            }
            fn_1_F210(model);
        }
    }
    vec->size = 0;
}

M782_GAME *fn_1_1B98(M782_GAME *game)
{
    M782_TIMER *timer;
    M782_WORLD *world;

    fn_1_1C0FC(&game->core);
    fn_1_223EC(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_C0;
    game->thread.vtbl = lbl_1_data_C0 + 6;
    game->timeUp = FALSE;
    game->won = FALSE;
    timer = fn_1_F110(sizeof(M782_TIMER));
    if (timer) {
        timer = fn_1_22A94(timer, 0);
    }
    game->timer = timer;
    world = fn_1_F110(sizeof(M782_WORLD));
    if (world) {
        fn_1_1352C(&world->events);
        fn_1_192D4(&world->man);
        fn_1_1234(&world->factory);
    }
    game->world = world;
    fn_1_20DF4(OSGetTick());
    fn_1_9F44(1, 0x30, 0x50, 1.2f);
    return game;
}

M782_GAME *fn_1_1C9C(M782_GAME *game, s16 del)
{
    M782_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_C0;
        game->thread.vtbl = lbl_1_data_C0 + 6;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_155C(&world->factory, -1);
                fn_1_193E4(&world->man, -1);
                fn_1_13600(&world->events, -1);
                fn_1_F210(world);
            }
        }
        if (&game->timer) {
            fn_1_22B2C(game->timer, 1);
        }
        fn_1_22468(&game->thread, 0);
        fn_1_1C180(&game->core, 0);
        if (del > 0) {
            fn_1_F210(game);
        }
    }
    return game;
}

void fn_1_1D80(M782_GAME *game)
{
    M782_FACTORY *factory = lbl_1_bss_8;
    void *obj;

    fn_1_16E8(factory);
    fn_1_1918(factory);
    fn_1_1990(factory);
    fn_1_1994(factory);
    fn_1_1998(factory);
    obj = fn_1_F110(2 * (0x154));
    if (obj) {
        obj = fn_1_3060(obj);
    }
    obj = fn_1_F110(2 * (0x28));
    if (obj) {
        obj = fn_1_2344(obj);
    }
    obj = fn_1_F110(2 * (0x308));
    if (obj) {
        obj = fn_1_5400(obj);
    }
}

void fn_1_1E48(M782_GAME *game)
{
    fn_1_22514(&game->thread, 0);
    fn_1_13704();
    fn_1_19898();
}

/* The script: event 0 with p1 0..4 marks each stage of the game. */
void fn_1_1E80(M782_GAME *game)
{
    s32 stream;
    s32 i;

    fn_1_1CA18();
    fn_1_14078(0, 0, 0.0f);
    for (i = 0; i < 240; i++) {
        fn_1_22598(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x35);
    fn_1_1C67C();
    fn_1_14078(0, 1, 0.0f);
    while (!fn_1_1C73C()) {
        fn_1_22598(&game->thread, 0);
    }
    fn_1_14078(0, 2, 0.0f);
    fn_1_22B80(game->timer, 1800, 0, 0);
    while (!fn_1_2070(game)) {
        fn_1_22598(&game->thread, 0);
    }
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_14078(0, 3, 0.0f);
    if (game->timeUp) {
        fn_1_22DDC(game->timer);
    }
    fn_1_1C6DC();
    for (i = 0; i < 120.0; i++) {
        fn_1_22598(&game->thread, 0);
    }
    HuAudJinglePlay(game->won ? 0x68 : 0x6A);
    fn_1_14078(0, 4, 0.0f);
    fn_1_1C7B8();
    for (i = 0; i < 240; i++) {
        fn_1_22598(&game->thread, 0);
    }
    fn_1_1CA70();
    while (TRUE) {
        fn_1_22598(&game->thread, -1);
    }
}

/* TRUE when the game is over: time up, or the stage says someone won. */
u8 fn_1_2070(M782_GAME *game)
{
    if (!lbl_1_bss_20) {
        lbl_1_bss_1C = 0.0f;
        lbl_1_bss_20 = 1;
    }
    lbl_1_bss_1C += 1.0 / 60.0;
    if (!game->timeUp && lbl_1_bss_1C >= 270.0f) {
        fn_1_22D28(game->timer, 1);
        game->timeUp = TRUE;
    }
    if (fn_1_22E74(game->timer)) {
        return TRUE;
    }
    if (fn_1_71A0(lbl_1_bss_0)) {
        game->won = TRUE;
        return TRUE;
    }
    return FALSE;
}

void fn_1_21B0(M782_GAME *game) { }

M782_WORLD **fn_1_21B4(M782_WORLD **owner, s16 del)
{
    M782_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_155C(&world->factory, -1);
            fn_1_193E4(&world->man, -1);
            fn_1_13600(&world->events, -1);
            fn_1_F210(world);
        }
        if (del > 0) {
            fn_1_F210(owner);
        }
    }
    return owner;
}

M782_TIMER **fn_1_2240(M782_TIMER **owner, s16 del)
{
    if (owner) {
        fn_1_22B2C(*owner, 1);
        if (del > 0) {
            fn_1_F210(owner);
        }
    }
    return owner;
}

void fn_1_2298(void)
{
    lbl_1_bss_10 = fn_1_232C(2);
    lbl_1_bss_14 = fn_1_2318(3.5);
    lbl_1_bss_18 = fn_1_2318(3.5);
}

void *lbl_1_data_B0[4] = { NULL, NULL, fn_1_155C, fn_1_199C };

double fn_1_2318(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_232C(s32 sec)
{
    return sec * 60;
}

#ifdef __MWERKS__
asm void fn_1_2334(M782_THREAD *thread)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_1E80
}
#else
void fn_1_2334(M782_THREAD *thread)
{
    fn_1_1E80((M782_GAME *)((u8 *)thread - offsetof(M782_GAME, thread)));
}
#endif

#ifdef __MWERKS__
asm M782_GAME *fn_1_233C(M782_THREAD *thread, s16 del)
{
    nofralloc
    subi r3, r3, 0x30
    b fn_1_1C9C
}
#else
M782_GAME *fn_1_233C(M782_THREAD *thread, s16 del)
{
    return fn_1_1C9C((M782_GAME *)((u8 *)thread - offsetof(M782_GAME, thread)), del);
}
#endif

void *lbl_1_data_C0[12] = { NULL, NULL, fn_1_1C9C, fn_1_1D80, fn_1_1E48, fn_1_21B0, NULL, NULL, fn_1_233C, fn_1_2334, fn_1_1E80, NULL };

M782_ROSTER *lbl_1_bss_24;
s32 lbl_1_bss_38;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_40;

void *lbl_1_data_F0[4] = { NULL, NULL, fn_1_263C, fn_1_29FC };

static inline void M782_VecInit(M782_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

static inline u32 *M782_VecAt(M782_VECTOR *vec, s32 i)
{
    return (u32 *)vec->data + i;
}

M782_ROSTER *fn_1_2344(M782_ROSTER *obj)
{
    u8 *base;
    fn_1_1918C(&obj->listener, 5);
    base = (u8 *)&obj->a;
    if (base) {
        base = (u8 *)obj;
    }
    lbl_1_bss_24 = (M782_ROSTER *)base;
    obj->listener.vtbl = lbl_1_data_F0;
    M782_VecInit(&obj->a);
    M782_VecInit(&obj->b);
    fn_1_274C(obj);
    fn_1_2934(obj);
    return obj;
}

M782_VECTOR *fn_1_23FC(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_2490(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_251C(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_25B0(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_ROSTER *fn_1_263C(M782_ROSTER *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_F0;
        if (&obj->b && &obj->b && &obj->b && M782_VecData(&obj->b)) {
            M782_VecFree(&obj->b);
        }
        if (&obj->a && &obj->a && &obj->a && M782_VecData(&obj->a)) {
            M782_VecFree(&obj->a);
        }
        if (&obj->a) {
            lbl_1_bss_24 = NULL;
        }
        fn_1_19268(&obj->listener, 0);
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

void fn_1_274C(M782_ROSTER *obj)
{
    M782_VECTOR found;
    void *item;
    s32 i;
    M782_VecInit(&found);
    fn_1_19DD8(3, &found);
    for (i = 0; i < 8; i++) {
        item = (void *)(size_t)*(u32 *)M782_VecAt(&found, i);
        fn_1_2B6C(&obj->a, (u32 *)M782_VecData(&obj->a) + obj->a.size, 1, (u32 *)&item);
    }
    if (found.data) {
        fn_1_F210(found.data);
    }
}

M782_VECTOR *fn_1_2814(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

M782_VECTOR *fn_1_28A8(M782_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M782_VecData(vec)) {
            M782_VecFree(vec);
        }
        if (del > 0) {
            fn_1_F210(vec);
        }
    }
    return vec;
}

void fn_1_2934(M782_ROSTER *obj)
{
    M782_VECTOR found;
    void *item;
    s32 i;
    M782_VecInit(&found);
    fn_1_19DD8(0, &found);
    for (i = 0; i < 4; i++) {
        item = (void *)(size_t)*(u32 *)M782_VecAt(&found, i);
        fn_1_2B6C(&obj->b, (u32 *)M782_VecData(&obj->b) + obj->b.size, 1, (u32 *)&item);
    }
    if (found.data) {
        fn_1_F210(found.data);
    }
}

void fn_1_29FC(M782_ROSTER *obj)
{
    fn_1_2A34(obj);
    fn_1_2AD0(obj);
}

void fn_1_2A34(M782_ROSTER *obj)
{
    M782_VECTOR found;
    void *item;
    s32 i;
    M782_VecInit(&found);
    fn_1_19DD8(3, &found);
    for (i = 0; i < 8; i++) {
        item = (void *)(size_t)*(u32 *)M782_VecAt(&found, i);
    }
    if (found.data) {
        fn_1_F210(found.data);
    }
}

void fn_1_2AD0(M782_ROSTER *obj)
{
    M782_VECTOR found;
    void *item;
    s32 i;
    M782_VecInit(&found);
    fn_1_19DD8(0, &found);
    for (i = 0; i < 4; i++) {
        item = (void *)(size_t)*(u32 *)M782_VecAt(&found, i);
    }
    if (found.data) {
        fn_1_F210(found.data);
    }
}

void fn_1_2B6C(M782_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M782_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void *fn_1_2F24(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_24 = NULL;
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

void ObjectSetup(void)
{
    M782_GAME *game = fn_1_F110(sizeof(M782_GAME));

    if (game) {
        game = fn_1_1B98(game);
    }
    fn_1_1C288(&game->core, 1, 0x2000);
}

void fn_1_2FE0(void)
{
    lbl_1_bss_38 = fn_1_232C(2);
    lbl_1_bss_3C = fn_1_2318(3.5);
    lbl_1_bss_40 = fn_1_2318(3.5);
}

/* ---- the stage (third file) ---- */

M782_STAGE *lbl_1_bss_2C;
float lbl_1_bss_48;
s8 lbl_1_bss_4C;

#define M782_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)

const u16 lbl_1_rodata_F8[4] = { 1, 2, 4, 8 };

static inline void M782_StageBind(M782_EVDISPATCH *disp, M782_PTMF *ptmf, void *obj, s32 key)
{
    M782_BOUND bound;

    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_39A8(disp, &bound, key);
}

static inline void M782_StageCamReset(M782_STAGECAM *sc, HU3D_CAMERA *cam)
{
    sc->basePos.x = cam->pos.x;
    sc->basePos.y = cam->pos.y;
    sc->basePos.z = cam->pos.z;
    sc->cam.pos = sc->basePos;
    sc->cam.up.x = cam->up.x;
    sc->cam.up.y = cam->up.y;
    sc->cam.up.z = cam->up.z;
    sc->baseTarget.x = cam->target.x;
    sc->baseTarget.y = cam->target.y;
    sc->baseTarget.z = cam->target.z;
    sc->cam.target = sc->baseTarget;
}

M782_PTMF lbl_1_data_138 = { 0, -1, fn_1_3774 };
M782_PTMF lbl_1_data_144 = { 0, -1, fn_1_3778 };
M782_PTMF lbl_1_data_150 = { 0, -1, fn_1_3474 };
M782_PTMF lbl_1_data_15C = { 0, -1, fn_1_376C };
M782_PTMF lbl_1_data_168 = { 0, -1, fn_1_3770 };
void *lbl_1_data_174[4] = { NULL, NULL, fn_1_38C4, fn_1_33E8 };
void *lbl_1_data_184[5] = { NULL, NULL, fn_1_3A58, fn_1_3AC4, NULL };

M782_STAGE *fn_1_3060(M782_STAGE *stage)
{
    M782_PTMF ptmf;
    s16 motion;
    s32 i;

    lbl_1_bss_2C = stage;
    fn_1_1918C(&stage->listener, 5);
    stage->listener.vtbl = lbl_1_data_174;
    fn_1_12DD8(&stage->dbg);
    fn_1_184BC(&stage->disp, 0);
    ptmf = lbl_1_data_138;
    M782_StageBind(&stage->disp, &ptmf, stage, 0);
    ptmf = lbl_1_data_144;
    M782_StageBind(&stage->disp, &ptmf, stage, 4);
    Hu3DCameraCreate(15);
    Hu3DCameraViewportSet(15, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(15, 0, 0, 640, 480);
    motion = Hu3DMotionCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA00010), 0x10000000, 2));
    stage->model = Hu3DModelCameraCreate(motion, 15);
    Hu3DCameraMotionStart(stage->model, 15);
    for (i = 0; i < 4; i++) {
        HU3D_CAMERA *cam = &Hu3DCamera[i];
        M782_STAGECAM *sc = &stage->cams[i];
        fn_1_FBB8(&sc->cam);
        M782_StageCamReset(sc, cam);
    }
    fn_1_D3F4(TRUE);
    fn_1_D2B8(2);
    fn_1_D588(2);
    stage->viewW = 642;
    stage->viewH = 482;
    fn_1_D630(stage->viewW, stage->viewH);
    stage->wait = 90.0f;
    fn_1_FBB8(&stage->dbg.cam);
    {
        M782_PTMF next = lbl_1_data_150;
        stage->state = next;
    }
    return stage;
}

void fn_1_33E8(M782_STAGE *stage)
{
    s32 i;

    if (fn_1_EFC8(&stage->state)) {
        M782_CALLPTMF1(stage->state, stage);
    }
    for (i = 0; i < 4; i++) {
        fn_1_FD70(&stage->cams[i].cam, lbl_1_rodata_F8[i]);
    }
}

/* Opening: shrink the views in from full screen, then hand the cameras to the players. */
void fn_1_3474(M782_STAGE *stage)
{
    s32 i;

    if (!lbl_1_bss_4C) {
        lbl_1_bss_48 = 0.0f;
        lbl_1_bss_4C = 1;
    }
    if (stage->wait > 0.0f) {
        stage->wait -= 1.0f;
    }
    else if (lbl_1_bss_48 <= 1.5f) {
        float t = lbl_1_bss_48 / 1.5f;
        s32 x = (1.0 - t) * 642.0 + t * 320.0;
        s32 y = (1.0 - t) * 482.0 + t * 240.0;
        fn_1_D630(x, y);
        lbl_1_bss_48 += 1.0 / 60.0;
    }
    if (!Hu3DMotionEndCheck(stage->model) || lbl_1_bss_48 <= 1.5f) {
        return;
    }
    for (i = 0; i < 4; i++) {
        HU3D_CAMERA *cam = &Hu3DCamera[i];
        M782_STAGECAM *sc = &stage->cams[i];
        M782_StageCamReset(sc, cam);
        fn_1_FD70(&sc->cam, 15);
    }
    Hu3DModelKill(stage->model);
    {
        M782_PTMF next = lbl_1_data_15C;
        stage->state = next;
    }
}

void fn_1_376C(M782_STAGE *stage) { }

void fn_1_3770(M782_STAGE *stage) { }

void fn_1_3774(M782_STAGE *stage, M782_EVMSG *msg) { }

void fn_1_3778(M782_STAGE *stage, M782_EVMSG *msg)
{
    {
        M782_PTMF next = lbl_1_data_168;
        stage->state = next;
    }
}

/* Moves view i's camera toward its remembered pose by t. */
void fn_1_37BC(M782_STAGE *stage, s32 i, float t)
{
    M782_STAGECAM *sc = &stage->cams[i];
    HuVecF *pos = &sc->cam.pos;
    HuVecF *target = &sc->cam.target;

    pos->x = pos->x + t * (sc->basePos.x - pos->x);
    pos->y = pos->y + t * (sc->basePos.y - pos->y);
    pos->z = pos->z + t * (sc->basePos.z - pos->z);
    target->x = target->x + t * (sc->baseTarget.x - target->x);
    target->y = target->y + t * (sc->baseTarget.y - target->y);
    target->z = target->z + t * (sc->baseTarget.z - target->z);
}

HuVecF fn_1_389C(M782_STAGE *stage, s32 i)
{
    return stage->cams[i].cam.pos;
}

M782_STAGE *fn_1_38C4(M782_STAGE *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_174;
        fn_1_18550(&stage->disp, -1);
        fn_1_19268(&stage->listener, 0);
        if (stage) {
            lbl_1_bss_2C = NULL;
        }
        if (del > 0) {
            fn_1_F210(stage);
        }
    }
    return stage;
}

void *fn_1_394C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

void fn_1_39A8(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key)
{
    M782_PTMFHANDLER *handler = fn_1_F110(sizeof(M782_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        handler->vtbl = lbl_1_data_184;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_18690(disp, (M782_EVHANDLER *)handler, key);
}

M782_PTMFHANDLER *fn_1_3A58(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_184;
        if (handler) {
            handler->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

void fn_1_3AC4(M782_PTMFHANDLER *handler, M782_EVMSG *msg)
{
    M782_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

ANIMDATA *fn_1_3B10(s32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

extern void *lbl_1_data_31C[];
extern void *lbl_1_data_32C[];
extern void *lbl_1_data_33C[];
extern void *lbl_1_data_2CC[];
extern void *lbl_1_data_2DC[];
extern void *lbl_1_data_2EC[];

static inline void M782_DoorBind(M782_EVDISPATCH *disp, M782_PTMF *ptmf, void *obj, s32 key)
{
    M782_BOUND bound;

    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_7580(disp, &bound, key);
}

const u16 lbl_1_rodata_148[4] = { 1, 2, 4, 8 };
const s32 lbl_1_rodata_150[4] = { MP7_DATANUM(0xA00004), MP7_DATANUM(0xA00005), MP7_DATANUM(0xA00006), MP7_DATANUM(0xA00007) };
const s32 lbl_1_rodata_160[8] = { MP7_DATANUM(0xA00008), MP7_DATANUM(0xA00009), MP7_DATANUM(0xA0000A), MP7_DATANUM(0xA0000B), MP7_DATANUM(0xA0000C), MP7_DATANUM(0xA0000D), MP7_DATANUM(0xA0000E), MP7_DATANUM(0xA0000F) };
const s32 lbl_1_rodata_180[7] = { 0x799, 0x79A, 0x79C, 0x79D, 0x79F, 0x79E, 0x7A0 };
const HuVecF lbl_1_rodata_19C = { 0.0f, 10.0f, 0.0f };

char lbl_1_data_198[] = "sl_dmy_a";
char lbl_1_data_1A1[] = "sl_dmy_b";
char lbl_1_data_1AA[] = "sl_dmy_c";
char lbl_1_data_1B3[] = "sl_dmy_d";
char lbl_1_data_1BC[] = "sl_dmy_e";
char *lbl_1_data_1C8[5] = { lbl_1_data_198, lbl_1_data_1A1, lbl_1_data_1AA, lbl_1_data_1B3, lbl_1_data_1BC };
M782_PTMF lbl_1_data_1DC = { 0, -1, fn_1_44AC };
M782_PTMF lbl_1_data_1E8 = { 0, -1, fn_1_452C };
M782_PTMF lbl_1_data_1F4 = { 0, -1, fn_1_4570 };
M782_PTMF lbl_1_data_200 = { 0, -1, fn_1_403C };
M782_PTMF lbl_1_data_20C = { 0, -1, fn_1_403C };
M782_PTMF lbl_1_data_218 = { 0, -1, fn_1_4040 };
M782_PTMF lbl_1_data_224 = { 0, -1, fn_1_4118 };
M782_PTMF lbl_1_data_230 = { 0, -1, fn_1_4280 };

M782_DOOR *fn_1_3B54(M782_DOOR *door, u32 dataNum, s32 kind, s32 side, HuVecF *pos)
{
    M782_PTMF ptmf;

    fn_1_1918C(&door->listener, 5);
    fn_1_1CD50(&door->model, dataNum);
    door->listener.vtbl = lbl_1_data_2EC;
    door->kind = kind;
    door->side = side;
    fn_1_184BC(&door->disp, 0);
    ptmf = lbl_1_data_1DC;
    M782_DoorBind(&door->disp, &ptmf, door, 0);
    ptmf = lbl_1_data_1E8;
    M782_DoorBind(&door->disp, &ptmf, door, 2);
    ptmf = lbl_1_data_1F4;
    M782_DoorBind(&door->disp, &ptmf, door, 3);
    door->home.x = pos->x;
    door->home.y = pos->y;
    door->home.z = pos->z;
    door->pos = door->home;
    door->dir.x = 0.0f;
    door->dir.y = 0.0f;
    door->dir.z = 0.0f;
    door->rot.x = 0.0f;
    door->rot.y = 0.0f;
    door->rot.z = 0.0f;
    door->swingSpeed = 0.2 * (door->side == 0 ? 1 : -1);
    door->swing = 0;
    fn_1_1D31C(&door->model, &door->pos);
    fn_1_1D3AC(&door->model, &door->rot);
    fn_1_1D5C8(&door->model, lbl_1_rodata_148[kind]);
    fn_1_1D590(&door->model, 2);
    {
        M782_PTMF next = lbl_1_data_200;
        door->state = next;
    }
    return door;
}

M782_MODEL *fn_1_3F00(M782_MODEL *model, s16 del)
{
    if (model) {
        if (model) {
            fn_1_1D1B4(model, -1);
        }
        if (del > 0) {
            fn_1_F210(model);
        }
    }
    return model;
}

M782_DOOR *fn_1_3F60(M782_DOOR *door, s16 del)
{
    if (door) {
        door->listener.vtbl = lbl_1_data_2EC;
        fn_1_18550(&door->disp, -1);
        if (&door->model && &door->model) {
            fn_1_1D1B4(&door->model, -1);
        }
        fn_1_19268(&door->listener, 0);
        if (del > 0) {
            fn_1_F210(door);
        }
    }
    return door;
}

void fn_1_3FF4(M782_DOOR *door)
{
    if (fn_1_EFC8(&door->state)) {
        M782_CALLPTMF1(door->state, door);
    }
}

void fn_1_403C(M782_DOOR *door) { }

/* Flying out toward the middle: stops there. */
void fn_1_4040(M782_DOOR *door)
{
    HuVecF step;
    HuVecF d;
    float dist;

    fn_1_4118(door);
    PSVECScale(&door->dir, &step, 5.0f);
    PSVECAdd(&step, &door->pos, &door->pos);
    PSVECSubtract(&lbl_1_rodata_19C, &door->pos, &d);
    dist = PSVECMag(&d);
    if (dist < 5.0f) {
        door->pos.x = lbl_1_rodata_19C.x;
        door->pos.y = lbl_1_rodata_19C.y;
        door->pos.z = lbl_1_rodata_19C.z;
    }
    fn_1_1D31C(&door->model, &door->pos);
}

static inline void M782_DoorSwing(M782_DOOR *door)
{
    switch (door->swing) {
        case 1:
            door->rot.z += door->swingSpeed;
            if (door->side == 0) {
                if (door->rot.z > 3.1f) {
                    door->rot.z = 3.1f;
                    door->swing = 2;
                }
            }
            else if (door->rot.z < -3.1f) {
                door->rot.z = -3.1f;
                door->swing = 2;
            }
            break;
        case 2:
            door->rot.z = door->rot.z - 2.0 * door->swingSpeed;
            if (door->side == 0) {
                if (door->rot.z < 0.0f) {
                    door->rot.z = 0.0f;
                    door->swing = 0;
                }
            }
            else if (door->rot.z > 0.0f) {
                door->rot.z = 0.0f;
                door->swing = 0;
            }
            break;
    }
    fn_1_1D3AC(&door->model, &door->rot);
}

void fn_1_4118(M782_DOOR *door)
{
    M782_DoorSwing(door);
}

/* Flying back home: stops there. */
void fn_1_4280(M782_DOOR *door)
{
    HuVecF step;
    HuVecF d;
    float dist;

    M782_DoorSwing(door);
    PSVECScale(&door->dir, &step, 5.0f);
    PSVECAdd(&step, &door->pos, &door->pos);
    PSVECSubtract(&door->home, &door->pos, &d);
    dist = PSVECMag(&d);
    if (dist < 5.0f) {
        door->pos.x = door->home.x;
        door->pos.y = door->home.y;
        door->pos.z = door->home.z;
        {
            M782_PTMF next = lbl_1_data_20C;
            door->state = next;
        }
    }
    fn_1_1D31C(&door->model, &door->pos);
}

void fn_1_44AC(M782_DOOR *door, M782_EVMSG *msg)
{
    HuVecF d;

    PSVECSubtract(&lbl_1_rodata_19C, &door->home, &d);
    PSVECNormalize(&d, &door->dir);
    {
        M782_PTMF next = lbl_1_data_218;
        door->state = next;
    }
}

void fn_1_452C(M782_DOOR *door, M782_EVMSG *msg)
{
    {
        M782_PTMF next = lbl_1_data_224;
        door->state = next;
    }
}

void fn_1_4570(M782_DOOR *door, M782_EVMSG *msg)
{
    HuVecF d;

    PSVECSubtract(&door->home, &lbl_1_rodata_19C, &d);
    PSVECNormalize(&d, &door->dir);
    fn_1_4634(door);
    {
        M782_PTMF next = lbl_1_data_230;
        door->state = next;
    }
}

void fn_1_45F8(M782_DOOR *door, s32 swing)
{
    door->swing = swing;
    fn_1_4634(door);
}

static inline void M782_DoorSound(M782_DOOR *door)
{
    if (door->kind == 0 || door->kind == 2) {
        if (door->side == 0) {
            HuAudFXPlay(lbl_1_rodata_180[4]);
        }
        else {
            HuAudFXPlay(lbl_1_rodata_180[5]);
        }
    }
    else if (door->side == 0) {
        HuAudFXPlay(lbl_1_rodata_180[5]);
    }
    else {
        HuAudFXPlay(lbl_1_rodata_180[6]);
    }
}

void fn_1_4634(M782_DOOR *door)
{
    M782_DoorSound(door);
}

typedef struct M782_BOXPOS_s {
    s32 v[4][2];
} M782_BOXPOS;

typedef struct M782_PICKFILES_s {
    s32 v[2][5];
} M782_PICKFILES;

static inline void M782_BoxReset(M782_SCOREBOX **slot, M782_SCOREBOX *box)
{
    if (*slot != box) {
        M782_SCOREBOX *old = *slot;
        if (old) {
            ((M782_SCOREBOX *(*)(M782_SCOREBOX *, s16))old->vtbl[2])(old, 1);
        }
        *slot = box;
    }
}

static inline void M782_StationBind(M782_EVDISPATCH *disp, M782_PTMF *ptmf, void *obj, s32 key)
{
    M782_BOUND bound;

    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_7630(disp, &bound, key);
}

M782_PTMF lbl_1_data_23C = { 0, -1, fn_1_5114 };
M782_PTMF lbl_1_data_248 = { 0, -1, fn_1_51A0 };
M782_PTMF lbl_1_data_254 = { 0, -1, fn_1_5110 };

const HuVecF lbl_1_rodata_1D8 = { 110.0f, 10.0f, -45.0f };
const s32 lbl_1_rodata_1E4[4][2] = { { 0, 221 }, { 640, 221 }, { 0, 480 }, { 640, 480 } };

M782_STATION *fn_1_46D8(M782_STATION *station, u32 dataNum, s32 playerNo)
{
    M782_PTMF ptmf;
    M782_MODEL *sub;
    M782_DOOR *door;
    HuVecF pos;
    s32 boxPos[4][2];
    M782_SCOREBOX *box;

    fn_1_1918C(&station->listener, 0);
    fn_1_1CD50(&station->model, dataNum);
    station->listener.vtbl = lbl_1_data_2DC;
    station->playerNo = playerNo;
    station->unk18 = 0;
    station->cheers = 0;
    station->score = NULL;
    fn_1_184BC(&station->disp0, 0);
    fn_1_184BC(&station->disp1, 1);
    ptmf = lbl_1_data_23C;
    M782_StationBind(&station->disp0, &ptmf, station, 2);
    ptmf = lbl_1_data_248;
    M782_StationBind(&station->disp1, &ptmf, station, 2);
    fn_1_1D590(&station->model, 2);
    fn_1_1DD7C(&station->model);
    fn_1_1D5C8(&station->model, lbl_1_rodata_148[playerNo]);
    fn_1_1D1FC(&station->model, 0x40000001);
    { /* PC: the backdrop picture only covers a 4:3 view */
        extern void mp6_widescreen_scale_backdrop(s16 modelId, const char *objName, int anchor);
        mp6_widescreen_scale_backdrop(station->model.id, "bg", 0);
    }
    sub = fn_1_F110(sizeof(M782_MODEL));
    if (sub) {
        sub = fn_1_1CD50(sub, lbl_1_rodata_150[playerNo]);
    }
    station->sub = sub;
    fn_1_1D5C8(station->sub, lbl_1_rodata_148[playerNo]);
    fn_1_1D590(station->sub, 2);
    fn_1_1D1FC(station->sub, 0x40000001);
    fn_1_1E0B0(&station->model, 0.0f);
    fn_1_1E0B0(station->sub, 0.0f);
    station->cheering = 0;
    pos = lbl_1_rodata_1D8;
    door = fn_1_F110(sizeof(M782_DOOR));
    if (door) {
        door = fn_1_3B54(door, lbl_1_rodata_160[playerNo * 2], station->playerNo, 0, &pos);
    }
    station->door0 = door;
    pos.x = -110.0f;
    pos.y = 10.0f;
    pos.z = -45.0f;
    door = fn_1_F110(sizeof(M782_DOOR));
    if (door) {
        door = fn_1_3B54(door, lbl_1_rodata_160[playerNo * 2 + 1], station->playerNo, 1, &pos);
    }
    station->door1 = door;
    *(M782_BOXPOS *)boxPos = *(M782_BOXPOS *)lbl_1_rodata_1E4;
    box = fn_1_F110(sizeof(M782_SCOREBOX));
    if (box) {
        box = fn_1_219C8(box, 96, 32);
    }
    M782_BoxReset(&station->score, box);
    fn_1_21EB4(station->score, boxPos[station->playerNo][0], boxPos[station->playerNo][1]);
    fn_1_2226C(station->score, station->playerNo);
    fn_1_222AC(station->score, 0.0f);
    {
        M782_PTMF next = lbl_1_data_254;
        station->state = next;
    }
    return station;
}

const s32 lbl_1_rodata_210[2][5] = {
    { MP7_DATANUM(0xA00014), MP7_DATANUM(0xA00015), MP7_DATANUM(0xA00016), MP7_DATANUM(0xA00017), MP7_DATANUM(0xA00018) },
    { MP7_DATANUM(0xA00019), MP7_DATANUM(0xA0001A), MP7_DATANUM(0xA0001B), MP7_DATANUM(0xA0001C), MP7_DATANUM(0xA0001D) },
};

static inline void M782_StationPicks(M782_STATION *station, s32 *picks)
{
    s32 files[2][5];
    ANIMDATA *lit[3];
    ANIMDATA *unlit[3];
    s32 i;
    s32 j;

    *(M782_PICKFILES *)files = *(M782_PICKFILES *)lbl_1_rodata_210;
    station->grp = HuSprGrpCreate(6);
    for (i = 0; i < 3; i++) {
        unlit[i] = HuSprAnimRead(HuDataSelHeapReadNum(files[0][picks[i]], 0x10000000, 2));
        lit[i] = HuSprAnimRead(HuDataSelHeapReadNum(files[1][picks[i]], 0x10000000, 2));
        HuSprGrpMemberSet(station->grp, i, HuSprCreate(unlit[i], 90, 0));
        HuSprScaleSet(station->grp, i, 0.5f, 0.5f);
        HuSprPosSet(station->grp, i, 32.0f * (0.5f + i), 0.0f);
        HuSprGrpMemberSet(station->grp, i + 3, HuSprCreate(lit[i], 91, 0));
        HuSprScaleSet(station->grp, i + 3, 0.5f, 0.5f);
        HuSprPosSet(station->grp, i + 3, 32.0f * (0.5f + i), 0.0f);
    }
    HuSprGrpPosSet(station->grp, fn_1_21D20(station->score), fn_1_21D18(station->score));
    for (j = 0; j < 6; j++) {
        HuSprAttrSet(station->grp, j, 1);
        HuSprAttrSet(station->grp, j, 4);
    }
}

/* Makes the sprites of the three picks: each pick has an unlit and a lit sprite. */
void fn_1_4BD8(M782_STATION *station, s32 *picks)
{
    M782_StationPicks(station, picks);
}

M782_STATION *fn_1_4ED0(M782_STATION *station, s16 del)
{
    if (station) {
        station->listener.vtbl = lbl_1_data_2DC;
        HuSprGrpKill(station->grp);
        fn_1_18550(&station->disp1, -1);
        fn_1_18550(&station->disp0, -1);
        if (&station->score) {
            M782_SCOREBOX *box = station->score;
            if (box) {
                ((M782_SCOREBOX *(*)(M782_SCOREBOX *, s16))box->vtbl[2])(box, 1);
            }
        }
        if (&station->model && &station->model) {
            fn_1_1D1B4(&station->model, -1);
        }
        fn_1_19268(&station->listener, 0);
        if (del > 0) {
            fn_1_F210(station);
        }
    }
    return station;
}

void fn_1_4FB4(M782_STATION *station)
{
    if (fn_1_EFC8(&station->state)) {
        M782_CALLPTMF1(station->state, station);
    }
    if (!station->cheering) {
        if (fn_1_1E1D0(&station->model) > 34.0f) {
            fn_1_1E0B0(&station->model, 0.0f);
            fn_1_1E0B0(station->sub, 0.0f);
        }
        if (fn_1_1E1D0(station->sub) > 34.0f) {
            fn_1_1E0B0(station->sub, 0.0f);
        }
    }
    else if (fn_1_1E1D0(&station->model) > 64.0f) {
        station->cheers++;
        if (station->cheers < 3) {
            fn_1_1E0B0(&station->model, 40.0f);
            fn_1_1E0B0(station->sub, 40.0f);
        }
        else {
            fn_1_1E0B0(&station->model, 0.0f);
            fn_1_1E0B0(station->sub, 0.0f);
            station->cheering = 0;
        }
    }
}

void fn_1_5110(M782_STATION *station) { }

/* Shows the score box and the three lit pick sprites. */
void fn_1_5114(M782_STATION *station, M782_EVMSG *msg)
{
    s32 i;

    fn_1_222AC(station->score, 1.0f);
    for (i = 0; i < 3; i++) {
        HuSprAttrReset(station->grp, i + 3, 1);
        HuSprAttrReset(station->grp, i + 3, 4);
    }
}

/* Starts the cheer when the message names this player. */
void fn_1_51A0(M782_STATION *station, M782_EVMSG *msg)
{
    s32 playerNo = *(s32 *)(size_t)(u32)msg->p2;

    if (playerNo == station->playerNo) {
        station->cheers = 0;
        fn_1_1E0B0(&station->model, 40.0f);
        fn_1_1E0B0(station->sub, 40.0f);
        station->cheering = 1;
    }
}

static inline void M782_DoorOpen(M782_DOOR *door)
{
    door->swing = 1;
    M782_DoorSound(door);
}

void fn_1_5228(M782_STATION *station, s32 which)
{
    if (which == 0) {
        M782_DoorOpen(station->door0);
    }
    else {
        M782_DoorOpen(station->door1);
    }
}

static inline void M782_StationFound(M782_STATION *station, s32 i)
{
    HuSprAttrReset(station->grp, i, 1);
    HuSprAttrReset(station->grp, i, 4);
    HuSprAttrSet(station->grp, i + 3, 1);
    HuSprAttrSet(station->grp, i + 3, 4);
}

/* Marks pick i as found. */
void fn_1_5384(M782_STATION *station, s32 i)
{
    M782_StationFound(station, i);
}

static inline void M782_TableBind(M782_EVDISPATCH *disp, M782_PTMF *ptmf, void *obj, s32 key)
{
    M782_BOUND bound;

    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_76E0(disp, &bound, key);
}

M782_PTMF lbl_1_data_260 = { 0, -1, fn_1_67B0 };
M782_PTMF lbl_1_data_26C = { 0, -1, fn_1_6B70 };
M782_PTMF lbl_1_data_278 = { 0, -1, fn_1_6BDC };
M782_PTMF lbl_1_data_284 = { 0, -1, fn_1_5FD4 };
M782_PTMF lbl_1_data_290 = { 0, -1, fn_1_6280 };
M782_PTMF lbl_1_data_29C = { 0, -1, fn_1_6280 };
M782_PTMF lbl_1_data_2A8 = { 0, -1, fn_1_5FD8 };
M782_PTMF lbl_1_data_2B4 = { 0, -1, fn_1_6280 };
M782_PTMF lbl_1_data_2C0 = { 0, -1, fn_1_6280 };
void *lbl_1_data_2CC[4] = { NULL, NULL, fn_1_5F04, fn_1_5F8C };
void *lbl_1_data_2DC[4] = { NULL, NULL, fn_1_4ED0, fn_1_4FB4 };
void *lbl_1_data_2EC[4] = { NULL, NULL, fn_1_3F60, fn_1_3FF4 };


static inline void M782_ModelDelete(M782_MODEL *model)
{
    if (model) {
        if (model) {
            fn_1_1D1B4(model, -1);
        }
        fn_1_F210(model);
    }
}

M782_TABLE *fn_1_5400(M782_TABLE *table)
{
    M782_PTMF ptmf;
    M782_MODEL *model;
    M782_MODEL srcA;
    M782_MODEL srcB;
    s16 idA;
    s16 idB;
    s32 i;
    s32 j;
    s32 n;
    s32 a;
    s32 b;
    s32 tmp;
    u8 dup;
    M782_CARDROW *rowA;
    M782_CARDROW *rowB;

    lbl_1_bss_0 = table;
    fn_1_1918C(&table->listener, 1);
    table->listener.vtbl = lbl_1_data_2CC;
    table->unk18 = 0;
    table->wait = 90;
    model = fn_1_F110(sizeof(M782_MODEL));
    if (model) {
        model = fn_1_1CD50(model, MP7_DATANUM(0xA00012));
    }
    table->srcA = model;
    model = fn_1_F110(sizeof(M782_MODEL));
    if (model) {
        model = fn_1_1CD50(model, MP7_DATANUM(0xA00011));
    }
    table->srcB = model;
    fn_1_184BC(&table->disp, 0);
    ptmf = lbl_1_data_260;
    M782_TableBind(&table->disp, &ptmf, table, 0);
    ptmf = lbl_1_data_26C;
    M782_TableBind(&table->disp, &ptmf, table, 2);
    ptmf = lbl_1_data_278;
    M782_TableBind(&table->disp, &ptmf, table, 3);
    srcA = *table->srcA;
    srcB = *table->srcB;
    fn_1_1D1FC(table->srcA, 1);
    fn_1_1D1FC(table->srcB, 1);
    table->animData = HuDataSelHeapReadNum(MP7_DATANUM(0xA00013), 0x10000000, 2);

    /* Shuffle the five card faces for the first row. */
    for (i = 0; i < 5; i++) {
        table->order[i] = i;
    }
    for (n = 0; n < 20; n++) {
        a = fn_1_20E24() % 5;
        b = fn_1_20E24() % 5;
        tmp = table->order[a];
        table->order[a] = table->order[b];
        table->order[b] = tmp;
    }
    /* The second row keeps the first row's first face in front and shuffles the rest. */
    table->perm[0] = table->order[0];
    for (i = 1; i < 5; i++) {
        table->perm[i] = i;
        if (table->perm[i] == table->perm[0]) {
            table->perm[i] = 0;
        }
    }
    for (n = 0; n < 20; n++) {
        a = fn_1_20E24() % 4 + 1;
        b = fn_1_20E24() % 4 + 1;
        tmp = table->perm[a];
        table->perm[a] = table->perm[b];
        table->perm[b] = tmp;
    }
    for (i = 0; i < 4; i++) {
        rowA = &table->rowA[i];
        rowB = &table->rowB[i];
        model = fn_1_F110(sizeof(M782_MODEL));
        if (model) {
            model = fn_1_1D100(model, &srcA);
        }
        rowA->model = model;
        model = fn_1_F110(sizeof(M782_MODEL));
        if (model) {
            model = fn_1_1D100(model, &srcB);
        }
        rowB->model = model;
        fn_1_5E24(table, rowA, i);
        fn_1_5E24(table, rowB, i);
        idA = rowA->model->id;
        idB = rowB->model->id;
        for (j = 0; j < 5; j++) {
            table->animA[i][j] = Hu3DAnimCreate(table->animData, idA, lbl_1_data_1C8[j]);
            table->animB[i][j] = Hu3DAnimCreate(table->animData, idB, lbl_1_data_1C8[j]);
            Hu3DAnimBankSet(table->animA[i][j], table->order[j]);
            Hu3DAnimBankSet(table->animB[i][j], table->perm[j]);
        }
        for (j = 0; j < 5; j++) {
            rowA->cards[j] = table->order[j];
            rowB->cards[j] = table->perm[j];
        }
        table->done[i] = 0;
        table->seA[i] = -1;
        table->seB[i] = -1;
    }
    /* Three different faces to find, the same for every player. */
    for (i = 0; i < 3; i++) {
        do {
            a = fn_1_20E24() % 5;
            dup = 0;
            if (i > 0) {
                for (j = 0; j < i; j++) {
                    if (table->picks[0][j] == a) {
                        dup = 1;
                    }
                }
            }
        } while (dup == 1);
        table->picks[0][i] = a;
    }
    table->found[0] = 0;
    for (i = 1; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            table->picks[i][j] = table->picks[0][j];
        }
        table->found[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            table->hands[i][j] = table->picks[i][j];
        }
    }
    for (i = 0; i < 4; i++) {
        for (n = 0; n < 20; n++) {
            a = fn_1_20E24() % 3;
            b = fn_1_20E24() % 3;
            tmp = table->hands[i][a];
            table->hands[i][a] = table->hands[i][b];
            table->hands[i][b] = tmp;
        }
    }
    M782_ModelDelete(table->srcA);
    M782_ModelDelete(table->srcB);
    {
        M782_PTMF next = lbl_1_data_284;
        table->state = next;
    }
    fn_1_1D1B4(&srcB, -1);
    fn_1_1D1B4(&srcA, -1);
    return table;
}

void fn_1_5E24(M782_TABLE *table, M782_CARDROW *row, s32 playerNo)
{
    fn_1_1D234(row->model, 1);
    fn_1_1D590(row->model, 2);
    fn_1_1D5C8(row->model, lbl_1_rodata_148[playerNo]);
    row->pos.x = 0.0f;
    row->pos.y = 0.0f;
    row->pos.z = 0.0f;
    row->rotY = 0.0f;
    fn_1_1D31C(row->model, &row->pos);
    fn_1_1D43C(row->model, row->rotY);
    row->speed = 0.0f;
    row->moving = 0;
    row->cooldown = 0;
}

M782_TABLE *fn_1_5F04(M782_TABLE *table, s16 del)
{
    if (table) {
        table->listener.vtbl = lbl_1_data_2CC;
        fn_1_18550(&table->disp, -1);
        fn_1_19268(&table->listener, 0);
        if (table) {
            lbl_1_bss_0 = NULL;
        }
        if (del > 0) {
            fn_1_F210(table);
        }
    }
    return table;
}

void fn_1_5F8C(M782_TABLE *table)
{
    if (fn_1_EFC8(&table->state)) {
        M782_CALLPTMF1(table->state, table);
    }
}

void fn_1_5FD4(M782_TABLE *table) { }

/* After the wait: every row starts moving, the doors open and the cards turn. */
void fn_1_5FD8(M782_TABLE *table)
{
    M782_ROSTER *roster;
    M782_STATION *station;
    s32 i;

    if (--table->wait > 0) {
        return;
    }
    roster = lbl_1_bss_24;
    for (i = 0; i < 4; i++) {
        M782_CARDROW *rowA = &table->rowA[i];
        M782_CARDROW *rowB = &table->rowB[i];
        rowA->speed = 3.0f;
        rowA->moving = 1;
        rowB->speed = 3.0f;
        rowB->moving = 1;
        station = (M782_STATION *)(size_t)*(u32 *)fn_1_7874(&roster->b, i);
        M782_DoorOpen(station->door0);
        M782_DoorOpen(station->door1);
        table->seA[i] = HuAudFXPlay(lbl_1_rodata_180[0]);
        table->seB[i] = HuAudFXPlay(lbl_1_rodata_180[1]);
    }
    HuAudFXPlay(lbl_1_rodata_180[4]);
    HuAudFXPlay(lbl_1_rodata_180[6]);
    for (i = 0; i < 8; i++) {
        fn_1_88CC((M782_GPLAYER *)(size_t)*(u32 *)fn_1_7874(&roster->a, i));
    }
    {
        M782_PTMF next = lbl_1_data_290;
        table->state = next;
    }
}

void fn_1_6280(M782_TABLE *table)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        M782_CARDROW *rowA = &table->rowA[i];
        M782_CARDROW *rowB = &table->rowB[i];
        fn_1_6338(table, rowA, i, 0);
        fn_1_6338(table, rowB, i, 1);
        if (rowA->moving == 0 && rowB->moving == 0) {
            fn_1_6524(table, i);
        }
    }
}

/* Turns a card row: 1 spins freely, 2 slows down to stop on its target angle. */
void fn_1_6338(M782_TABLE *table, M782_CARDROW *row, s32 playerNo, s32 which)
{
    switch (row->moving) {
        case 2:
            if (row->rotY > row->stopAt - 60.0) {
                row->speed = row->speed - 0.07583333651224772;
                if (row->speed < 0.08333333333333333) {
                    row->speed = 0.083333336f;
                }
            }
            if (row->rotY >= row->stopAt) {
                row->speed = 0.0f;
                row->rotY = fmod(row->stopAt, 360.0);
                row->moving = 0;
                row->cooldown = 30;
                if (which == 0) {
                    HuAudFXStop(table->seA[playerNo]);
                }
                else {
                    HuAudFXStop(table->seB[playerNo]);
                }
            }
            row->rotY += row->speed;
            break;
        case 1:
            row->rotY += row->speed;
            if (row->rotY >= 360.0f) {
                row->rotY -= 360.0f;
            }
            break;
    }
    if (row->cooldown > 0) {
        row->cooldown--;
    }
    if (which == 0) {
        fn_1_1D43C(row->model, row->rotY);
    }
    else {
        fn_1_1D43C(row->model, 360.0f - row->rotY);
    }
}

/* With both rows stopped: when the front faces match a pick, it counts as found. */
void fn_1_6524(M782_TABLE *table, s32 playerNo)
{
    M782_CARDROW *rowA;
    M782_CARDROW *rowB;
    M782_STATION *station;
    u8 hit;
    s32 faceA;
    s32 faceB;
    s32 i;

    if (!table->done[playerNo] || table->unk18) {
        return;
    }
    if (fn_1_EFF8(&table->state, &lbl_1_data_29C)) {
        return;
    }
    table->done[playerNo] = 0;
    rowA = &table->rowA[playerNo];
    rowB = &table->rowB[playerNo];
    hit = 0;
    faceA = rowA->rotY / 72.0f;
    faceB = fmod(360.0f - rowB->rotY, 360.0) / 72.0;
    if (rowA->cards[faceA] == rowB->cards[faceB]) {
        for (i = 0; i < 3; i++) {
            if (table->picks[playerNo][i] == rowA->cards[faceA]) {
                station = (M782_STATION *)(size_t)*(u32 *)fn_1_7874(&lbl_1_bss_24->b, playerNo);
                M782_StationFound(station, i);
                table->picks[playerNo][i] = -1;
                hit = 1;
                rowA->cooldown = 120;
                rowB->cooldown = 120;
                if (playerNo == 0 || playerNo == 2) {
                    HuAudFXPlay(lbl_1_rodata_180[2]);
                }
                else {
                    HuAudFXPlay(lbl_1_rodata_180[3]);
                }
                break;
            }
        }
    }
    if (hit == 1) {
        table->found[playerNo]++;
        fn_1_13DB4(1, 2, (s32)&playerNo, 0.0f);
    }
}

/* Gives every station the sprites of its three picks. */
void fn_1_67B0(M782_TABLE *table, M782_EVMSG *msg)
{
    M782_ROSTER *roster = lbl_1_bss_24;
    M782_STATION *station;
    s32 picks[3];
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        station = (M782_STATION *)(size_t)*(u32 *)fn_1_7874(&roster->b, i);
        for (j = 0; j < 3; j++) {
            picks[j] = table->picks[i][j];
        }
        M782_StationPicks(station, picks);
    }
    {
        M782_PTMF next = lbl_1_data_2A8;
        table->state = next;
    }
}

void fn_1_6B70(M782_TABLE *table, M782_EVMSG *msg)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        table->done[i] = 1;
    }
    {
        M782_PTMF next = lbl_1_data_2B4;
        table->state = next;
    }
}

typedef struct M782_WINNERS_s {
    s32 v[4];
} M782_WINNERS;

const s32 lbl_1_rodata_290[4] = { -1, -1, -1, -1 };

/* At the end: one of the players who found all three picks wins, and both of their characters cheer. */
void fn_1_6BDC(M782_TABLE *table, M782_EVMSG *msg)
{
    s32 winners[4];
    M782_ROSTER *roster;
    M782_GPLAYER *gp;
    s32 i;
    s32 a;
    s32 b;
    s32 tmp;

    *(M782_WINNERS *)winners = *(M782_WINNERS *)lbl_1_rodata_290;
    for (i = 0; i < 4; i++) {
        if (table->found[i] >= 3) {
            winners[i] = i;
        }
    }
    for (i = 0; i < 20; i++) {
        a = fn_1_20E24() % 4;
        b = fn_1_20E24() % 4;
        tmp = winners[a];
        winners[a] = winners[b];
        winners[b] = tmp;
    }
    for (i = 0; i < 4; i++) {
        if (winners[i] != -1) {
            roster = lbl_1_bss_24;
            gp = (M782_GPLAYER *)(size_t)*(u32 *)fn_1_7874(&roster->a, winners[i] * 2);
            gp->win = TRUE;
            gp = (M782_GPLAYER *)(size_t)*(u32 *)fn_1_7874(&roster->a, winners[i] * 2 + 1);
            gp->win = TRUE;
            break;
        }
    }
    table->unk18 = TRUE;
}

/* A press on one of a player's rows: a spinning row slows to the nearest face, a still row starts spinning. */
void fn_1_6DA0(M782_TABLE *table, s32 playerNo, s32 which)
{
    M782_CARDROW *row;
    M782_STATION *station;
    float ang;

    if (which == 0) {
        row = &table->rowA[playerNo];
    }
    else {
        row = &table->rowB[playerNo];
    }
    if (fn_1_EFF8(&table->state, &lbl_1_data_2C0)) {
        return;
    }
    if (row->cooldown > 0) {
        return;
    }
    station = (M782_STATION *)(size_t)*(u32 *)fn_1_7874(&lbl_1_bss_24->b, playerNo);
    switch (row->moving) {
        case 1:
            ang = (s32)(0.5 + row->rotY / 72.0f) * 72;
            row->stopAt = 360.0f + ang;
            row->moving = 2;
            if (which == 0) {
                M782_DoorOpen(station->door0);
            }
            else {
                M782_DoorOpen(station->door1);
            }
            break;
        case 0:
            row->speed = 3.0f;
            row->moving = 1;
            row->cooldown = 30;
            table->done[playerNo] = 1;
            if (which == 0) {
                M782_DoorOpen(station->door0);
            }
            else {
                M782_DoorOpen(station->door1);
            }
            if (which == 0) {
                table->seA[playerNo] = HuAudFXPlay(lbl_1_rodata_180[0]);
            }
            else {
                table->seB[playerNo] = HuAudFXPlay(lbl_1_rodata_180[1]);
            }
            break;
    }
}

/* TRUE once a player has found all three picks. */
u8 fn_1_71A0(M782_TABLE *table)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (table->found[i] == 3) {
            return TRUE;
        }
    }
    return FALSE;
}

static inline M782_CARDROW *M782_TableRow(M782_TABLE *table, s32 playerNo, s32 which)
{
    M782_CARDROW *row;

    if (which == 0) {
        row = &table->rowA[playerNo];
    }
    else {
        row = &table->rowB[playerNo];
    }
    return row;
}

s32 fn_1_71E8(M782_TABLE *table, s32 playerNo, s32 which)
{
    M782_CARDROW *row = M782_TableRow(table, playerNo, which);
    return row->moving;
}

void fn_1_7230(M782_TABLE *table, s32 playerNo, s32 which, s32 *cards)
{
    M782_CARDROW *row = M782_TableRow(table, playerNo, which);
    s32 i;

    for (i = 0; i < 5; i++) {
        cards[i] = row->cards[i];
    }
}

void fn_1_72A4(M782_TABLE *table, s32 playerNo, s32 *hand)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        hand[i] = table->hands[playerNo][i];
    }
}

/* The face of the row that is in front. */
s32 fn_1_72E8(M782_TABLE *table, s32 playerNo, s32 which)
{
    M782_CARDROW *row = M782_TableRow(table, playerNo, which);
    s32 face;

    if (which == 0) {
        face = 0.5 + table->rowA[playerNo].rotY / 72.0f;
    }
    else {
        face = 0.5 + (360.0f - table->rowB[playerNo].rotY) / 72.0f;
    }
    face %= 5;
    return face;
}

/* TRUE while the row will take a press. */
s32 fn_1_73DC(M782_TABLE *table, s32 playerNo, s32 which)
{
    s32 ok = TRUE;
    M782_CARDROW *row = M782_TableRow(table, playerNo, which);

    if (row->cooldown > 0) {
        ok = FALSE;
    }
    if (row->moving == 2) {
        ok = FALSE;
    }
    return ok;
}

M782_SCOREBOX **fn_1_7450(M782_SCOREBOX **slot, s16 del)
{
    if (slot) {
        M782_SCOREBOX *box = *slot;
        if (box) {
            ((M782_SCOREBOX *(*)(M782_SCOREBOX *, s16))box->vtbl[2])(box, 1);
        }
        if (del > 0) {
            fn_1_F210(slot);
        }
    }
    return slot;
}

M782_MODEL *fn_1_74CC(M782_MODEL *model, s16 del)
{
    if (model) {
        fn_1_1D1B4(model, -1);
        if (del > 0) {
            fn_1_F210(model);
        }
    }
    return model;
}

void *fn_1_7524(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_0 = NULL;
        if (del > 0) {
            fn_1_F210(obj);
        }
    }
    return obj;
}

void fn_1_7580(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key)
{
    M782_PTMFHANDLER *handler = fn_1_F110(sizeof(M782_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        handler->vtbl = lbl_1_data_33C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_18690(disp, (M782_EVHANDLER *)handler, key);
}

void fn_1_7630(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key)
{
    M782_PTMFHANDLER *handler = fn_1_F110(sizeof(M782_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        handler->vtbl = lbl_1_data_32C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_18690(disp, (M782_EVHANDLER *)handler, key);
}

void fn_1_76E0(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key)
{
    M782_PTMFHANDLER *handler = fn_1_F110(sizeof(M782_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        handler->vtbl = lbl_1_data_31C;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_18690(disp, (M782_EVHANDLER *)handler, key);
}

void fn_1_7790(M782_PTMFHANDLER *handler, M782_EVMSG *msg)
{
    M782_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void fn_1_77DC(M782_PTMFHANDLER *handler, M782_EVMSG *msg)
{
    M782_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

void fn_1_7828(M782_PTMFHANDLER *handler, M782_EVMSG *msg)
{
    M782_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

/* vector::at */
u32 *fn_1_7874(M782_VECTOR *vec, s32 i)
{
    if ((u32)i >= vec->size) {
        fprintf(M782_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (u32 *)M782_VecData(vec) + i;
}

M782_PTMFHANDLER *fn_1_78EC(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_31C;
        if (handler) {
            handler->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

M782_PTMFHANDLER *fn_1_7958(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_32C;
        if (handler) {
            handler->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

M782_PTMFHANDLER *fn_1_79C4(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_33C;
        if (handler) {
            handler->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

static inline M782_CTRL *M782_CtrlNew(M782_GPLAYER *gp, s32 no, s32 playerNo)
{
    if (GwPlayerConf[playerNo].type) {
        M782_COMCTRL *com;
        s32 side;
        gp->com = TRUE;
        side = no & 1;
        com = fn_1_F110(sizeof(M782_COMCTRL));
        if (com) {
            com = fn_1_1F4(com, gp, GwPlayerConf[playerNo].comDif, side);
        }
        return (M782_CTRL *)com;
    }
    else {
        M782_CTRL *ctrl = fn_1_F110(sizeof(M782_CTRL));
        if (ctrl) {
            ctrl = fn_1_BC(ctrl, gp);
        }
        return ctrl;
    }
}

/* A computer controller for a computer player, a pad controller otherwise. */
M782_CTRL *fn_1_7A30(M782_GPLAYER *gp, s32 no, s32 unused, s32 playerNo)
{
    return M782_CtrlNew(gp, no, playerNo);
}

static inline void M782_CtrlReset(M782_CTRL **slot, M782_CTRL *ctrl)
{
    if (*slot != ctrl) {
        M782_CTRL *old = *slot;
        if (old) {
            ((M782_CTRL *(*)(M782_CTRL *, s16))old->vtbl[2])(old, 1);
        }
        *slot = ctrl;
    }
}

static inline void M782_GpBind(M782_EVDISPATCH *disp, M782_PTMF *ptmf, void *obj, s32 key)
{
    M782_BOUND bound;

    bound.ptmf = *ptmf;
    bound.obj = obj;
    fn_1_89D0(disp, &bound, key);
}

static inline void M782_GpMotion(M782_GPLAYER *gp, u32 motId, u32 attr)
{
    if (gp->motId != motId) {
        fn_1_12124(&gp->player.chr, motId, 8.0f, 0.0f, attr);
        gp->motId = motId;
    }
}

const u16 lbl_1_rodata_2A8[4] = { 1, 2, 4, 8 };
const u32 lbl_1_rodata_2B0[6] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xAA009E), MP7_DATANUM(0xAA004C), MP7_DATANUM(0xB0001D), MP7_DATANUM(0xB0002A), MP7_DATANUM(0xAA0031) };

char lbl_1_data_2FC[] = "vector::at index out of range";
void *lbl_1_data_31C[4] = { NULL, NULL, fn_1_78EC, fn_1_7790 };
void *lbl_1_data_32C[4] = { NULL, NULL, fn_1_7958, fn_1_77DC };
void *lbl_1_data_33C[5] = { NULL, NULL, fn_1_79C4, fn_1_7828, NULL };
M782_PTMF lbl_1_data_350 = { 0, -1, fn_1_8650 };
M782_PTMF lbl_1_data_35C = { 0, -1, fn_1_8694 };
M782_PTMF lbl_1_data_368 = { 0, -1, fn_1_86D8 };
M782_PTMF lbl_1_data_374 = { 0, -1, fn_1_871C };
M782_PTMF lbl_1_data_380 = { 0, -1, fn_1_881C };
M782_PTMF lbl_1_data_38C = { 0, -1, fn_1_8364 };
M782_PTMF lbl_1_data_398 = { 0, -1, fn_1_8364 };
M782_PTMF lbl_1_data_3A4 = { 0, -1, fn_1_8364 };
M782_PTMF lbl_1_data_3B0 = { 0, -1, fn_1_8364 };
M782_PTMF lbl_1_data_3BC = { 0, -1, fn_1_8368 };
M782_PTMF lbl_1_data_3C8 = { 0, -1, fn_1_8428 };
M782_PTMF lbl_1_data_3D4 = { 0, -1, fn_1_84D8 };
void *lbl_1_data_3E0[4] = { NULL, NULL, fn_1_8114, fn_1_826C };
void *lbl_1_data_3F0[4] = { NULL, NULL, fn_1_8A80, fn_1_8AEC };

/* A character beside a card row: player no / 2's station, the second row when no is odd. */
M782_GPLAYER *fn_1_7B00(M782_GPLAYER *gp, s32 no, s32 playerNo)
{
    M782_PTMF ptmf;
    M782_CTRL *ctrl;

    fn_1_1918C(&gp->listener, 3);
    fn_1_1F8F0(&gp->player, playerNo, 2);
    gp->listener.vtbl = lbl_1_data_3E0;
    gp->playerNo = playerNo;
    gp->slot = no / 2;
    gp->no = no;
    gp->motId = -1;
    gp->win = FALSE;
    gp->com = FALSE;
    gp->ctrl = NULL;
    fn_1_184BC(&gp->disp0, 0);
    fn_1_184BC(&gp->disp1, 1);
    ptmf = lbl_1_data_350;
    M782_GpBind(&gp->disp0, &ptmf, gp, 0);
    ptmf = lbl_1_data_35C;
    M782_GpBind(&gp->disp0, &ptmf, gp, 2);
    ptmf = lbl_1_data_368;
    M782_GpBind(&gp->disp0, &ptmf, gp, 3);
    ptmf = lbl_1_data_374;
    M782_GpBind(&gp->disp0, &ptmf, gp, 4);
    ptmf = lbl_1_data_380;
    M782_GpBind(&gp->disp1, &ptmf, gp, 2);
    gp->motData = fn_1_1FA20(&gp->player);
    gp->modelId = gp->player.chr.model.id;
    fn_1_11F9C(&gp->player.chr, (u32 *)lbl_1_rodata_2B0, 6);
    CharMotionDataClose(gp->motData);
    ctrl = M782_CtrlNew(gp, no, playerNo);
    M782_CtrlReset(&gp->ctrl, ctrl);
    if ((no & 1) == 0) {
        gp->pos.x = -338.0f;
        gp->pos.y = -180.0f;
        gp->pos.z = 70.0f;
        gp->rotY = 30.0f;
    }
    else {
        gp->pos.x = 338.0f;
        gp->pos.y = -41.0f;
        gp->pos.z = 70.0f;
        gp->rotY = -30.0f;
    }
    gp->wait = 30;
    fn_1_1D31C(&gp->player.chr.model, &gp->pos);
    fn_1_1D43C(&gp->player.chr.model, gp->rotY);
    fn_1_1D5C8(&gp->player.chr.model, lbl_1_rodata_2A8[gp->slot]);
    Hu3DModelLayerSet(gp->modelId, 4);
    fn_1_81D8(gp, MP7_DATANUM(0xB00000), TRUE, 8.0f);
    {
        M782_PTMF next = lbl_1_data_38C;
        gp->state = next;
    }
    return gp;
}

M782_GPLAYER *fn_1_8114(M782_GPLAYER *gp, s16 del)
{
    if (gp) {
        gp->listener.vtbl = lbl_1_data_3E0;
        fn_1_18550(&gp->disp1, -1);
        fn_1_18550(&gp->disp0, -1);
        if (&gp->ctrl) {
            M782_CTRL *ctrl = gp->ctrl;
            if (ctrl) {
                ((M782_CTRL *(*)(M782_CTRL *, s16))ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_1F958(&gp->player, 0);
        fn_1_19268(&gp->listener, 0);
        if (del > 0) {
            fn_1_F210(gp);
        }
    }
    return gp;
}

void fn_1_81D8(M782_GPLAYER *gp, u32 motId, u8 loop, float shift)
{
    u32 attr;

    if (gp->motId != motId) {
        if (loop) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        fn_1_12124(&gp->player.chr, motId, 8.0f, 0.0f, attr);
        gp->motId = motId;
    }
}

void fn_1_826C(M782_GPLAYER *gp)
{
    if (fn_1_EFC8(&gp->state)) {
        M782_CALLPTMF1(gp->state, gp);
    }
    if (gp->motId == MP7_DATANUM(0xAA004C) || gp->motId == MP7_DATANUM(0xB0001D)) {
        if (CharMotionEndCheck(gp->motData)) {
            fn_1_1E358(&gp->player.chr.model, 1.0f, TRUE);
            M782_GpMotion(gp, MP7_DATANUM(0xAA009E), 0x40000001);
        }
    }
    fn_1_1D43C(&gp->player.chr.model, gp->rotY);
    fn_1_1D31C(&gp->player.chr.model, &gp->pos);
}

void fn_1_8364(M782_GPLAYER *gp) { }

/* After the wait: the ready pose. */
void fn_1_8368(M782_GPLAYER *gp)
{
    if (--gp->wait > 0) {
        return;
    }
    M782_GpMotion(gp, MP7_DATANUM(0xAA009E), 0x40000001);
    {
        M782_PTMF next = lbl_1_data_398;
        gp->state = next;
    }
}

/* Play: a press of this character's button turns its row. */
void fn_1_8428(M782_GPLAYER *gp)
{
    M782_CTRL *ctrl = gp->ctrl;
    M782_TABLE *table;
    s32 which;
    u8 press;

    fn_1_6C(ctrl);
    which = gp->no & 1;
    if (which == 0) {
        press = ctrl->input[0];
    }
    else {
        press = ctrl->input[1];
    }
    if (press == 1) {
        table = lbl_1_bss_0;
        if (fn_1_73DC(table, gp->slot, which)) {
            fn_1_88CC(gp);
        }
        fn_1_6DA0(table, gp->slot, which);
    }
}

/* Time up: back to the idle pose once a cheer has finished. */
void fn_1_84D8(M782_GPLAYER *gp)
{
    if (gp->motId == MP7_DATANUM(0xB0001D)) {
        if (CharMotionEndCheck(gp->motData)) {
            fn_1_1E358(&gp->player.chr.model, 1.0f, TRUE);
            M782_GpMotion(gp, MP7_DATANUM(0xB00000), 0x40000001);
            {
                M782_PTMF next = lbl_1_data_3A4;
                gp->state = next;
            }
        }
    }
    else {
        fn_1_1E358(&gp->player.chr.model, 1.0f, TRUE);
        M782_GpMotion(gp, MP7_DATANUM(0xB00000), 0x40000001);
        {
            M782_PTMF next = lbl_1_data_3B0;
            gp->state = next;
        }
    }
}

void fn_1_8650(M782_GPLAYER *gp, M782_EVMSG *msg)
{
    M782_PTMF next = lbl_1_data_3BC;
    gp->state = next;
}

void fn_1_8694(M782_GPLAYER *gp, M782_EVMSG *msg)
{
    M782_PTMF next = lbl_1_data_3C8;
    gp->state = next;
}

void fn_1_86D8(M782_GPLAYER *gp, M782_EVMSG *msg)
{
    M782_PTMF next = lbl_1_data_3D4;
    gp->state = next;
}

/* The result: the winners cheer, the rest look disappointed. */
void fn_1_871C(M782_GPLAYER *gp, M782_EVMSG *msg)
{
    if (gp->win) {
        fn_1_1E358(&gp->player.chr.model, 1.0f, TRUE);
        M782_GpMotion(gp, MP7_DATANUM(0xB0002A), 0);
        fn_1_1C594(gp->playerNo);
    }
    else {
        fn_1_1E358(&gp->player.chr.model, 1.0f, TRUE);
        M782_GpMotion(gp, MP7_DATANUM(0xAA0031), 0);
    }
}

/* A pick found by this character's station: a little cheer. */
void fn_1_881C(M782_GPLAYER *gp, M782_EVMSG *msg)
{
    s32 slot = *(s32 *)(size_t)(u32)msg->p2;

    if (slot == gp->slot) {
        fn_1_1E358(&gp->player.chr.model, 1.0f, TRUE);
        M782_GpMotion(gp, MP7_DATANUM(0xB0001D), 0);
    }
}

/* The button press motion. */
void fn_1_88CC(M782_GPLAYER *gp)
{
    fn_1_1E358(&gp->player.chr.model, 1.0f, TRUE);
    M782_GpMotion(gp, MP7_DATANUM(0xAA004C), 0);
}

M782_CTRL **fn_1_8954(M782_CTRL **slot, s16 del)
{
    if (slot) {
        M782_CTRL *ctrl = *slot;
        if (ctrl) {
            ((M782_CTRL *(*)(M782_CTRL *, s16))ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_F210(slot);
        }
    }
    return slot;
}

void fn_1_89D0(M782_EVDISPATCH *disp, M782_BOUND *bound, s32 key)
{
    M782_PTMFHANDLER *handler = fn_1_F110(sizeof(M782_PTMFHANDLER));

    if (handler) {
        handler->vtbl = lbl_1_data_A0;
        handler->vtbl = lbl_1_data_3F0;
        handler->ptmf = bound->ptmf;
        handler->obj = bound->obj;
    }
    fn_1_18690(disp, (M782_EVHANDLER *)handler, key);
}

M782_PTMFHANDLER *fn_1_8A80(M782_PTMFHANDLER *handler, s16 del)
{
    if (handler) {
        handler->vtbl = lbl_1_data_3F0;
        if (handler) {
            handler->vtbl = lbl_1_data_A0;
        }
        if (del > 0) {
            fn_1_F210(handler);
        }
    }
    return handler;
}

void fn_1_8AEC(M782_PTMFHANDLER *handler, M782_EVMSG *msg)
{
    M782_CALLPTMF2(handler->ptmf, handler->obj, msg);
}

s32 lbl_1_bss_50;
s32 lbl_1_bss_54;
s32 lbl_1_bss_58;

void fn_1_8B38(void)
{
    lbl_1_bss_50 = fn_1_232C(2);
    lbl_1_bss_54 = fn_1_2318(3.5);
    lbl_1_bss_58 = fn_1_2318(3.5);
}

/* ---- player order by group (fourth file): std::sort on s32 ---- */

s32 lbl_1_bss_60;
s8 lbl_1_bss_64;


static inline void M782_GroupOrder(s32 *order, s32 num)
{
    s32 i;

    for (i = 0; i < num; i++) {
        order[i] = i | (GwPlayerConf[i].grpNo << 16);
    }
    fn_1_8FBC(order, order + num);
    for (i = 0; i < num; i++) {
        order[i] &= 7;
    }
    for (i = 0; i < num; i++) { }
}

/* The first num player slots, ordered by their group. */
void fn_1_8BB8(s32 *order, s32 num)
{
    M782_GroupOrder(order, num);
}

void fn_1_8C6C(s32 *out)
{
    s32 order[4];
    s32 i;

    M782_GroupOrder(order, 4);
    for (i = 0; i < 2; i++) {
        out[i] = order[i];
    }
}

void fn_1_8D48(s32 *out)
{
    s32 order[4];
    s32 i;

    M782_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

void fn_1_8E24(s32 *out)
{
    s32 order[4];
    s32 i;

    M782_GroupOrder(order, 4);
    for (i = 0; i < 4; i++) {
        out[i] = order[i];
    }
}

/* All eight player slots ordered by their group: who sits beside which card row. */
void fn_1_8F00(s32 *order)
{
    M782_GroupOrder(order, 8);
}

/* Quicksort with a jittered median of three; short runs go to a selection sort. */
void fn_1_8FBC(s32 *first, s32 *last)
{
    s32 num;
    s32 *a;
    s32 *b;
    s32 *c;
    s32 *mid;
    s32 tmp;
    M782_PIVOT pred;

    for (;;) {
        num = last - first;
        if (num <= 1) {
            return;
        }
        if (num <= 20) {
            fn_1_9A24(first, last);
            return;
        }
        if (!lbl_1_bss_64) {
            lbl_1_bss_60 = -4;
            lbl_1_bss_64 = 1;
        }
        a = first + (num / 4 + lbl_1_bss_60 % 5);
        if (++lbl_1_bss_60 >= 5) {
            lbl_1_bss_60 = -4;
        }
        b = first + (num * 3 / 4 + lbl_1_bss_60 % 5);
        if (++lbl_1_bss_60 >= 5) {
            lbl_1_bss_60 = -4;
        }
        c = last - 1;
        fn_1_9220(a, b, c);
        pred.pivot = c;
        mid = fn_1_9310(first, c, &pred);
        if (mid == first) {
            tmp = *mid;
            *mid = *c;
            *c = tmp;
            mid++;
            pred.pivot = first;
            first = fn_1_963C(mid, last, &pred);
            continue;
        }
        if (mid - first < last - mid) {
            fn_1_8FBC(first, mid);
            first = mid;
        }
        else {
            fn_1_8FBC(mid, last);
            last = mid;
        }
    }
}

/* Puts the median of *a, *b and *c into *c. */
void fn_1_9220(s32 *a, s32 *b, s32 *c)
{
    u8 aLeC = *a <= *c;
    u8 cLeB = *c <= *b;
    s32 tmp;

    if (aLeC && cLeB) {
        return;
    }
    if (!aLeC && !cLeB) {
        tmp = *a;
        *a = *b;
        *b = tmp;
        return;
    }
    if (*b < *a) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
    if (aLeC) {
        tmp = *b;
        *b = *c;
        *c = tmp;
    }
    else {
        tmp = *a;
        *a = *c;
        *c = tmp;
    }
}

#define M782_LESS(x, pred) ((x) < *(pred)->pivot)
#define M782_NOTGREATER(x, pred) (!(*(pred)->pivot < (x)))

/* partition(first, last, x < pivot) */
s32 *fn_1_9310(s32 *first, s32 *last, M782_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M782_LESS(*first, pred);
    last--;
    outLast = !M782_LESS(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M782_LESS(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M782_LESS(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M782_LESS(*i, pred)) {
            i++;
        }
        while (!M782_LESS(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* partition(first, last, !(pivot < x)) */
s32 *fn_1_963C(s32 *first, s32 *last, M782_PIVOT *pred)
{
    u8 inFirst;
    u8 outLast;
    s32 *i;
    s32 *j;
    s32 tmp;

    if (first == last) {
        return first;
    }
    inFirst = M782_NOTGREATER(*first, pred);
    last--;
    outLast = !M782_NOTGREATER(*last, pred);
    if (!(inFirst && outLast)) {
        if (outLast) {
            if (first == last) {
                return first;
            }
            while (--last != first && !M782_NOTGREATER(*last, pred)) { }
            if (first == last) {
                return first;
            }
        }
        else if (inFirst) {
            last++;
            first++;
            while (first != last && M782_NOTGREATER(*first, pred)) {
                first++;
            }
            if (first == last) {
                return first;
            }
            last--;
        }
        tmp = *first;
        *first = *last;
        *last = tmp;
    }
    j = last;
    i = first + 1;
    for (;;) {
        while (M782_NOTGREATER(*i, pred)) {
            i++;
        }
        while (!M782_NOTGREATER(*--j, pred)) { }
        if (i >= j) {
            return i;
        }
        tmp = *i;
        *i = *j;
        *j = tmp;
        i++;
    }
}

/* Selection sort. */
void fn_1_9A24(s32 *first, s32 *last)
{
    s32 *end;
    s32 *it;
    s32 *min;
    s32 tmp;

    if (first == last) {
        return;
    }
    for (end = last - 1; first < end; first++) {
        min = first;
        if (first != last) {
            for (it = first + 1; it != last; it++) {
                if (*it < *min) {
                    min = it;
                }
            }
        }
        if (min != first) {
            tmp = *min;
            *min = *first;
            *first = tmp;
        }
    }
}
