// The target passes 0 to frand here, so frand is declared without a prototype in this file.
#define frand frand_prototyped
#include "REL/m791dll.h"
#include "game/audio.h"
#include "game/frand.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/wipe.h"
#undef frand

u32 frand();

#define M791_WIN_STAR(no)                    \
    {                                        \
        s32 playerNo = (no);                 \
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {          \
            GwPlayer[(playerNo) & 3].mgCoinBonus = 10;   \
        }                                    \
    }

void fn_1_7D5C(OMOBJ *obj);
void fn_1_8124(OMOBJ *obj);
void fn_1_8180(OMOBJ *obj);
s32 fn_1_8344(OMOBJ *obj);
void fn_1_872C(OMOBJ *obj);
void fn_1_8ED8(M791_GAME *game);
void fn_1_14F4(M791_PLAYER *work);
void fn_1_77E0(M791_CAMERA *work);

void fn_1_7C88(void)
{
    M791_GAME *work;
    OMOBJ *obj;

    OSReport("GAMEINIT\n");
    obj = omAddObjEx(lbl_1_bss_0, 0x100, 0, 0, 0, fn_1_7D5C);
    lbl_1_bss_70 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M791_GAME), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M791_GAME));
    work->subMode = -1;
    work->maxTime = 60.0f;
    if (_CheckFlag(0x30005)) {
        work->flags |= 2;
    }
}

