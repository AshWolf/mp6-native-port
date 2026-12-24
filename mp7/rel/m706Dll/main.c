#include "REL/m706Dll.h"
void fn_1_B064(void);
void fn_1_FB6C(void);
s32 fn_1_FE2C(s32 no);
#include "REL/camlib.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/hu3d.h"
#include "game/frand.h"

typedef struct M706CamParam_s {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    float unk10;
    float unk14;
    GXColor color;
    s32 unk1C;
    s32 unk20[5];
} M706_CAMPARAM;

typedef struct M706StageParam_s {
    s16 unk0;
    s16 unk2;
    s32 unk4[5];
    float unk18[3];
    s32 unk24[9];
} M706_STAGEPARAM;

/* b.c */
void fn_1_21F4(OMOBJMAN *objman);
void fn_1_22BC(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color);
void fn_1_29A4(OMOBJMAN *objman, u32 camBit, float fov, float near, float far, float dist, CAMLIB_CAMVIEW *view);
void fn_1_36A8(CAMLIB_CAMHOOK hook);
void fn_1_4AD0(OMOBJMAN *objman, void *param);
/* c.c */
void fn_1_7F40(OMOBJMAN *objman);
void fn_1_803C(void);
s32 fn_1_AEFC(u32 no);
/* d.c */
void fn_1_AF7C(OMOBJMAN *objman);
/* e.c */
void fn_1_D6AC(OMOBJMAN *objman);
/* f.c */
void fn_1_FAE4(OMOBJMAN *objman);
void fn_1_FD14(void);
void fn_1_FDA4(void);
/* g.c */
BOOL fn_1_FE94(s32 no);
void fn_1_FEFC(s32 no);
void fn_1_FF70(OMOBJMAN *objman);

void ObjectSetup(void);
void fn_1_3D4(s16 mode, s16 frameNo);
void fn_1_410(s16 mode, s16 frameNo);
void fn_1_75C(s16 mode, s16 frameNo);
void fn_1_7BC(s16 mode, s16 frameNo);
void fn_1_844(s16 mode, s16 frameNo);
void fn_1_C44(s16 mode, s16 frameNo);
void fn_1_D6C(s16 mode, s16 frameNo);
void fn_1_1084(s16 mode, s16 frameNo);
void fn_1_115C(s16 mode, s16 frameNo);
void fn_1_1194(void);
s32 fn_1_11C0(s16 mode, s16 frameNo);
void fn_1_11C8(void);
s32 fn_1_1204(void);
void fn_1_1244(void);
s32 fn_1_1278(void);
void fn_1_12B0(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t);
void fn_1_1370(OMOBJ *obj, u32 camBit, s32 camNo);
s32 fn_1_1AF0(s32 no);
void fn_1_1B08(s32 no);
void fn_1_1B24(s32 no);
u32 fn_1_1B40(u32 no);
u32 fn_1_1B5C(u32 no);
s32 fn_1_1B78(s32 camNo, HuVecF *pos);
s32 fn_1_1C34(s32 camNo, HuVecF *pos, float sx, float sy, float sz);
u32 fn_1_1DA0(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz);
void fn_1_1FA4(s32 no, HuVecF *pos);
void fn_1_1FD0(s32 no, HuVecF *pos);
s32 fn_1_1FFC(void);
s32 fn_1_200C(s32 no);
s32 fn_1_206C(void);
s32 fn_1_2080(s32 playerNo);
s32 fn_1_2098(u32 no);
float fn_1_6374(float a, float b, float t);
u32 fn_1_35F0(void);
void fn_1_3400(u32 camBit, HuVecF *dir, HuVecF *target, float fov, float dist);
void fn_1_3744(u32 camBit, float x, float y, float w, float h);
void fn_1_3A3C(HuVecF *dir);
s32 fn_1_44A0(u32 camBit);
CAMLIB_CAM *fn_1_3618(u32 camBit);
void fn_1_6848(HuVecF *a, HuVecF *b, float t, HuVecF *out);
void fn_1_2154(u32 no, s32 a, s32 b);
void fn_1_2184(u32 no);
s32 fn_1_21A4(void);

CAMLIB_CAMVIEW lbl_1_data_0[4] = {
    { 0.0f, 1000.0f, -17000.0f, -50.0f, 0.0f, 0.0f, 2000.0f },
    { 0.0f, 1000.0f, 3400.0f, -50.0f, 0.0f, 0.0f, 2000.0f },
    { 0.0f, 1000.0f, 3200.0f, -50.0f, 0.0f, 0.0f, 1600.0f },
    { 0.0f, 250.0f, -200.0f, -15.0f, 0.0f, 0.0f, 1400.0f },
};
HuVecF lbl_1_data_70 = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_7C = { 0.0f, 0.0f, 0.0f };
M706_CAMPARAM lbl_1_data_88 = { -1, 0, 1, 0, 20.0f, 5000.0f, { 0xC0, 0xC0, 0xC0, 0x00 }, -1 };
M706_STAGEPARAM lbl_1_data_BC = { 0, -1, { 0x30, 0x50, 0x68, 0x73, 0x7F }, { 2500.0f, 1500.0f, 1200.0f } };
MGSEQ_PARAM lbl_1_data_104 = { 0, 1, fn_1_3D4, fn_1_410, fn_1_75C, fn_1_844, fn_1_C44, fn_1_D6C, fn_1_1084, fn_1_115C, (MGSEQ_FUNC)fn_1_1194 };

s32 lbl_1_bss_AB8;
OMOBJ *lbl_1_bss_AB0[2];
OMOBJMAN *lbl_1_bss_AAC;
OMOBJ *lbl_1_bss_AA8;
OMOBJ *lbl_1_bss_AA4;
OMOBJ *lbl_1_bss_8A4[128];
s32 lbl_1_bss_878[11];
M706_COLINIT lbl_1_bss_3C8[5];
OMOBJ *lbl_1_bss_3C4;
OMOBJ *lbl_1_bss_3B4[4];
M706_PLAYER *lbl_1_bss_364[20];
s32 lbl_1_bss_360;
OMOBJ *lbl_1_bss_358[2];
OMOBJ *lbl_1_bss_354;
OMOBJ *lbl_1_bss_350;
OMOBJ *lbl_1_bss_34C;
OMOBJ *lbl_1_bss_348;
s32 lbl_1_bss_208[80];
s32 lbl_1_bss_C8[80];
OMOBJMAN *lbl_1_bss_C0[2];
MGTIMER *lbl_1_bss_BC;
MGTIMER *lbl_1_bss_B8;
s32 lbl_1_bss_B4;
s32 lbl_1_bss_B0;
s32 lbl_1_bss_AC;
s32 lbl_1_bss_A8;
s32 lbl_1_bss_A4;
s32 lbl_1_bss_A0;
s32 lbl_1_bss_9C;
s32 lbl_1_bss_98;
s32 lbl_1_bss_88[4];
s32 lbl_1_bss_78[4];
s32 lbl_1_bss_68[4];
s32 lbl_1_bss_58[4];
s32 lbl_1_bss_44[5];
s32 lbl_1_bss_40;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_38;
float lbl_1_bss_34;
float lbl_1_bss_30;
HuVecF lbl_1_bss_0[4];