void fn_1_7D5C(OMOBJ *obj)
{
    M791_PLAYER *player;
    M791_GAME *game;
    M791_BUTTON *button;
    s32 i;

    i = 0;
    game = obj->data;
    if (!WipeCheckEnd()) {
        for (i = 0; i < 8; i++) {
            player = lbl_1_bss_8[i]->data;
            button = lbl_1_bss_28[player->no]->data;
            if (player->grpNo == 0) {
                switch (player->mode) {
                    case 0:
                        if (game->time > 30.0f) {
                            button->flags |= 1;
                            HuAudFXPlay(0x7E7);
                            player->mode++;
                        }
                        break;
                    case 1:
                        if (game->time > 50.0f) {
                            player->rot.y = -90.0f;
                            CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                            Hu3DMotionShiftSpeedSet(player->mdlId, 2.0f);
                            player->func = fn_1_14F4;
                            player->subMode = 4;
                            player->mode++;
                        }
                        break;
                    case 2:
                        if (game->time > 100.0f) {
                            button->flags |= 0x40000;
                            HuAudFXPlay(0x7E7);
                            player->mode++;
                        }
                        break;
                    case 3:
                        if (game->time > 120.0f) {
                            player->rot.y = 0.0f;
                            CharMotionShiftSet(player->charNo, player->motId[3], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                            Hu3DMotionShiftSpeedSet(player->mdlId, 1.0f);
                            player->func = fn_1_14F4;
                            player->subMode = 2;
                            player->mode++;
                        }
                        break;
                    case 4:
                        if (game->time > 150.0f) {
                            button->flags |= 0x804020;
                            HuAudFXPlay(0x7E8);
                            player->mode++;
                        }
                        break;
                    case 5:
                        if (game->time > 180.0f) {
                            player->rot.y = 0.0f;
                            CharMotionShiftSet(player->charNo, player->motId[4], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                            Hu3DMotionShiftSpeedSet(player->mdlId, 2.0f);
                            player->func = fn_1_14F4;
                            player->subMode = 1;
                            player->mode++;
                        }
                        break;
                    case 6:
                        if (game->time > 300.0f) {
                            player->flags &= ~0xF;
                            player->mode = 0;
                            button->flags |= 0x2010080;
                            player->rot.y = 0.0f;
                            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                            Hu3DMotionShiftSpeedSet(player->mdlId, 1.0f);
                            obj->objFunc = fn_1_8124;
                        }
                        break;
                    case 7:
                        break;
                }
            }
        }
        game->time += 1.0f;
    }
}

void fn_1_8124(OMOBJ *obj)
{
    M791_GAME *game = obj->data;

    if (MgSeqModeGet() == 5) {
        game->time = 0.0f;
        obj->objFunc = fn_1_8180;
    }
}

void fn_1_8180(OMOBJ *obj)
{
    M791_GAME *game;
    M791_BUTTON *button;
    s32 i;
    M791_PLAYER *player;

    i = 0;
    game = obj->data;
    switch (game->mode) {
        case 0:
            if (fn_1_8344(obj)) {
                return;
            }
            for (i = 0; i < 8; i++) {
                player = lbl_1_bss_8[i]->data;
                if (!(player->flags & 0x40)) {
                    player->flags &= ~0x10;
                }
                if (player->flags & 0x8) {
                    player->flags &= ~0x8;
                }
            }
            fn_1_8ED8(game);
            game->mode++;
            break;
        case 1:
            if (game->time > game->maxTime) {
                for (i = 0; i < 8; i++) {
                    button = lbl_1_bss_28[i]->data;
                    player = lbl_1_bss_8[i]->data;
                    if (button->flags & 1) {
                        button->flags |= 4;
                    }
                    if (button->flags & 0x200) {
                        button->flags |= 0x800;
                    }
                    if (button->flags & 0x40000) {
                        button->flags |= 0x100000;
                    }
                }
                game->mode = 0;
                game->time = 0.0f;
            }
            break;
    }
    game->time += 1.0f;
}

s32 fn_1_8344(OMOBJ *obj)
{
    M791_PLAYER *player;
    M791_PLAYER *partner;
    M791_GAME *game;
    s32 i = 0;
    s32 outNum = 0;
    s32 unused = 0;
    s32 num = 0;
    s32 alive[8];

    game = obj->data;
    for (i = 0; i < 8; i++) {
        player = lbl_1_bss_8[i]->data;
        if (player->flags & 0x40) {
            outNum++;
        }
        else {
            alive[num++] = player->no;
        }
    }
    switch (outNum) {
        case 6:
            player = lbl_1_bss_8[alive[0]]->data;
            partner = lbl_1_bss_8[alive[1]]->data;
            if (!(game->flags & 2) && player->partner == partner->no) {
                player->flags |= 0x80;
                partner->flags |= 0x80;
                game->winGrp = player->grpNo + 1;
                MgSeq8PWinSet(player->charNo, partner->charNo, -1, -1, -1, -1, -1, -1);
                M791_WIN_STAR(player->no);
                M791_WIN_STAR(partner->no);
                MgSeqModeNext();
                obj->objFunc = fn_1_872C;
                return 1;
            }
            break;
        case 7:
            player = lbl_1_bss_8[alive[0]]->data;
            partner = lbl_1_bss_8[player->partner]->data;
            player->flags |= 0x80;
            partner->flags |= 0x80;
            game->winGrp = player->grpNo + 1;
            if (game->flags & 2) {
                MgSeq8PWinSet(player->charNo, -1, -1, -1, -1, -1, -1, -1);
                M791_WIN_STAR(player->no);
                MgSeqModeNext();
                obj->objFunc = fn_1_872C;
                return 1;
            }
            if (player->no > partner->no) {
                partner = lbl_1_bss_8[alive[0]]->data;
                player = lbl_1_bss_8[partner->partner]->data;
            }
            MgSeq8PWinSet(player->charNo, partner->charNo, -1, -1, -1, -1, -1, -1);
            M791_WIN_STAR(player->no);
            M791_WIN_STAR(partner->no);
            MgSeqModeNext();
            obj->objFunc = fn_1_872C;
            return 1;
        case 8:
            game->flags |= 1;
            game->winGrp = -1;
            MgSeqDrawSet();
            MgSeqModeNext();
            obj->objFunc = fn_1_872C;
            return 1;
    }
    return 0;
}

void fn_1_872C(OMOBJ *obj)
{
    M791_BUTTON *button;
    M791_PLAYER *player;
    s32 i;
    M791_PLAYER *partner;
    M791_GAME *game;
    M791_CAMERA *camera;
    s32 seNo;

    i = 0;
    game = obj->data;
    camera = lbl_1_bss_68->data;
    if (MgSeqModeGet() == 7) {
        if (game->flags & 1) {
            obj->objFunc = NULL;
            MgSeqModeNext();
        }
        else {
            switch (game->mode) {
                case 0:
                    MgSeqModeChangeOff();
                    game->mode++;
                    break;
                case 1:
                    for (i = 0; i < 8; i++) {
                        player = lbl_1_bss_8[i]->data;
                        button = lbl_1_bss_28[player->no]->data;
                        if (button->mode != 0) {
                            return;
                        }
                    }
                    camera->no = game->winGrp;
                    camera->func = fn_1_77E0;
                    game->mode++;
                    break;
                case 2:
                    for (i = 0; i < 8; i++) {
                        player = lbl_1_bss_8[i]->data;
                        if (player->flags & 0x80) {
                            break;
                        }
                    }
                    partner = lbl_1_bss_8[player->partner]->data;
                    for (i = 0; i < 2; i++) {
                        if (i == 0) {
                            button = lbl_1_bss_28[player->no]->data;
                        }
                        else {
                            button = lbl_1_bss_28[partner->no]->data;
                        }
                        if (button->motId[2][5] == Hu3DMotionIDGet(button->mdlId[2])) {
                            Hu3DMotionShiftSet(button->mdlId[2], button->motId[2][6], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
                        }
                        else {
                            Hu3DMotionShiftSet(button->mdlId[2], button->motId[2][4], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
                        }
                        if (button->motId[0][5] == Hu3DMotionIDGet(button->mdlId[0])) {
                            Hu3DMotionShiftSet(button->mdlId[0], button->motId[0][6], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
                        }
                        else {
                            Hu3DMotionShiftSet(button->mdlId[0], button->motId[0][4], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
                        }
                        if (button->motId[1][5] == Hu3DMotionIDGet(button->mdlId[1])) {
                            Hu3DMotionShiftSet(button->mdlId[1], button->motId[1][6], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
                        }
                        else {
                            Hu3DMotionShiftSet(button->mdlId[1], button->motId[1][4], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
                        }
                    }
                    if (!(game->flags & 2)) {
                        if (player->flags & 0x40) {
                            button = lbl_1_bss_28[player->no]->data;
                            Hu3DModelAttrSet(button->mdlId[4], 0x40000004);
                            Hu3DModelAttrReset(button->mdlId[4], 0x40000002);
                            Hu3DMotionSpeedSet(button->mdlId[4], 1.0f);
                            seNo = HuAudFXPlay(0x7EC);
                            fn_1_96DC(seNo, &button->pos, 1);
                        }
                        if (partner->flags & 0x40) {
                            button = lbl_1_bss_28[partner->no]->data;
                            Hu3DModelAttrSet(button->mdlId[4], 0x40000004);
                            Hu3DModelAttrReset(button->mdlId[4], 0x40000002);
                            Hu3DMotionSpeedSet(button->mdlId[4], 1.0f);
                            seNo = HuAudFXPlay(0x7EC);
                            fn_1_96DC(seNo, &button->pos, 1);
                        }
                    }
                    if (player->motId[0] != Hu3DMotionIDGet(player->mdlId)) {
                        CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                    }
                    if (partner->motId[0] != Hu3DMotionIDGet(partner->mdlId)) {
                        CharMotionShiftSet(partner->charNo, partner->motId[0], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
                    }
                    player->rot.y = 0.0f;
                    partner->rot.y = 0.0f;
                    game->mode++;
                    break;
                case 3:
                    if (game->time > 90.0f) {
                        for (i = 0; i < 8; i++) {
                            player = lbl_1_bss_8[i]->data;
                            if (player->flags & 0x80) {
                                break;
                            }
                        }
                        partner = lbl_1_bss_8[player->partner]->data;
                        if (game->flags & 2) {
                            if (!(player->flags & 0x40)) {
                                CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                            }
                            if (!(partner->flags & 0x40)) {
                                CharMotionShiftSet(partner->charNo, partner->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                            }
                        }
                        else {
                            CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                            CharMotionShiftSet(partner->charNo, partner->motId[1], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
                        }
                        game->mode++;
                    }
                    for (i = 0; i < 8; i++) {
                        player = lbl_1_bss_8[i]->data;
                        if (player->flags & 0x80) {
                            break;
                        }
                    }
                    partner = lbl_1_bss_8[player->partner]->data;
                    for (i = 0; i < 2; i++) {
                        if (i == 0) {
                            button = lbl_1_bss_28[player->no]->data;
                        }
                        else {
                            button = lbl_1_bss_28[partner->no]->data;
                        }
                        if (Hu3DMotionTimeGet(button->mdlId[2]) >= 10.0f) {
                            Hu3DModelAttrSet(button->mdlId[2], 0x40000002);
                        }
                        if (Hu3DMotionTimeGet(button->mdlId[0]) >= 10.0f) {
                            Hu3DModelAttrSet(button->mdlId[0], 0x40000002);
                        }
                        if (Hu3DMotionTimeGet(button->mdlId[1]) >= 10.0f) {
                            Hu3DModelAttrSet(button->mdlId[1], 0x40000002);
                        }
                    }
                    game->time += 1.0f;
                    break;
                case 4:
                    MgSeqModeNext();
                    obj->objFunc = NULL;
                    return;
            }
        }
    }
}

void fn_1_8ED8(M791_GAME *game)
{
    s32 i = 0;
    s32 type = 1;
    M791_BUTTON *button;
    M791_PLAYER *player;

    while (type != 0) {
        if (game->subMode == 3) {
            type = 4;
            game->subMode = type;
            type = 0;
            continue;
        }
        frand(0);
        type = frandmod(4);
        if (type == 3 && game->bonusNum == game->count / 10) {
            type = 1;
            continue;
        }
        if (type == 3 && game->subMode == 4) {
            type = 1;
            continue;
        }
        if (game->count % 10 == 9 && game->count > 10 && game->bonusNum < game->count / 10) {
            game->subMode = 3;
            type = 0;
            continue;
        }
        game->subMode = type;
        type = 0;
    }
    switch (game->subMode) {
        case 0:
            for (i = 0; i < 8; i++) {
                button = lbl_1_bss_28[i]->data;
                player = lbl_1_bss_8[button->no]->data;
                button->flags |= 1;
                button->speed = 1.0f + 0.06666667f * (game->count / 3);
                if ((player->flags & 0x40) || (button->flags & 0x100804)) {
                    button->flags &= ~1;
                }
            }
            game->maxTime = 60.0f - 2.0f * (game->count / 3);
            game->count++;
            HuAudFXPlay(0x7E7);
            break;
        case 1:
            for (i = 0; i < 8; i++) {
                button = lbl_1_bss_28[i]->data;
                player = lbl_1_bss_8[button->no]->data;
                button->flags |= 0x40000;
                button->speed = 1.0f + 0.06666667f * (game->count / 3);
                if ((player->flags & 0x40) || (button->flags & 0x100804)) {
                    button->flags &= ~0x40000;
                }
            }
            game->maxTime = 60.0f - 2.0f * (game->count / 3);
            game->count++;
            HuAudFXPlay(0x7E7);
            break;
        case 2:
            for (i = 0; i < 8; i++) {
                button = lbl_1_bss_28[i]->data;
                player = lbl_1_bss_8[button->no]->data;
                button->flags |= 0x200;
                button->speed = 1.0f + 0.06666667f * (game->count / 3);
                if ((player->flags & 0x40) || (button->flags & 0x100804)) {
                    button->flags &= ~0x200;
                }
            }
            game->maxTime = 60.0f - 2.0f * (game->count / 3);
            game->count++;
            HuAudFXPlay(0x7E7);
            break;
        case 3:
            for (i = 0; i < 8; i++) {
                button = lbl_1_bss_28[i]->data;
                player = lbl_1_bss_8[button->no]->data;
                button->flags |= 0x804020;
                button->flags |= 0x4020100;
                button->syncSpeed = 1.0f + 0.06666667f * game->level;
                if ((player->flags & 0x40) || (button->flags & 0x100804)) {
                    button->flags &= ~0x804020;
                }
            }
            game->bonusNum = game->count / 10;
            game->maxTime = 60.0f + (60.0f - 2.0f * game->level);
            game->level++;
            if (game->level > 4) {
                game->level = 4;
            }
            HuAudFXPlay(0x7E8);
            break;
        case 4:
            for (i = 0; i < 8; i++) {
                button = lbl_1_bss_28[i]->data;
                player = lbl_1_bss_8[button->no]->data;
                button->flags |= 0x2010080;
                if ((player->flags & 0x40) || (button->flags & 0x100804)) {
                    button->flags &= ~0x2010080;
                }
            }
            game->maxTime = 10.0f;
            break;
    }
    game->time = 0.0f;
}

void fn_1_96DC(s32 seNo, HuVecF *pos, s16 arg2)
{
    s32 min = 48;
    s32 max = 80;
    float scale;
    HuVecF out;
    s32 pan;

    scale = 640.0f / (max - min);
    Hu3D3Dto2D(pos, arg2, &out);
    if (!(out.x <= 0.0f && out.x >= 640.0f)) {
        return;
    }
    if (!(out.y <= 0.0f && out.y >= 480.0f)) {
        return;
    }
    pan = min + (s32)(out.x / max);
    HuAudFXPanning(seNo, pan);
}

// Unreferenced 4-byte zero object in the target .data (before the light string).
s32 lbl_1_data_334[1] = { 0 };

void fn_1_9830(s16 mdlId)
{
    HuVecF pos = { -2000.0f, 10000.0f, -400.0f };
    HuVecF dir = { -0.4f, -0.8f, -0.8f };
    GXColor color = { 0xC0, 0xC0, 0xC0, 0x00 };
    s16 lightId;

    OSReport("---------------LIGHTINIT--------------------\n");
    lightId = Hu3DLLightCreateV(mdlId, &pos, &dir, &color);
    Hu3DLLightInfinitytSet(mdlId, lightId);
    Hu3DLLightStaticSet(mdlId, lightId, TRUE);
}