void ObjectSetup(void)
{
    s32 i;
    lbl_1_bss_AC = -1;
    lbl_1_bss_A8 = -1;
    lbl_1_bss_A4 = 0;
    lbl_1_bss_9C = 0;
    lbl_1_bss_98 = -1;
    lbl_1_bss_38 = 0;
    lbl_1_bss_34 = 641.0f;
    lbl_1_bss_30 = 481.0f;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_88[i] = 0;
        lbl_1_bss_78[i] = -1;
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_44[i] = 0;
    }
    lbl_1_bss_A0 = GWMgRecordGet(1);
    lbl_1_bss_C0[0] = omInitObjMan(80, 0x2000);
    omGameSysInit(lbl_1_bss_C0[0]);
    lbl_1_bss_BC = NULL;
    if (!_CheckFlag(MP7_DATANUM(0x30002))) {
        lbl_1_bss_40 = 0;
        lbl_1_bss_3C = 300;
        lbl_1_bss_B8 = MgTimerCreate(1);
    }
    else {
        lbl_1_bss_40 = 1;
        lbl_1_bss_3C = 90;
        lbl_1_bss_B8 = MgTimerCreate(2);
    }
    MgTimerParamSet(lbl_1_bss_B8, 0, lbl_1_bss_3C * 60, lbl_1_bss_A0);
    MgSeqCreate(&lbl_1_data_104);
    MgSeqModeHookAdd(4, fn_1_7BC);
    fn_1_21F4(lbl_1_bss_C0[0]);
    fn_1_22BC(lbl_1_bss_C0[0], &lbl_1_data_70, &lbl_1_data_7C, (GXColor *)&lbl_1_data_88);
    fn_1_29A4(lbl_1_bss_C0[0], 15, 45.0f, 20.0f, 6000.0f, 0.0f, lbl_1_data_0);
    fn_1_36A8((CAMLIB_CAMHOOK)fn_1_1370);
    fn_1_4AD0(lbl_1_bss_C0[0], &lbl_1_data_BC);
    fn_1_FAE4(lbl_1_bss_C0[0]);
    fn_1_FF70(lbl_1_bss_C0[0]);
    fn_1_7F40(lbl_1_bss_C0[0]);
    fn_1_AF7C(lbl_1_bss_C0[0]);
    fn_1_D6AC(lbl_1_bss_C0[0]);
}

void fn_1_3D4(s16 mode, s16 frameNo)
{
    if (fn_1_11C0(mode, frameNo) == 0) {
        MgSeqModeNext();
    }
}

void fn_1_410(s16 mode, s16 frameNo)
{
    float t;
    s32 maxTime = 60;
    if (fn_1_11C0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            lbl_1_bss_B4 = 0;
        }
        if (lbl_1_bss_A8 == -1) {
            lbl_1_bss_A8 = HuAudFXPlay(0x512);
        }
        switch (lbl_1_bss_B4) {
            case 0:
                lbl_1_bss_B4++;
                lbl_1_bss_B0 = 0;
                if (!lbl_1_bss_40) {
                    MgTimerRecordDispOn(lbl_1_bss_B8);
                }
                MgSeqModeChangeOff();
                break;
            case 1:
                lbl_1_bss_B4++;
                lbl_1_bss_B0 = 0;
                fn_1_1B08(0);
            case 2:
                if (!fn_1_1AF0(1)) {
                    break;
                }
                lbl_1_bss_B4++;
                lbl_1_bss_B0 = 0;
            case 3:
                t = (float)lbl_1_bss_B0 * (1.0 / (float)maxTime);
                t = sin(M_PI * (90.0 * t) / 180.0);
                lbl_1_bss_34 = 641.0 - 321.0 * t;
                lbl_1_bss_30 = 481.0 - 241.0 * t;
                if (++lbl_1_bss_B0 <= maxTime) {
                    break;
                }
                lbl_1_bss_B4++;
                lbl_1_bss_B0 = 0;
                lbl_1_bss_34 = 320.0f;
                lbl_1_bss_30 = 240.0f;
            case 4:
                if (++lbl_1_bss_B0 < 30) {
                    break;
                }
                MgSeqModeNext();
                break;
        }
    }
}

void fn_1_75C(s16 mode, s16 frameNo)
{
    if (fn_1_11C0(mode, frameNo) == 0) {
        if (lbl_1_bss_AC == -1) {
            lbl_1_bss_AC = HuAudBGMPlay(0x36);
        }
    }
}

void fn_1_7BC(s16 mode, s16 frameNo)
{
    if (fn_1_11C0(mode, frameNo) == 0 && frameNo == 0) {
        MgTimerModeOnSet(lbl_1_bss_B8, 0);
        fn_1_FD14();
        if (lbl_1_bss_40) {
            MgTimerRecordDispOff(lbl_1_bss_B8);
        }
    }
}

void fn_1_844(s16 mode, s16 frameNo)
{
    s32 no;
    s32 i;
    s32 done;
    s32 j;
    s32 count;
    s32 time;
    s32 k;
    s32 tmp;
    s32 order[4] = { 0, 1, 2, 3 };
    done = 0;
    count = 0;
    if (fn_1_11C0(mode, frameNo) == 0) {
        if (lbl_1_bss_40) {
            MgTimerRecordDispOff(lbl_1_bss_B8);
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 4; j++) {
                k = 4.0 * ((1.0 / 65536.0) * (float)(s32)(frand() & 0xFFFF));
                tmp = order[j];
                order[j] = order[k];
                order[k] = tmp;
            }
        }
        for (i = 0; i < 4; i++) {
            no = order[i];
            if (lbl_1_bss_78[no] >= 0) {
                count++;
            }
            else if (lbl_1_bss_0[no].z < -40000.0) {
                if (lbl_1_bss_98 < 0) {
                    lbl_1_bss_98 = no;
                }
                lbl_1_bss_78[no] = lbl_1_bss_58[no];
                time = fn_1_200C(no);
                count++;
                if (!_CheckFlag(MP7_DATANUM(0x30002))) {
                    done = 1;
                    if (fn_1_AEFC(no) && time < lbl_1_bss_A0) {
                        lbl_1_bss_A0 = time;
                        lbl_1_bss_9C = 1;
                        MgSeqRecordSet(time);
                        GWMgRecordSet(1, time);
                    }
                }
                else {
                    fn_1_FEFC(no);
                }
            }
            if (!lbl_1_bss_40) {
                if (lbl_1_bss_BC != NULL && MgTimerDoneCheck(lbl_1_bss_BC)) {
                    done = 1;
                }
            }
            else if (fn_1_FE94(no)) {
                done = 1;
            }
            if (count >= 4) {
                done = 1;
            }
            if (done) {
                break;
            }
        }
        if (done) {
            MgTimerModeOffSet(lbl_1_bss_B8);
            fn_1_FDA4();
            if (lbl_1_bss_BC != NULL) {
                MgTimerModeOffSet(lbl_1_bss_BC);
            }
            MgSeqModeNext();
        }
        else if (!_CheckFlag(MP7_DATANUM(0x30002)) && lbl_1_bss_BC == NULL && lbl_1_bss_3C * 60 - frameNo == 1800) {
            lbl_1_bss_BC = MgTimerCreate(0);
            MgTimerParamSet(lbl_1_bss_BC, 1800, 0, 0);
            MgTimerPosSet(lbl_1_bss_BC, 288.0f, 419.0f);
            MgTimerModeOnSet(lbl_1_bss_BC, 0);
        }
    }
}

void fn_1_C44(s16 mode, s16 frameNo)
{
    s32 i;
    s32 score;
    if (fn_1_11C0(mode, frameNo) == 0 && frameNo == 0) {
        MgTimerModeOffSet(lbl_1_bss_B8);
        fn_1_FDA4();
        if (lbl_1_bss_BC != NULL) {
            MgTimerModeOffSet(lbl_1_bss_BC);
            MgTimerRecordDispOff(lbl_1_bss_BC);
        }
        if (_CheckFlag(MP7_DATANUM(0x30002))) {
            for (i = 0; i < 4; i++) {
                score = fn_1_FE2C(i);
                *(s32 *)&GwPlayer[i].capsuleUseNum = score;
            }
        }
        if (lbl_1_bss_AC != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_AC, 1000);
            lbl_1_bss_AC = -1;
        }
    }
}

void fn_1_D6C(s16 mode, s16 frameNo)
{
    s32 done = 0;
    u16 winner;
    if (fn_1_11C0(mode, frameNo) == 0) {
        if (_CheckFlag(MP7_DATANUM(0x30002))) {
            MgSeqModeSet(9);
            return;
        }
        if (frameNo == 0) {
            lbl_1_bss_B4 = 0;
            winner = MgSeqWinSet(lbl_1_bss_78[0], lbl_1_bss_78[1], lbl_1_bss_78[2], lbl_1_bss_78[3]);
        }
        switch (lbl_1_bss_B4) {
            case 0:
                if (!fn_1_2098(0)) {
                    lbl_1_bss_B4 = 5;
                    lbl_1_bss_B0 = 120;
                    break;
                }
                lbl_1_bss_B4++;
                lbl_1_bss_B0 = 0;
            case 1:
                lbl_1_bss_B4++;
                fn_1_11C8();
                fn_1_1B08(2);
            case 2:
                if (fn_1_1204()) {
                    break;
                }
                lbl_1_bss_B4++;
                lbl_1_bss_B0 = 0;
                lbl_1_bss_34 = 640.0f;
                lbl_1_bss_30 = 480.0f;
                fn_1_1B08(3);
                break;
            case 3:
                fn_1_1244();
                lbl_1_bss_B4++;
            case 4:
                if (fn_1_1278()) {
                    break;
                }
                lbl_1_bss_B4++;
                if (lbl_1_bss_9C == 0) {
                    lbl_1_bss_B0 = 0;
                }
                else {
                    lbl_1_bss_B0 = 120;
                }
            case 5:
                if (--lbl_1_bss_B0 > 0) {
                    break;
                }
                lbl_1_bss_B4++;
            case 6:
                done = 1;
                break;
        }
        if (frameNo == 90 && lbl_1_bss_9C && !_CheckFlag(FLAG_MG_PRACTICE)) {
            MgTimerRecordSet(lbl_1_bss_B8, lbl_1_bss_A0);
        }
        if (done) {
            MgSeqModeNext();
        }
    }
}

float lbl_1_data_148[3] = { 0.5f, -1.0f, -0.5f };

void fn_1_1084(s16 mode, s16 frameNo)
{
    s32 i;
    s16 coin;
    s32 oldCoin;
    if (fn_1_11C0(mode, frameNo) == 0) {
        if (frameNo == 0) {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_78[i] < 0) {
                    continue;
                }
                oldCoin = GwPlayer[(i) & 3].mgCoinBonus;
                coin = oldCoin + 10;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[(i) & 3].mgCoinBonus = coin;
                }
            }
        }
    }
}

void fn_1_115C(s16 mode, s16 frameNo)
{
    if (fn_1_11C0(mode, frameNo) != 0) {
        return;
    }
}

void fn_1_1194(void)
{
    fn_1_B064();
    fn_1_803C();
    fn_1_FFF8();
    fn_1_FB6C();
}

s32 fn_1_11C0(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_11C8(void)
{
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
}

s32 fn_1_1204(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    fn_1_1B08(4);
    return 0;
}

void fn_1_1244(void)
{
    WipeCreate(WIPE_MODE_IN, 5, 60);
    fn_1_1B24(4);
}

s32 fn_1_1278(void)
{
    if (WipeCheckEnd()) {
        return 1;
    }
    return 0;
}

void fn_1_12B0(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_6848(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_6374(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_6374(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_6374(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

static inline void M706ViewLerp(CAMLIB_CAMVIEW *a, CAMLIB_CAMVIEW *b, CAMLIB_CAMVIEW *out, float t)
{
    fn_1_6848(&a->pos, &b->pos, t, &out->pos);
    out->rot.x = fn_1_6374(a->rot.x, b->rot.x, t);
    out->rot.y = fn_1_6374(a->rot.y, b->rot.y, t);
    out->rot.z = fn_1_6374(a->rot.z, b->rot.z, t);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_1370(OMOBJ *obj, u32 camBit, s32 camNo)
{
    float t;
    float x;
    float y;
    float w;
    float h;
    float ofs;
    HuVecF target;
    s32 maxTime;
    s32 moveTime;
    CAMLIB_CAMWORK *work;
    CAMLIB_CAM *cam;
    CAMLIB_CAMVIEW *view;
    CAMLIB_CAMVIEW *view2;
    maxTime = 150;
    moveTime = 60;
    ofs = -350.0f;
    work = obj->data;
    cam = &work->cam[camNo];
    view = &cam->view;
    view2 = &cam->view2;
    x = 0.0f;
    y = 0.0f;
    w = 640.0f;
    h = 480.0f;
    switch (cam->mode) {
        case 0:
            cam->mode++;
            cam->time = 0;
            cam->speed = 0.01f;
            fn_1_3A3C((HuVecF *)lbl_1_data_148);
        case 1:
            if (fn_1_44A0(camBit)) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 2:
            if (!fn_1_1AF0(0)) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 3:
            t = (float)cam->time * (1.0 / (float)maxTime);
            t = sin(M_PI * (90.0 * t) / 180.0);
            M706ViewLerp(view2, &lbl_1_data_0[1], view, t);
            if (++cam->time < maxTime) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 4:
            if (++cam->time < 18) {
                break;
            }
            cam->mode++;
            cam->time = 0;
            fn_1_1B08(1);
        case 5:
            t = (float)cam->time * (1.0 / (float)moveTime);
            target = lbl_1_bss_0[camNo];
            target.z += ofs;
            fn_1_6848(&lbl_1_data_0[1].pos, &target, t, &view->pos);
            view->zoom = lbl_1_data_0[1].zoom + t * (lbl_1_data_0[2].zoom - lbl_1_data_0[1].zoom);
            if (++cam->time < moveTime) {
                break;
            }
            cam->mode++;
            cam->time = 0;
        case 6:
            if (fn_1_1AF0(3)) {
                cam->mode++;
                cam->time = 0;
                if (camBit == 1) {
                    fn_1_3400(camBit, (HuVecF *)lbl_1_data_148, &cam->target, 20.0f, 800.0f);
                    Hu3DShadowMultiTPLvlSet(0.8f, camBit);
                    Hu3DShadowMultiColSet(70, 70, 100, camBit);
                }
            }
            else {
                target = lbl_1_bss_0[camNo];
                target.z += ofs;
                fn_1_6848(&view->pos, &target, 0.1f, &view->pos);
            }
            break;
    }
    switch (camBit) {
        case 1:
            x = 0.0f;
            y = 0.0f;
            w = lbl_1_bss_34 - 1.0;
            h = lbl_1_bss_30 - 1.0;
            break;
        case 2:
            x = (s32)(1.0 + lbl_1_bss_34);
            y = 0.0f;
            w = 640.0 - x;
            h = lbl_1_bss_30 - 1.0;
            break;
        case 4:
            x = 0.0f;
            y = (s32)(1.0 + lbl_1_bss_30);
            w = lbl_1_bss_34 - 1.0;
            h = 480.0 - y;
            break;
        case 8:
            x = (s32)(1.0 + lbl_1_bss_34);
            y = (s32)(1.0 + lbl_1_bss_30);
            w = 640.0 - x;
            h = 480.0 - y;
            break;
    }
    fn_1_3744(camBit, x, y, w, h);
}

s32 fn_1_1AF0(s32 no)
{
    return lbl_1_bss_44[no];
}

void fn_1_1B08(s32 no)
{
    lbl_1_bss_44[no] = 1;
}

void fn_1_1B24(s32 no)
{
    lbl_1_bss_44[no] = 0;
}

u32 lbl_1_data_170[4] = { 1, 2, 4, 8 };
u32 lbl_1_data_180[4] = { 1, 2, 4, 8 };

u32 fn_1_1B40(u32 no)
{
    return lbl_1_data_170[no & 3];
}

u32 fn_1_1B5C(u32 no)
{
    return lbl_1_data_180[no & 3];
}

static inline s32 M706OnScreen(s32 camNo, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, (s16)camNo, &out);
    if (out.x < 0.0) {
        return 0;
    }
    if (out.x > 576.0f) {
        return 0;
    }
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

s32 fn_1_1B78(s32 camNo, HuVecF *pos)
{
    HuVecF out;
    Hu3D3Dto2D(pos, (s16)camNo, &out);
    if (out.x < 0.0) {
        return 0;
    }
    if (out.x > 576.0f) {
        return 0;
    }
    if (out.y < 0.0) {
        return 0;
    }
    if (out.y > 480.0f) {
        return 0;
    }
    return 1;
}

static const float lbl_1_rodata_E4[13] = { -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 0.0f };

static inline s32 M706InView(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_3618(camNo);
    ofs = (const HuVecF *)lbl_1_rodata_E4;
    num = 4;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (M706OnScreen(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_1_1C34(s32 camNo, HuVecF *pos, float sx, float sy, float sz)
{
    HuVecF p;
    const HuVecF *ofs;
    s32 i;
    CAMLIB_CAM *cam;
    s32 num;
    cam = fn_1_3618(camNo);
    ofs = (const HuVecF *)lbl_1_rodata_E4;
    num = 4;
    if (cam != NULL) {
        for (i = 0; i < num; i++, ofs++) {
            p.x = pos->x + ofs->x * sx;
            p.y = pos->y + ofs->y * sy;
            p.z = pos->z + ofs->z * sz;
            if (M706OnScreen(camNo, &p)) {
                return 1;
            }
        }
    }
    return 0;
}

u32 fn_1_1DA0(u32 camBit, HuVecF *pos, HuVecF *ofs, float sx, float sy, float sz)
{
    HuVecF p;
    s32 i;
    u32 bit = 1;
    if (lbl_1_bss_44[3] == 0) {
        camBit &= fn_1_35F0();
    }
    else {
        camBit &= 1;
    }
    if (ofs == NULL) {
        p = *pos;
    }
    else {
        PSVECAdd(pos, ofs, &p);
    }
    for (i = 0; i < 16; i++, bit <<= 1) {
        if (bit & camBit) {
            if (!M706InView(bit, &p, sx, sy, sz)) {
                camBit &= ~bit;
            }
        }
    }
    return camBit;
}

void fn_1_1FA4(s32 no, HuVecF *pos)
{
    lbl_1_bss_0[no] = *pos;
}

void fn_1_1FD0(s32 no, HuVecF *pos)
{
    *pos = lbl_1_bss_0[no];
}

s32 fn_1_1FFC(void)
{
    return lbl_1_bss_40;
}

s32 fn_1_200C(s32 no)
{
    if (lbl_1_bss_40 && no >= 0) {
        return fn_1_FE2C(no);
    }
    return MgTimerValueGet(lbl_1_bss_B8);
}

s32 fn_1_206C(void)
{
    return lbl_1_bss_3C * 60;
}

s32 fn_1_2080(s32 no)
{
    return lbl_1_bss_78[no];
}

s32 fn_1_2098(u32 no)
{
    s32 i;
    s32 result;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_78[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_68[i]) {
            if (lbl_1_bss_78[i] >= 0) {
                result = 1;
            }
            else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_2154(u32 no, s32 a, s32 b)
{
    no &= 3;
    lbl_1_bss_68[no] = a;
    lbl_1_bss_58[no] = b;
}

void fn_1_2184(u32 no)
{
    no &= 3;
    lbl_1_bss_88[no] = 1;
}

s32 fn_1_21A4(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (!lbl_1_bss_88[i]) {
            return 0;
        }
    }
    return 1;
}
