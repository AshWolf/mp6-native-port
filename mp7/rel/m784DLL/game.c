#include "REL/m784DLL.h"
#include "REL/m784DLL_vec.h"

static inline void *M784_VecData(M784_VECTOR *vec)
{
    void **p = &vec->data;
    return *p;
}

static inline void M784_VecFree(M784_VECTOR *vec)
{
    void **p = &vec->data;
    void *data = *p;
    fn_1_1139C(data);
}

#define M784_CALLPTMF1(ptmf, obj) ((void (*)(void *))(ptmf).func)(obj)
#define M784_CALLPTMF2(ptmf, obj, arg) ((void (*)(void *, void *))(ptmf).func)((obj), (arg))
#define M784_SETSTATE(obj, lbl)      \
    {                                \
        M784_PTMF next = lbl;        \
        (obj)->state = next;         \
    }

/* ---- the signs over the players (first file) ---- */

float lbl_1_bss_0;
float lbl_1_bss_4;
float lbl_1_bss_8;
float lbl_1_bss_C;
M784_WORLD *lbl_1_bss_10;

/* Functions of later files. */

extern void *lbl_1_data_30[];
extern void *lbl_1_data_68[];
M784_PTMF lbl_1_data_0 = { 0, -1, fn_1_1290 };
M784_PTMF lbl_1_data_C = { 0, -1, fn_1_4D8 };
M784_PTMF lbl_1_data_18 = { 0, -1, fn_1_580 };
M784_PTMF lbl_1_data_24 = { 0, -1, fn_1_1290 };

/* Each side's camera bit, then the sign heights. */
const u32 lbl_1_rodata_10[14] = { 1, 2, 4, 8, 0, 0, 0, 0, 0x100, 0x200, 0x400, 0x800, 0x4000, 0x2000 };
const float lbl_1_rodata_48[8] = { 80.0f, 50.0f, 30.0f, 10.0f, 20.0f, 40.0f, 70.0f, 90.0f };
const u32 lbl_1_rodata_68[8] = { MP7_DATANUM(0xA2000B), MP7_DATANUM(0xA2000C), MP7_DATANUM(0xA2000D), MP7_DATANUM(0xA2000E), MP7_DATANUM(0xA2000F), MP7_DATANUM(0xA20010), MP7_DATANUM(0xA20015), MP7_DATANUM(0xA20016) };

ANIMDATA *fn_1_0(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

M784_SIGN *fn_1_44(M784_SIGN *sign, s32 playerNo, s32 side)
{
    s32 i;
    fn_1_1AE5C(&sign->listener, 9);
    fn_1_1D3F0(&sign->hook);
    sign->listener.vtbl = lbl_1_data_68;
    sign->hook.vtbl = lbl_1_data_68 + 4;
    fn_1_165A0(&sign->recv);
    sign->listener.vtbl = lbl_1_data_30;
    sign->hook.vtbl = lbl_1_data_30 + 4;
    sign->recv.vtbl = lbl_1_data_30 + 8;
    sign->playerNo = playerNo;
    sign->side = side;
    sign->scale = 0.0f;
    sign->unk68 = 0;
    fn_1_166A8(&sign->recv, 0);
    sign->unk60 = 3;
    sign->animNo = 0;
    for (i = 0; i < 6; i++) {
        u32 dataNum = lbl_1_rodata_68[i];
        sign->anims[i] = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    }
    {
        u32 dataNum = lbl_1_rodata_68[6];
        sign->frame = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    }
    {
        u32 dataNum = lbl_1_rodata_68[7];
        sign->shadow = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    }
    sign->pos.x = 0.0f;
    sign->pos.y = 0.0f;
    sign->pos.z = 0.0f;
    fn_1_1F3A4(&sign->hook.model, lbl_1_rodata_10[sign->side]);
    fn_1_1F36C(&sign->hook.model, 6);
    M784_SETSTATE(sign, lbl_1_data_0);
    if (sign->playerNo <= 3) {
        sign->ofs.x = 50.0f;
        sign->ofs.y = 100.0f;
        sign->ofs.z = 0.0f;
    }
    else {
        sign->ofs.x = -50.0f;
        sign->ofs.y = 100.0f;
        sign->ofs.z = 0.0f;
    }
    return sign;
}

M784_SIGN *fn_1_2E8(M784_SIGN *sign, s16 del)
{
    if (sign) {
        sign->listener.vtbl = lbl_1_data_30;
        sign->hook.vtbl = lbl_1_data_30 + 4;
        sign->recv.vtbl = lbl_1_data_30 + 8;
        fn_1_165BC(&sign->recv, 0);
        if (sign) {
            sign->listener.vtbl = lbl_1_data_68;
            sign->hook.vtbl = lbl_1_data_68 + 4;
            fn_1_1D444(&sign->hook, 0);
        }
        fn_1_1AF38(&sign->listener, 0);
        if (del > 0) {
            fn_1_1139C(sign);
        }
    }
    return sign;
}

void fn_1_3A8(M784_SIGN *sign)
{
    if (fn_1_11154(&sign->state)) {
        M784_CALLPTMF1(sign->state, sign);
    }
}

void fn_1_3F0(M784_SIGN *sign, M784_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            M784_SETSTATE(sign, lbl_1_data_C);
            break;
        case 4:
            M784_SETSTATE(sign, lbl_1_data_18);
            break;
        case 6:
            M784_SETSTATE(sign, lbl_1_data_24);
            break;
    }
}

/* Follows the player and grows while they stand on a spot. */
void fn_1_4D8(M784_SIGN *sign)
{
    M784_WORLD *world = lbl_1_bss_10;
    M784_WPLAYER *wp = &world->players[sign->playerNo];
    sign->pos.x = wp->pos.x;
    sign->pos.y = wp->pos.y;
    sign->pos.z = wp->pos.z;
    PSVECAdd(&sign->pos, &sign->ofs, &sign->pos);
    if (wp->inside = fn_1_670(sign)) {
        fn_1_5A8(sign);
    }
    else {
        fn_1_60C(sign);
    }
}

void fn_1_580(M784_SIGN *sign)
{
    fn_1_60C(sign);
}

void fn_1_5A8(M784_SIGN *sign)
{
    if (sign->scale >= 0.8f) {
        sign->scale = 1.0f;
    }
    else if (sign->scale < 1.0f) {
        sign->scale += 0.1f;
    }
}

void fn_1_60C(M784_SIGN *sign)
{
    if (sign->scale <= 0.2f) {
        sign->scale = 0.0f;
    }
    else if (sign->scale > 0.0f) {
        sign->scale -= 0.2f;
    }
}

/* TRUE when the player stands within reach of an open spot on their side. */
u8 fn_1_670(M784_SIGN *sign)
{
    M784_WORLD *world = lbl_1_bss_10;
    M784_WPLAYER *wp = &world->players[sign->playerNo];
    s32 i;
    for (i = 0; i < 6; i++) {
        M784_SPOT *spot = &world->spots[sign->side][i];
        float dist = sqrtf(PSVECSquareDistance(&wp->pos, &spot->pos));
        if (lbl_1_bss_4 >= dist) {
            sign->animNo = spot->animNo;
            wp->animNo = spot->value;
            if (spot->open == 0) {
                sign->scale = 0.0f;
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

const HuVecF lbl_1_rodata_C0[4] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
const HuVecF lbl_1_rodata_F0[4] = { { 0.0f, -5.0f, 0.0f }, { 0.0f, -5.0f, 0.0f }, { 0.0f, -5.0f, 0.0f }, { 0.0f, -5.0f, 0.0f } };
const GXColor lbl_1_rodata_120 = { 0xFF, 0xFF, 0xFF, 0xFF };

/* Draws the sign: the picture and its frame, then the shadow under it. */
void fn_1_8AC(M784_SIGN *sign, Mtx *view)
{
    HuVecF pic[4];
    HuVecF shadow[4];
    Mtx trans;
    Mtx mtx;
    GXColor color;
    memcpy(pic, lbl_1_rodata_C0, sizeof(pic));
    pic[0].x = -lbl_1_bss_C * sign->scale;
    pic[0].z = lbl_1_bss_C * sign->scale;
    pic[1].x = lbl_1_bss_C * sign->scale;
    pic[1].z = lbl_1_bss_C * sign->scale;
    pic[2].x = lbl_1_bss_C * sign->scale;
    pic[2].z = -lbl_1_bss_C * sign->scale;
    pic[3].x = -lbl_1_bss_C * sign->scale;
    pic[3].z = -lbl_1_bss_C * sign->scale;
    memcpy(shadow, lbl_1_rodata_F0, sizeof(shadow));
    shadow[0].x = -lbl_1_bss_8 * sign->scale;
    shadow[0].z = lbl_1_bss_8 * sign->scale + 15.000001f;
    shadow[1].x = lbl_1_bss_8 * sign->scale;
    shadow[1].z = lbl_1_bss_8 * sign->scale + 15.000001f;
    shadow[2].x = lbl_1_bss_8 * sign->scale;
    shadow[2].z = -lbl_1_bss_8 * sign->scale + 15.000001f;
    shadow[3].x = -lbl_1_bss_8 * sign->scale;
    shadow[3].z = -lbl_1_bss_8 * sign->scale + 15.000001f;
    PSMTXTrans(trans, sign->pos.x, sign->pos.y + 200.0f, sign->pos.z);
    PSMTXRotRad(mtx, 'x', 3.6651914f);
    PSMTXConcat(trans, mtx, mtx);
    PSMTXConcat(*view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    HuSprTexLoad(sign->anims[sign->animNo], 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(sign->frame, 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(sign->shadow, 0, GX_TEXMAP2, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    {
        GXColor c = lbl_1_rodata_120;
        color = c;
    }
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    if (sign->playerNo <= 3) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0A0);
    }
    else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP2, GX_COLOR0A0);
    }
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(pic[0].x, pic[0].y, pic[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(pic[1].x, pic[1].y, pic[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(pic[2].x, pic[2].y, pic[2].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(pic[3].x, pic[3].y, pic[3].z);
    GXTexCoord2f32(0.0f, 1.0f);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(shadow[0].x, shadow[0].y, shadow[0].z);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(shadow[1].x, shadow[1].y, shadow[1].z);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(shadow[2].x, shadow[2].y, shadow[2].z);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(shadow[3].x, shadow[3].y, shadow[3].z);
    GXTexCoord2f32(0.0f, 1.0f);
}

M784_SIGN *fn_1_1210(M784_SIGN *sign, s16 del)
{
    if (sign) {
        sign->listener.vtbl = lbl_1_data_68;
        sign->hook.vtbl = lbl_1_data_68 + 4;
        fn_1_1D444(&sign->hook, 0);
        fn_1_1AF38(&sign->listener, 0);
        if (del > 0) {
            fn_1_1139C(sign);
        }
    }
    return sign;
}

void fn_1_1290(M784_SIGN *sign) { }

void fn_1_1294(void)
{
    lbl_1_bss_0 = 0.27240694f;
    lbl_1_bss_4 = 100.0f;
    lbl_1_bss_8 = 48.0f;
    lbl_1_bss_C = 80.0f;
}



void *lbl_1_data_30[14] = { NULL, NULL, fn_1_2E8, fn_1_3A8, NULL, NULL, fn_1_1308, fn_1_1300, NULL, NULL, fn_1_1318, fn_1_1310,
    fn_1_8AC, fn_1_3F0 };
void *lbl_1_data_68[8] = { NULL, NULL, fn_1_1210, NULL, NULL, NULL, fn_1_12F8, NULL };

/* ---- the camera director (second file) ---- */

float lbl_1_bss_20;
float lbl_1_bss_24;
M784_STAGEW *lbl_1_bss_28;
M784_CAMDIR *lbl_1_bss_2C;

extern void *lbl_1_data_EC[];
M784_PTMF lbl_1_data_88 = { 0, -1, fn_1_1820 };
M784_PTMF lbl_1_data_94 = { 0, -1, fn_1_1820 };
M784_PTMF lbl_1_data_A0 = { 0, -1, fn_1_1970 };
M784_PTMF lbl_1_data_AC = { 0, -1, fn_1_1820 };
M784_PTMF lbl_1_data_B8 = { 0, -1, fn_1_1868 };
M784_PTMF lbl_1_data_C4 = { 0, -1, fn_1_1824 };
/* A debug line, in Shift JIS: the motion has finished. */
char lbl_1_data_D0[] = "\x83\x82\x81\x5B\x83\x56\x83\x87\x83\x93\x82\xAA\x8F\x49\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD\n";

const u32 lbl_1_rodata_140[4] = { 1, 2, 4, 8 };
const M784_CAMQUAT lbl_1_rodata_1C8[6] = {
    { { 18.4034729f, 584.553589f, 1205.9762f }, { -0.432801306f, 0.00102969189f, 0.000494351261f, 0.901488721f } },
    { { -3.95633101f, 1772.7356f, 1566.03015f }, { -0.440014094f, 0.00102525391f, 0.000502373266f, 0.897990167f } },
    { { -3.95633101f, 1772.7356f, 1566.03015f }, { -0.440014094f, 0.00102525391f, 0.000502373266f, 0.897990167f } },
    { { 140.666687f, 178.638718f, 2362.07471f }, { -0.10987585f, -0.0554940365f, -0.00614429824f, 0.99237597f } },
    { { 140.666687f, 178.638718f, 2362.07471f }, { -0.10987585f, -0.0554940365f, -0.00614429824f, 0.99237597f } },
    { { 13.27001f, 793.181885f, 736.445129f }, { -0.228643253f, 0.00939308293f, 0.00220621214f, 0.973462522f } },
};
const s32 lbl_1_rodata_270[16] = { 0, 0, 640, 640, -80, 640, 640, 0, 80, 640, 640, 0, 240, 640, 640, 0 };
const s32 lbl_1_rodata_2B0[16] = { -240, 1, 640, 158, -80, 161, 640, 158, 80, 321, 640, 158, 240, 481, 640, 158 };
const s32 lbl_1_rodata_2F0[8] = { 0, 168, 320, 472, 0, 0, 0, 0 };
const s32 lbl_1_rodata_310[8] = { 168, 152, 152, 168, 0, 0, 0, 0 };

ANIMDATA *fn_1_1320(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

M784_CAMDIR *fn_1_136C(M784_CAMDIR *dir)
{
    M784_STAGEW *stage;
    s32 views[16];
    s32 views2[16];
    s32 xs[8];
    s32 ws[8];
    s32 i;
    u8 *base;

    fn_1_1AE5C(&dir->listener, 7);
    fn_1_165A0(&dir->recv);
    base = (u8 *)&dir->recv + 4;
    if (base) {
        base = (u8 *)dir;
    }
    lbl_1_bss_2C = (M784_CAMDIR *)base;
    dir->listener.vtbl = lbl_1_data_EC;
    dir->recv.vtbl = lbl_1_data_EC + 4;
    fn_1_15720(&dir->dbg);
    dir->timer = 0;
    dir->sliding = 0;
    fn_1_166A8(&dir->recv, 0);
    stage = lbl_1_bss_28;
    fn_1_166A8(&dir->recv, 0);
    Hu3DCameraCreate(15);
    Hu3DBGColorSet(0, 0, 0);
    memcpy(views, lbl_1_rodata_270, sizeof(views));
    memcpy(views2, lbl_1_rodata_2B0, sizeof(views2));
    memcpy(xs, lbl_1_rodata_2F0, sizeof(xs));
    memcpy(ws, lbl_1_rodata_310, sizeof(ws));
    dir->split[0] = 640;
    dir->split[1] = 640;
    dir->split[2] = 640;
    fn_1_F580(TRUE);
    fn_1_F714(2);
    fn_1_F7F4(dir->split, 3);
    fn_1_F600(0.8333333f);
    for (i = 0; i < 4; i++) {
        M784_MODEL *model;
        fn_1_F5BC(lbl_1_rodata_140[i]);
        model = stage->models[i];
        Hu3DCameraMotionOn(model->id, lbl_1_rodata_140[i]);
        Hu3DModelAttrSet(model->id, 0x40000002);
        Hu3DCameraPerspectiveSet(lbl_1_rodata_140[i], 45.0f, 1.0f, 6000.0f, 1.2f);
    }
    M784_SETSTATE(dir, lbl_1_data_88);
    fn_1_13DA4((M784_CAMERA *)&dir->dbg, (M784_CAMQUAT *)lbl_1_rodata_1C8);
    return dir;
}

M784_CAMDIR *fn_1_173C(M784_CAMDIR *dir, s16 del)
{
    if (dir) {
        dir->listener.vtbl = lbl_1_data_EC;
        dir->recv.vtbl = lbl_1_data_EC + 4;
        if ((u8 *)&dir->recv + 4) {
            lbl_1_bss_2C = NULL;
        }
        fn_1_165BC(&dir->recv, 0);
        fn_1_1AF38(&dir->listener, 0);
        if (del > 0) {
            fn_1_1139C(dir);
        }
    }
    return dir;
}

void fn_1_17D8(M784_CAMDIR *dir)
{
    if (fn_1_11154(&dir->state)) {
        M784_CALLPTMF1(dir->state, dir);
    }
}

void fn_1_1820(M784_CAMDIR *dir) { }

void fn_1_1824(M784_CAMDIR *dir)
{
    M784_SETSTATE(dir, lbl_1_data_94);
}

/* After the wait, plays the four stage camera motions at double speed. */
void fn_1_1868(M784_CAMDIR *dir)
{
    M784_STAGEW *stage = lbl_1_bss_28;
    u8 done = 0;
    s32 i;
    if (dir->timer > 0 && --dir->timer == 0) {
        done = 1;
    }
    if (done) {
        for (i = 0; i < 4; i++) {
            M784_MODEL *model = stage->models[i];
            Hu3DMotionSpeedSet(model->id, 2.0f);
            Hu3DModelAttrReset(model->id, 0x40000002);
        }
        M784_SETSTATE(dir, lbl_1_data_A0);
    }
}

void fn_1_1970(M784_CAMDIR *dir)
{
    if (dir->sliding) {
        fn_1_1AF8(dir);
    }
    if (fn_1_1B70(dir)) {
        M784_SETSTATE(dir, lbl_1_data_AC);
    }
}

void fn_1_19F8(M784_CAMDIR *dir) { }

void fn_1_19FC(M784_CAMDIR *dir, M784_EVMSG *msg)
{
    switch (msg->p1) {
        case 0:
            dir->timer = fn_1_1F40(2.0f);
            dir->sliding = 1;
            M784_SETSTATE(dir, lbl_1_data_B8);
            break;
        case 3:
            M784_SETSTATE(dir, lbl_1_data_C4);
            break;
        case 5:
            break;
    }
}

/* Stops sliding once the first stage camera motion has ended. */
void fn_1_1AF8(M784_CAMDIR *dir)
{
    M784_STAGEW *stage = lbl_1_bss_28;
    M784_MODEL *model = stage->models[0];
    if (fn_1_202DC(model)) {
        printf(lbl_1_data_D0);
        dir->sliding = 0;
    }
}

const s32 lbl_1_rodata_348[3] = { 167, 319, 472 };
const float lbl_1_rodata_354[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 640.0f };
const float lbl_1_rodata_368[4] = { 16.0f, 0.0f, 0.0f, 16.0f };

/* Slides the view borders toward their final places and fixes each view's aspect. TRUE when all
 * have arrived. */
u8 fn_1_1B70(M784_CAMDIR *dir)
{
    s32 goal[3];
    float edge[5];
    float pad[4];
    s32 arrived;
    s32 i;
    s32 j;
    memcpy(goal, lbl_1_rodata_348, sizeof(goal));
    memcpy(edge, lbl_1_rodata_354, sizeof(edge));
    edge[1] = dir->split[0];
    edge[2] = dir->split[1];
    edge[3] = dir->split[2];
    memcpy(pad, lbl_1_rodata_368, sizeof(pad));
    arrived = 0;
    for (i = 0; i < 3; i++) {
        if (dir->split[i] >= goal[i] + (3 - i) * 3) {
            dir->split[i] -= (3 - i) * 3;
        }
        else {
            dir->split[i] = goal[i];
            arrived++;
        }
    }
    fn_1_F7F4(dir->split, 3);
    for (j = 0; j < 4; j++) {
        float w = 640.0f * ((edge[j + 1] - edge[j]) / 152.0f);
        float h = 4.0f * (480.0f * ((edge[j + 1] - edge[j]) / 152.0f));
        switch (j) {
            case 1:
            case 2:
                Hu3DCamera[j].aspect = w / h / 1.2f;
                break;
            case 3:
                Hu3DCamera[j].aspect = w / h;
                break;
        }
    }
    if (arrived < 7) {
        return 0;
    }
    Hu3DCamera[0].aspect = (640.0f * ((edge[1] - edge[0]) / 152.0f)) / (4.0f * (480.0f * ((edge[1] - edge[0]) / 152.0f)));
    return 1;
}

void *fn_1_1EE4(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_2C = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

float fn_1_1F40(float sec)
{
    return 60.0f * sec;
}

void fn_1_1F54(void)
{
    lbl_1_bss_20 = 0.27240694f;
    lbl_1_bss_24 = 100.0f;
}



void *lbl_1_data_EC[9] = { NULL, NULL, fn_1_173C, fn_1_17D8, NULL, NULL, fn_1_1F90, fn_1_1F88, fn_1_19FC };

/* ---- debug outlines over the spots (third file) ---- */

float lbl_1_bss_30;
float lbl_1_bss_34;

extern void *lbl_1_data_110[];
const GXColor lbl_1_rodata_3FC = { 0x00, 0xFF, 0x00, 0xFF };

M784_SPOTDBG *fn_1_1F98(M784_SPOTDBG *dbg)
{
    M784_WORLD *world;
    s32 i;
    s32 j;
    fn_1_1AE5C(&dbg->listener, 9);
    fn_1_1D3F0(&dbg->hook);
    dbg->listener.vtbl = lbl_1_data_68;
    dbg->hook.vtbl = lbl_1_data_68 + 4;
    dbg->listener.vtbl = lbl_1_data_110;
    dbg->hook.vtbl = lbl_1_data_110 + 4;
    dbg->size = 16.0f;
    fn_1_1F36C(&dbg->hook.model, 4);
    world = lbl_1_bss_10;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            M784_SPOT *spot = &world->spots[i][j];
            dbg->pos[i][j].x = spot->pos.x;
            dbg->pos[i][j].y = spot->pos.y;
            dbg->pos[i][j].z = spot->pos.z;
        }
    }
    return dbg;
}

M784_SPOTDBG *fn_1_20D8(M784_SPOTDBG *dbg, s16 del)
{
    if (dbg) {
        dbg->listener.vtbl = lbl_1_data_110;
        dbg->hook.vtbl = lbl_1_data_110 + 4;
        if (dbg) {
            dbg->listener.vtbl = lbl_1_data_68;
            dbg->hook.vtbl = lbl_1_data_68 + 4;
            fn_1_1D444(&dbg->hook, 0);
        }
        fn_1_1AF38(&dbg->listener, 0);
        if (del > 0) {
            fn_1_1139C(dbg);
        }
    }
    return dbg;
}

void fn_1_217C(M784_SPOTDBG *dbg) { }

/* Draws a green square over every spot. */
void fn_1_2180(M784_SPOTDBG *dbg, Mtx *view)
{
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            Mtx trans;
            Mtx mtx;
            GXColor color;
            PSMTXTrans(trans, dbg->pos[i][j].x, dbg->pos[i][j].y + 150.0f, dbg->pos[i][j].z);
            PSMTXRotRad(mtx, 'x', 0.0f);
            PSMTXConcat(trans, mtx, mtx);
            PSMTXConcat(*view, mtx, mtx);
            GXLoadPosMtxImm(mtx, GX_PNMTX0);
            GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
            GXSetCullMode(GX_CULL_NONE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
            GXSetZCompLoc(GX_TRUE);
            GXSetAlphaUpdate(GX_TRUE);
            GXSetColorUpdate(GX_TRUE);
            GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
            {
                GXColor c = lbl_1_rodata_3FC;
                color = c;
            }
            GXSetTevColor(GX_TEVREG0, color);
            GXSetNumTevStages(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GXSetNumTexGens(1);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
            GXSetNumChans(1);
            GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
            GXClearVtxDesc();
            GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
            GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-dbg->size, 0.0f, dbg->size);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(dbg->size, 0.0f, dbg->size);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(dbg->size, 0.0f, -dbg->size);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(-dbg->size, 0.0f, -dbg->size);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
}

void fn_1_2654(void)
{
    lbl_1_bss_30 = 0.27240694f;
    lbl_1_bss_34 = 100.0f;
}



void *lbl_1_data_110[10] = { NULL, NULL, fn_1_20D8, fn_1_217C, NULL, NULL, fn_1_2690, fn_1_2688, fn_1_2180, NULL };

/* ---- confetti and sparkles (fourth file) ---- */

float lbl_1_bss_38;
float lbl_1_bss_3C;

extern void *lbl_1_data_180[];
extern void *lbl_1_data_198[];
extern void *lbl_1_data_1B0[];
extern void *lbl_1_data_1DC[];
float lbl_1_data_138[3] = { 0.0f, 0.0f, 0.0f };
M784_PTMF lbl_1_data_144 = { 0, -1, fn_1_44F8 };
M784_PTMF lbl_1_data_150 = { 0, -1, fn_1_44F8 };
M784_PTMF lbl_1_data_15C = { 0, -1, fn_1_358C };
M784_PTMF lbl_1_data_168 = { 0, -1, fn_1_2824 };
M784_PTMF lbl_1_data_174 = { 0, -1, fn_1_2824 };

const u32 lbl_1_rodata_418[4] = { 1, 2, 4, 8 };
const GXColor lbl_1_rodata_470[4] = { { 0x88, 0x88, 0xFF, 0x32 }, { 0xAA, 0xAA, 0xFF, 0x32 }, { 0xCC, 0xCC, 0xFF, 0x32 },
    { 0xFF, 0xFF, 0xFF, 0x32 } };
const GXColor lbl_1_rodata_480[4] = { { 0x44, 0x44, 0xFF, 0x00 }, { 0x66, 0x66, 0xFF, 0x00 }, { 0x88, 0x88, 0xFF, 0x00 },
    { 0xAA, 0xAA, 0xFF, 0x00 } };
const GXColor lbl_1_rodata_4D0[4] = { { 0x22, 0x22, 0xFF, 0x24 }, { 0x44, 0x44, 0xFF, 0x24 }, { 0x66, 0x66, 0xFF, 0x24 },
    { 0x88, 0x88, 0xFF, 0x24 } };
const GXColor lbl_1_rodata_4EC[4] = { { 0xFF, 0xFF, 0x22, 0xAA }, { 0xFF, 0xFF, 0x44, 0xAA }, { 0xFF, 0xFF, 0x66, 0xAA },
    { 0xFF, 0xFF, 0x88, 0xAA } };
const GXColor lbl_1_rodata_514 = { 0xFF, 0xFF, 0x44, 0x00 };

static inline void M784_PartInit(M784_PART *obj, ANIMDATA *anim, HuVecF *pos, s16 max)
{
    s16 model;
    fn_1_1AE5C(&obj->listener, 9);
    obj->listener.vtbl = lbl_1_data_1DC;
    obj->done = 0;
    model = Hu3DParticleCreate(anim, max);
    obj->part = Hu3DData[model].hookData;
    obj->part->work = obj;
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    obj->model = model;
    obj->pos.x = pos->x;
    obj->pos.y = pos->y;
    obj->pos.z = pos->z;
    obj->time = 0.0f;
    obj->frame = 0;
}

static inline void M784_PartFini(M784_PART *obj)
{
    obj->listener.vtbl = lbl_1_data_1DC;
    obj->part->work = NULL;
    Hu3DModelKill(obj->model);
    fn_1_1AF38(&obj->listener, 0);
}

M784_PART *fn_1_2698(M784_PART *obj, ANIMDATA *anim, HuVecF *pos, s16 max)
{
    M784_PartInit(obj, anim, pos, max);
    return obj;
}

M784_PART *fn_1_27AC(M784_PART *obj, s16 del)
{
    if (obj) {
        M784_PartFini(obj);
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

void fn_1_2824(M784_PART *obj) { }

void fn_1_2828(M784_PART *obj) { }

static inline void M784_VecSet(HuVecF *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Throws one piece of confetti up from the spot again. */
static inline void M784_ConfettiThrow(M784_CONFETTI *obj, HU3D_PARTICLE_DATA *data)
{
    if (obj->dir == 0) {
        M784_VecSet(&data->vel, data->accel.x * fn_1_22CE4(-1.5f, -2.0f), fn_1_22CE4(0.5f, 1.0f), fn_1_22CE4(-0.2f, 0.2f));
    }
    else {
        M784_VecSet(&data->vel, data->accel.x * fn_1_22CE4(1.5f, 2.0f), fn_1_22CE4(0.5f, 1.0f), fn_1_22CE4(-0.2f, 0.2f));
    }
    M784_VecSet(&data->pos, fn_1_22CE4(-10.0f, 10.0f), fn_1_22CE4(-10.0f, 10.0f), fn_1_22CE4(-10.0f, 10.0f));
    if (obj->kind == 0) {
        data->scale = lbl_1_data_138[fn_1_22C00() % 3];
        data->color = lbl_1_rodata_470[fn_1_22C00() % 4];
    }
    else {
        data->scale = 30.000002f;
        data->color = lbl_1_rodata_480[fn_1_22C00() % 4];
    }
}

M784_CONFETTI *fn_1_282C(M784_CONFETTI *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 layer, s32 dir, s32 side, s32 spot,
    s32 kind)
{
    HuVecF at = *pos;
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;
    M784_PartInit(&obj->base, anim, &at, max);
    fn_1_165A0(&obj->recv);
    obj->base.listener.vtbl = lbl_1_data_1B0;
    obj->recv.vtbl = lbl_1_data_1B0 + 6;
    obj->timer = 0;
    obj->dir = dir;
    fn_1_166A8(&obj->recv, 0);
    model = obj->base.model;
    obj->base.part = Hu3DData[model].hookData;
    obj->base.part->work = obj;
    Hu3DParticleHookSet(model, fn_1_2FCC);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelLayerSet(model, layer);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    obj->base.pos.x = pos->x;
    obj->base.pos.y = pos->y;
    obj->base.pos.z = pos->z;
    obj->spot = spot;
    obj->side = side;
    obj->kind = kind;
    Hu3DModelCameraSet(model, lbl_1_rodata_418[side]);
    data = obj->base.part->data;
    end = obj->base.part->data + obj->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        fn_1_2B24(obj, data, model, i, obj->dir);
    }
    obj->base.unk1C.x = 0.0f;
    obj->base.unk1C.y = 0.0f;
    obj->base.unk1C.z = 0.0f;
    M784_SETSTATE(obj, lbl_1_data_144);
    return obj;
}

void fn_1_2B24(M784_CONFETTI *obj, HU3D_PARTICLE_DATA *data, s16 model, s32 no, s32 dir)
{
    M784_WORLD *world = lbl_1_bss_10;
    M784_SPOT *spot = &world->spots[obj->side][obj->spot];
    Hu3DModelAttrReset(model, 1);
    data->time = 0;
    data->parManId = 0;
    data->accel.x = spot->open * 0.25f;
    M784_ConfettiThrow(obj, data);
}

M784_CONFETTI *fn_1_2EDC(M784_CONFETTI *obj, s16 del)
{
    if (obj) {
        obj->base.listener.vtbl = lbl_1_data_1B0;
        obj->recv.vtbl = lbl_1_data_1B0 + 6;
        fn_1_165BC(&obj->recv, 0);
        if (obj) {
            M784_PartFini(&obj->base);
        }
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

void fn_1_2F84(M784_CONFETTI *obj)
{
    if (fn_1_11154(&obj->state)) {
        M784_CALLPTMF1(obj->state, obj);
    }
}

/* The particle hook: hands the frame to the effect object's draw entry (vtable slot 5). */
void fn_1_2FCC(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M784_PART *obj = part->work;
    ((void (*)(M784_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Moves the confetti; pieces that fall below the floor are thrown again. */
void fn_1_3028(M784_CONFETTI *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    GXColor colors[4];
    M784_WORLD *world;
    M784_SPOT *spot;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    memcpy(colors, lbl_1_rodata_4D0, sizeof(colors));
    world = lbl_1_bss_10;
    spot = &world->spots[obj->side][obj->spot];
    data = part->data;
    end = part->data + part->maxCnt;
    for (; data != end; data++) {
        data->pos.x += 2.0f * data->vel.x;
        data->pos.y += 10.0f * data->vel.y;
        data->pos.z += 2.0f * data->vel.z;
        data->accel.x = spot->open * 0.25f;
        data->vel.y -= 0.1f;
        if (data->color.a > 1) {
            data->color.a--;
        }
        if (0.0f == data->accel.x) {
            Hu3DModelAttrSet(obj->base.model, 1);
        }
        if (obj->kind == 0) {
            data->scale += 6.0f;
        }
        else {
            data->scale += 4.0f;
        }
        if (data->pos.y <= 0.0f) {
            M784_ConfettiThrow(obj, data);
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_358C(M784_CONFETTI *obj)
{
    u8 done = 0;
    if (obj->timer > 0 && --obj->timer == 0) {
        done = 1;
    }
    if (done) {
        Hu3DModelAttrReset(obj->base.model, 1);
        M784_SETSTATE(obj, lbl_1_data_150);
    }
}

void fn_1_3638(M784_CONFETTI *obj) { }

void fn_1_363C(M784_CONFETTI *obj, M784_EVMSG *msg)
{
    M784_WORLD *world = lbl_1_bss_10;
    switch (msg->p1) {
        case 0:
            obj->timer = fn_1_1F40(1.5f);
            M784_SETSTATE(obj, lbl_1_data_15C);
            break;
        case 2:
        case 7:
            break;
    }
}

M784_GLOW *fn_1_3700(M784_GLOW *obj, ANIMDATA *anim, HuVecF *pos, s16 max, float scaleMax, s32 side, s32 spot)
{
    HuVecF at = *pos;
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;
    M784_PartInit(&obj->base, anim, &at, max);
    obj->base.listener.vtbl = lbl_1_data_198;
    model = obj->base.model;
    obj->base.part = Hu3DData[model].hookData;
    obj->base.part->work = obj;
    obj->max = max;
    obj->side = side;
    obj->spot = spot;
    Hu3DParticleHookSet(model, fn_1_3C70);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelCameraSet(model, lbl_1_rodata_418[side]);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 10.0f, 0.0f, 0.0f);
    obj->base.time = 0.0f;
    obj->base.frame = 0;
    obj->pad40 = 0;
    obj->scaleMax = scaleMax;
    data = obj->base.part->data;
    end = obj->base.part->data + obj->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        ((void (*)(M784_GLOW *, HU3D_PARTICLE_DATA *))obj->base.listener.vtbl[4])(obj, data);
    }
    M784_SETSTATE(obj, lbl_1_data_168);
    return obj;
}

M784_GLOW *fn_1_39C0(M784_GLOW *obj, s16 del)
{
    if (obj) {
        obj->base.listener.vtbl = lbl_1_data_198;
        if (obj) {
            M784_PartFini(&obj->base);
        }
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

/* Puts a sparkle somewhere over the spot with a random colour and size. */
void fn_1_3A4C(M784_GLOW *obj, HU3D_PARTICLE_DATA *data)
{
    data->time = 0;
    data->parManId = 0;
    {
        float z = fn_1_22CE4(-40.0f, 40.0f);
        float x = fn_1_22CE4(-40.0f, 40.0f);
        data->pos.x = x;
        data->pos.y = 0.0f;
        data->pos.z = z;
    }
    data->vel.x = 0.0f;
    data->vel.y = 0.0f;
    data->vel.z = 0.0f;
    data->color = lbl_1_rodata_4EC[fn_1_22C00() % 4];
    data->scale = fn_1_22CE4(5.0f, obj->scaleMax);
    data->zRot = 0.017453292f * fn_1_22CAC(360.0f);
}

void fn_1_3BCC(M784_GLOW *obj)
{
    M784_WORLD *world = lbl_1_bss_10;
    if (world->spots[obj->side][obj->spot].lit) {
        Hu3DModelAttrReset(obj->base.model, 1);
    }
    if (fn_1_11154(&obj->state)) {
        M784_CALLPTMF1(obj->state, obj);
    }
}

void fn_1_3C70(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M784_PART *obj = part->work;
    ((void (*)(M784_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Grows each sparkle to its size and shrinks it away, then starts it again. */
void fn_1_3CCC(M784_GLOW *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end = part->data + part->maxCnt;
    for (; data != end; data++) {
        if (data->time == 0) {
            data->scale += 1.0f;
            if (data->scale >= obj->scaleMax) {
                data->time = 1;
            }
        }
        if (data->time == 1) {
            data->scale -= 1.0f;
            if (data->scale <= 1.0f) {
                ((void (*)(M784_GLOW *, HU3D_PARTICLE_DATA *))obj->base.listener.vtbl[4])(obj, data);
            }
        }
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

M784_GLOW *fn_1_3DDC(M784_GLOW *obj, ANIMDATA *anim, HuVecF *pos, s16 max, s32 side)
{
    HuVecF at = *pos;
    s16 model;
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *end;
    s32 i;
    M784_PartInit(&obj->base, anim, &at, max);
    obj->base.listener.vtbl = lbl_1_data_180;
    model = obj->base.model;
    obj->base.part = Hu3DData[model].hookData;
    obj->base.part->work = obj;
    obj->max = max;
    obj->side = side;
    Hu3DParticleHookSet(model, fn_1_42D0);
    Hu3DParticleBlendModeSet(model, 1);
    Hu3DModelCameraSet(model, lbl_1_rodata_418[side]);
    Hu3DModelLayerSet(model, 4);
    Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(model, 10.0f, 0.0f, 0.0f);
    obj->base.time = 0.0f;
    obj->base.frame = 0;
    obj->pad40 = 0;
    obj->speed = 4.0f;
    obj->scaleMax = 20.0f;
    data = obj->base.part->data;
    end = obj->base.part->data + obj->base.part->maxCnt;
    for (i = 0; data != end; data++, i++) {
        fn_1_411C(obj, data, i);
    }
    M784_SETSTATE(obj, lbl_1_data_174);
    return obj;
}

M784_GLOW *fn_1_4090(M784_GLOW *obj, s16 del)
{
    if (obj) {
        obj->base.listener.vtbl = lbl_1_data_180;
        if (obj) {
            M784_PartFini(&obj->base);
        }
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

/* Spaces the ring's sparkles evenly round the circle. */
void fn_1_411C(M784_GLOW *obj, HU3D_PARTICLE_DATA *data, s32 no)
{
    data->time = 0;
    data->parManId = (360 / obj->max) * no;
    data->pos.x = 0.0f;
    data->pos.y = 0.0f;
    data->pos.z = 0.0f;
    data->vel.x = 0.0f;
    data->vel.y = 10.0f;
    data->vel.z = 0.0f;
    data->color = lbl_1_rodata_514;
    data->scale = 20.0f;
    data->zRot = 0.017453292f * fn_1_22CAC(360.0f);
}

void fn_1_424C(M784_GLOW *obj)
{
    if (fn_1_11154(&obj->state)) {
        M784_CALLPTMF1(obj->state, obj);
    }
    if (obj->base.done) {
        M784_GLOW *self = obj;
        if (self) {
            ((void *(*)(void *, s16))self->base.listener.vtbl[2])(self, 1);
        }
    }
}

void fn_1_42D0(HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    M784_PART *obj = part->work;
    ((void (*)(M784_PART *, HU3D_MODEL *, HU3D_PARTICLE *, float (*)[4]))obj->listener.vtbl[5])(obj, model, part, mtx);
}

/* Spreads the ring out and fades it in and out; marks the object done when it is gone. */
void fn_1_432C(M784_GLOW *obj, HU3D_MODEL *model, HU3D_PARTICLE *part, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = part->data;
    HU3D_PARTICLE_DATA *end = part->data + part->maxCnt;
    for (; data != end; data++) {
        switch (data->time) {
            case 0:
                data->color.a += 2;
                if (data->color.a >= 0xAA) {
                    data->time = 1;
                }
                break;
            case 1:
                data->color.a -= 2;
                if (data->color.a <= 2) {
                    obj->base.done = 1;
                }
                break;
        }
        data->pos.x += obj->speed * cos(3.141592653589793 * data->parManId / 180.0);
        data->pos.z += obj->speed * sin(3.141592653589793 * data->parManId / 180.0);
        data->pos.y += data->vel.y;
        data->vel.y -= 0.5;
    }
    DCStoreRangeNoSync(part->data, part->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_44F8(M784_PART *obj) { }

void fn_1_44FC(M784_PART *obj) { }

void fn_1_4500(M784_PART *obj) { }

void fn_1_4504(M784_PART *obj) { }

void fn_1_4508(void)
{
    lbl_1_bss_38 = 0.27240694f;
    lbl_1_bss_3C = 100.0f;
    lbl_1_data_138[0] = 10.0f;
    lbl_1_data_138[1] = 20.0f;
    lbl_1_data_138[2] = 30.000002f;
}



void *lbl_1_data_180[6] = { NULL, NULL, fn_1_4090, fn_1_424C, fn_1_44FC, fn_1_432C };
void *lbl_1_data_198[6] = { NULL, NULL, fn_1_39C0, fn_1_3BCC, fn_1_3A4C, fn_1_3CCC };
void *lbl_1_data_1B0[11] = { NULL, NULL, fn_1_2EDC, fn_1_2F84, fn_1_44FC, fn_1_3028, NULL, NULL, fn_1_458C, fn_1_4584,
    fn_1_363C };
void *lbl_1_data_1DC[7] = { NULL, NULL, fn_1_27AC, fn_1_4500, fn_1_44FC, fn_1_4504, NULL };

/* ---- the sprite cache, the stage and the object set-up (fifth file) ---- */

M784_VECTOR *lbl_1_bss_48;
float lbl_1_bss_50;
float lbl_1_bss_54;
M784_STAGE *lbl_1_bss_5C;

const u32 lbl_1_rodata_540[3] = { MP7_DATANUM(0xA20011), MP7_DATANUM(0xA20012), MP7_DATANUM(0xA20014) };

static inline void M784_VecInit(M784_VECTOR *vec)
{
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
}

static inline u32 *M784_VecEnd(M784_VECTOR *vec)
{
    u32 **p = (u32 **)&vec->data;
    return *p + vec->size;
}

ANIMDATA *fn_1_4594(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

M784_VECTOR *fn_1_45E0(M784_VECTOR *cache)
{
    s32 i;
    lbl_1_bss_48 = cache;
    M784_VecInit(cache);
    for (i = 0; i < 3; i++) {
        u32 dataNum = lbl_1_rodata_540[i];
        ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
        HuSprAnimLock(anim);
        {
            ANIMDATA *item = anim;
            fn_1_4B94(cache, M784_VecEnd(cache), 1, (u32 *)&item);
        }
    }
    return cache;
}

M784_VECTOR *fn_1_46BC(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_4750(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_47DC(M784_VECTOR *cache, s16 del)
{
    if (cache) {
        if (cache && cache && cache && M784_VecData(cache)) {
            M784_VecFree(cache);
        }
        if (cache) {
            lbl_1_bss_48 = NULL;
        }
        if (del > 0) {
            fn_1_1139C(cache);
        }
    }
    return cache;
}

static inline ANIMDATA *M784_CacheAnim(M784_VECTOR *cache, s32 i)
{
    return (ANIMDATA *)(size_t)((u32 *)cache->data)[i];
}

/* Throws the two kinds of confetti over a spot. */
void fn_1_4890(M784_VECTOR *cache, HuVecF *pos, s32 max0, s32 max1, s32 layer, s32 dir, s32 side, s32 spot)
{
    M784_CONFETTI *a = fn_1_1129C(2 * (0xD4));
    M784_CONFETTI *b;
    if (a) {
        HuVecF at = *pos;
        a = fn_1_282C(a, M784_CacheAnim(cache, 0), &at, max0, layer, dir, side, spot, 0);
    }
    b = fn_1_1129C(2 * (0xD4));
    if (b) {
        HuVecF at = *pos;
        b = fn_1_282C(b, M784_CacheAnim(cache, 1), &at, max1, layer, dir, side, spot, 1);
    }
}

void fn_1_49C0(M784_VECTOR *cache, HuVecF *pos, s32 max, float scaleMax, s32 side, s32 spot)
{
    M784_GLOW *obj = fn_1_1129C(2 * (0x80));
    if (obj) {
        HuVecF at = *pos;
        obj = fn_1_3700(obj, M784_CacheAnim(cache, 2), &at, max, scaleMax, side, spot);
    }
}

void fn_1_4A6C(M784_VECTOR *cache, HuVecF *pos, s32 max, float scale, s32 side)
{
    M784_GLOW *obj = fn_1_1129C(2 * (0x80));
    if (obj) {
        HuVecF at = *pos;
        obj = fn_1_3DDC(obj, M784_CacheAnim(cache, 2), &at, max, side);
    }
}

M784_VECTOR *fn_1_4B10(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

void fn_1_4B94(M784_VECTOR *vec, u32 *pos, s32 num, u32 *value)
{
    M784_VectorInsert(vec, pos, num, value, sizeof(u32), 0x3FFFFFFF);
}

void *fn_1_4F4C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_48 = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

ANIMDATA *fn_1_4FA8(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

M784_STAGE *fn_1_4FEC(M784_STAGE *stage)
{
    lbl_1_bss_5C = stage;
    M784_VecInit(&stage->a);
    M784_VecInit(&stage->models);
    return stage;
}

M784_VECTOR *fn_1_5064(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_50F8(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_5184(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_5218(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_STAGE *fn_1_52A4(M784_STAGE *stage, s16 del)
{
    if (stage) {
        if (&stage->models && &stage->models && &stage->models && M784_VecData(&stage->models)) {
            M784_VecFree(&stage->models);
        }
        if (stage && stage && stage && M784_VecData(&stage->a)) {
            M784_VecFree(&stage->a);
        }
        if (stage) {
            lbl_1_bss_5C = NULL;
        }
        if (del > 0) {
            fn_1_1139C(stage);
        }
    }
    return stage;
}

void fn_1_538C(M784_STAGE *stage)
{
    M784_CAMDIR *dir = fn_1_1129C(sizeof(M784_CAMDIR));
    if (dir) {
        dir = fn_1_136C(dir);
    }
}

void fn_1_53D0(M784_STAGE *stage)
{
    void *obj = fn_1_1129C(2 * (0x670));
    if (obj) {
        obj = fn_1_706C(obj);
    }
}

void fn_1_5414(M784_STAGE *stage)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        void *obj = fn_1_1129C(2 * (0x88));
        if (obj) {
            obj = fn_1_81EC(obj, i);
        }
    }
}

void fn_1_5478(M784_STAGE *stage)
{
    M784_VECTOR *cache = fn_1_1129C(sizeof(M784_VECTOR));
    if (cache) {
        cache = fn_1_45E0(cache);
    }
}

void fn_1_54BC(M784_STAGE *stage)
{
    void *obj = fn_1_1129C(2 * (0x508));
    if (obj) {
        obj = fn_1_6058(obj);
    }
}

void fn_1_5500(M784_STAGE *stage)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        void *obj = fn_1_1129C(2 * (0x2C));
        if (obj) {
            obj = fn_1_A154(obj, i);
        }
    }
}

void fn_1_5564(M784_STAGE *stage)
{
    void *obj = fn_1_1129C(2 * (0x2C));
    if (obj) {
        obj = fn_1_B798(obj);
    }
}

void *fn_1_55A8(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_5C = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

void fn_1_5604(void)
{
    lbl_1_bss_50 = 0.27240694f;
    lbl_1_bss_54 = 100.0f;
}

/* ---- the minigame object and its script (sixth file) ---- */

M784_THREAD *fn_1_23870(M784_THREAD *th, u32 stackSize);
M784_THREAD *fn_1_238EC(M784_THREAD *th, s16 del);
s32 fn_1_23998(M784_THREAD *th, s32 value);
s32 fn_1_23A1C(M784_THREAD *th, s32 value);

extern void *lbl_1_data_230[];
static const u32 lbl_1_rodata_5E0[4] = { 1, 2, 4, 8 };

M784_TIMEROBJ *lbl_1_bss_58;
s32 lbl_1_bss_60;
s32 lbl_1_bss_64;
s32 lbl_1_bss_68;
float lbl_1_bss_6C;
float lbl_1_bss_70;

M784_GAME *fn_1_5638(M784_GAME *game)
{
    M784_SCENE *scene;
    M784_SCENE *made;
    M784_SCENE *tmp;
    s32 i;

    fn_1_1DED8(&game->core);
    fn_1_23870(&game->thread, 0x8000);
    fn_1_165A0(&game->recv);
    game->core.vtbl = lbl_1_data_230;
    game->thread.vtbl = lbl_1_data_230 + 6;
    game->recv.vtbl = lbl_1_data_230 + 10;
    game->unk36C = 0;
    scene = fn_1_1129C(sizeof(M784_SCENE));
    if (scene) {
        made = scene;
        fn_1_15E74(made);
        fn_1_1AFA4(&made->man);
        fn_1_4FEC(&made->stage);
        tmp = made;
        scene = tmp;
    }
    game->scene = scene;
    fn_1_166A8(&game->recv, 0);
    fn_1_C130(4);
    for (i = 0; i < 4; i++) {
        fn_1_C0D0(lbl_1_rodata_5E0[i], 0x30, 0x50, 1.2f);
    }
    fn_1_C0A0(0x68, 0x7F, 6000.0f, 1000.0f);
    return game;
}

M784_GAME *fn_1_577C(M784_GAME *game, s16 del)
{
    M784_SCENE *scene;

    if (game) {
        game->core.vtbl = lbl_1_data_230;
        game->thread.vtbl = lbl_1_data_230 + 6;
        game->recv.vtbl = lbl_1_data_230 + 10;
        if (&game->scene) {
            scene = game->scene;
            if (scene) {
                fn_1_52A4(&scene->stage, -1);
                fn_1_1B0B4(&scene->man, -1);
                fn_1_15F48(scene, -1);
                fn_1_1139C(scene);
            }
        }
        fn_1_165BC(&game->recv, 0);
        fn_1_238EC(&game->thread, 0);
        fn_1_1DF5C(&game->core, 0);
        if (del > 0) {
            fn_1_1139C(game);
        }
    }
    return game;
}

static inline M784_STAGE *M784_GetStage(void)
{
    M784_STAGE *stage = lbl_1_bss_5C;
    return stage;
}

static inline M784_WORLD *M784_GetWorld(void)
{
    M784_WORLD *world = lbl_1_bss_10;
    return world;
}

void fn_1_5864(M784_GAME *game)
{
    M784_STAGE *stage;

    fn_1_22BD0(OSGetTick());
    stage = M784_GetStage();
    fn_1_53D0(stage);
    fn_1_538C(stage);
    fn_1_5414(stage);
    fn_1_5478(stage);
    fn_1_5564(stage);
    fn_1_54BC(stage);
    fn_1_5500(stage);
}

void fn_1_58EC(M784_GAME *game)
{
    fn_1_23998(&game->thread, 0);
    fn_1_1604C();
    fn_1_1B568();
}


/* The script: event 0 with p1 0..6 marks each stage of the game. */
void fn_1_5924(M784_GAME *game)
{
    M784_WORLD *world = M784_GetWorld();
    s32 i;
    s32 j;
    s32 stream;

    fn_1_1E7F4();
    while (WipeStatGet()) {
        fn_1_23A1C(&game->thread, 0);
    }
    fn_1_169C0(0, 0, 0.0f);
    for (i = 0; i < fn_1_1F40(3.5f); i++) {
        fn_1_23A1C(&game->thread, 0);
    }
    fn_1_169C0(0, 1, 0.0f);
    fn_1_169C0(0, 2, 0.0f);
    fn_1_1E458();
    stream = HuAudBGMPlay(0x35);
    while (!fn_1_1E518()) {
        fn_1_23A1C(&game->thread, 0);
    }
    fn_1_169C0(0, 3, 0.0f);
    while (!fn_1_5B74(game)) {
        fn_1_23A1C(&game->thread, 0);
    }
    fn_1_169C0(0, 4, 0.0f);
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1E4B8();
    while (!fn_1_1E518()) {
        fn_1_23A1C(&game->thread, 0);
    }
    fn_1_169C0(0, 5, 0.0f);
    while (world->phase != 8) {
        fn_1_23A1C(&game->thread, 0);
    }
    fn_1_169C0(0, 6, 0.0f);
    if (world->outCount >= 1) {
        HuAudJinglePlay(0x68);
    }
    else {
        HuAudJinglePlay(0x6A);
    }
    fn_1_1E594();
    for (j = 0; j < lbl_1_bss_68; j++) {
        fn_1_23A1C(&game->thread, 0);
    }
    fn_1_1E84C();
    while (TRUE) {
        fn_1_23A1C(&game->thread, -1);
    }
}

static inline M784_TIMEROBJ *M784_GetTimer(void)
{
    M784_TIMEROBJ *timer = lbl_1_bss_58;
    return timer;
}

static inline u32 *M784_VecAt(M784_VECTOR *vec, s32 i)
{
    u32 *p = (u32 *)vec->data + i;
    return p;
}

/* TRUE once a side has filled every spot (one side is picked at random to go out), or time
 * is up. */
u8 fn_1_5B74(M784_GAME *game)
{
    M784_WORLD *world = M784_GetWorld();
    M784_TIMEROBJ *timer = M784_GetTimer();
    u8 found = 0;
    s32 count = 0;
    s32 side = 0;
    M784_VECTOR sides;
    M784_VECTOR *vec;
    s32 i;
    s32 j;
    s32 pick;
    u32 *at;
    u8 res;

    vec = &sides;
    vec->cap = 0;
    vec->size = 0;
    vec->data = NULL;
    for (i = 0; i < 4; i++) {
        if (world->sideRemain[i] == 0) {
            fn_1_4B94(&sides, (u32 *)sides.data + sides.size, 1, (u32 *)&i);
            count++;
            found = 1;
        }
    }
    if (found && count >= 1) {
        pick = fn_1_22C00() % count;
        at = M784_VecAt(&sides, pick);
        side = *at;
        world->sideLeft[side]--;
        for (j = 0; j < 6; j++) {
            world->spots[side][j].open = 0;
        }
        world->outCount++;
        fn_1_1E370(side);
        fn_1_1E370(side + 4);
        world->players[side].out = 1;
        world->players[side + 4].out = 1;
    }
    if (found) {
        res = 1;
        if (sides.data) {
            fn_1_1139C(sides.data);
        }
        return res;
    }
    res = fn_1_B9B0(timer);
    if (sides.data) {
        fn_1_1139C(sides.data);
    }
    return res;
}

M784_VECTOR *fn_1_5D90(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_5E24(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

void fn_1_5EB0(M784_GAME *game) { }

void fn_1_5EB4(M784_GAME *game) { }

M784_SCENE **fn_1_5EB8(M784_SCENE **slot, s16 del)
{
    if (slot) {
        M784_SCENE *scene = *slot;
        if (scene) {
            fn_1_52A4(&scene->stage, -1);
            fn_1_1B0B4(&scene->man, -1);
            fn_1_15F48(scene, -1);
            fn_1_1139C(scene);
        }
        if (del > 0) {
            fn_1_1139C(slot);
        }
    }
    return slot;
}

void fn_1_5F44(void)
{
    lbl_1_bss_60 = fn_1_6008(2);
    lbl_1_bss_64 = fn_1_5FF4(3.5);
    lbl_1_bss_68 = fn_1_5FF4(3.5);
    lbl_1_bss_6C = 0.27240694f;
    lbl_1_bss_70 = 100.0f;
}

double fn_1_5FF4(double sec)
{
    return sec * 60.0;
}

s32 fn_1_6008(s32 sec)
{
    return sec * 60;
}



void *lbl_1_data_230[16] = { NULL, NULL, fn_1_577C, fn_1_5864, fn_1_58EC, fn_1_5EB0, NULL, NULL, fn_1_6018,
    fn_1_6010, NULL, NULL, fn_1_6028, fn_1_6020, fn_1_5EB4, fn_1_5924 };

/* ---- the world: players, the boards and their spots (seventh file) ---- */

extern void *lbl_1_data_304[];
extern M784_PTMF lbl_1_data_2F8;
static const u32 lbl_1_rodata_6C8[6] = { 0x100, 0x200, 0x400, 0x800, 0x4000, 0x2000 };

HuVecF lbl_1_data_2A8[6] = { { -50.0f, 0.0f, 750.0f }, { 50.0f, 0.0f, 650.0f }, { -50.0f, 0.0f, 150.0f },
    { 50.0f, 0.0f, 50.0f }, { -50.0f, 0.0f, -300.0f }, { 50.0f, 0.0f, -350.0f } };
float lbl_1_data_2F0[2] = { -50.0f, 50.0f };
float lbl_1_bss_78;
float lbl_1_bss_7C;

s32 fn_1_6030(s32 max)
{
    return fn_1_22C28(max);
}

static inline void M784_VecClear(M784_VECTOR *vec)
{
    M784_VECTOR *v = vec;
    v->cap = 0;
    v->size = 0;
    v->data = NULL;
}

M784_WORLD *fn_1_6058(M784_WORLD *world)
{
    u8 *base;
    s32 i;

    fn_1_1AE5C(&world->listener, 6);
    base = (u8 *)&world->recv;
    if (base) {
        base = (u8 *)world;
    }
    lbl_1_bss_10 = (M784_WORLD *)base;
    fn_1_165A0(&world->recv);
    world->listener.vtbl = lbl_1_data_304;
    world->recv.vtbl = lbl_1_data_304 + 4;
    {
        M784_VECTOR *a = &world->a;
        M784_VecClear(a);
    }
    fn_1_166A8(&world->recv, 0);
    world->frame = 0;
    world->phase = 0;
    world->outCount = 0;
    fn_1_6408(world);
    fn_1_6664(world);
    M784_SETSTATE(world, lbl_1_data_2F8);
    for (i = 0; i < 4; i++) {
        world->unk188[i] = 0;
        world->sideRemain[i] = world->sideLeft[i] = 6;
        world->sideLeft[i] = 6;
    }
    return world;
}

M784_VECTOR *fn_1_61B4(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_6248(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_WORLD *fn_1_62D4(M784_WORLD *world, s16 del)
{
    if (world) {
        world->listener.vtbl = lbl_1_data_304;
        world->recv.vtbl = lbl_1_data_304 + 4;
        if (&world->a && &world->a && &world->a && M784_VecData(&world->a)) {
            M784_VecFree(&world->a);
        }
        fn_1_165BC(&world->recv, 0);
        if (&world->recv) {
            lbl_1_bss_10 = NULL;
        }
        fn_1_1AF38(&world->listener, 0);
        if (del > 0) {
            fn_1_1139C(world);
        }
    }
    return world;
}

void fn_1_63CC(M784_WORLD *world)
{
    fn_1_6A60(world);
    world->frame++;
}

typedef M784_GPLAYER M784_ACTOR;

static inline M784_ACTOR *M784_ActorAt(M784_VECTOR *vec, s32 i)
{
    return (M784_ACTOR *)(size_t)((u32 *)vec->data)[i];
}

void fn_1_6408(M784_WORLD *world)
{
    M784_VECTOR found;
    s32 i;

    M784_VecClear(&found);
    fn_1_1BAA8(1, &found);
    for (i = 0; i < 8; i++) {
        M784_WPLAYER *wp = &world->players[i];
        M784_ACTOR *actor = M784_ActorAt(&found, i);
        {
            HuVecF pos = actor->pos;
            wp->pos.x = pos.x;
            wp->pos.y = pos.y;
            wp->pos.z = pos.z;
        }
        {
            HuVecF rot = actor->hookPos;
            wp->rot.x = rot.x;
            wp->rot.y = rot.y;
            wp->rot.z = rot.z;
        }
        wp->rot.y = wp->pos.y;
        wp->unk18 = actor->playerNo;
        wp->animNo = 0;
        wp->unk20 = actor->side;
        wp->out = 0;
        wp->inside = 0;
    }
    if (found.data) {
        fn_1_1139C(found.data);
    }
}

M784_VECTOR *fn_1_6544(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

M784_VECTOR *fn_1_65D8(M784_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M784_VecData(vec)) {
            M784_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1139C(vec);
        }
    }
    return vec;
}

static inline M784_VECTOR *M784_GetCache(void)
{
    M784_VECTOR *cache = lbl_1_bss_48;
    return cache;
}

static inline s32 M784_RandIdx(s32 n)
{
    s32 k = fn_1_22C28(n);
    return k;
}

/* Lays out each board's six spots, giving each a picture in a shuffled order. */
void fn_1_6664(M784_WORLD *world)
{
    M784_VECTOR order;
    s32 i;
    M784_VECTOR *cache;
    float offs[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    s32 side;
    s32 j;
    s32 k;
    u32 *end;
    u32 *begin;
    u32 *swap;
    u32 tmp;
    s32 n;
    HuVecF pos;
    HuVecF top;

    M784_VecClear(&order);
    for (i = 0; i < 6; i++) {
        fn_1_4B94(&order, (u32 *)order.data + order.size, 1, (u32 *)&i);
    }
    cache = M784_GetCache();
    for (side = 0; side < 4; side++) {
        end = (u32 *)order.data + order.size;
        begin = (u32 *)order.data;
        n = end - begin;
        if (n > 1) {
            end--;
            for (; begin < end; begin++, n--) {
                swap = begin + M784_RandIdx(n);
                tmp = *begin;
                *begin = *swap;
                *swap = tmp;
            }
        }
        for (j = 0; j < 6; j++) {
            if (side == 0) {
                offs[j] = fn_1_22CE4(-100.0f, 100.0f);
            }
            pos = lbl_1_data_2A8[j];
            pos.z += offs[j];
            world->spots[side][j].value = j;
            world->spots[side][j].unk14 = world->spots[side][j].open = 0;
            world->spots[side][j].open = 0;
            world->spots[side][j].pos.x = pos.x;
            world->spots[side][j].pos.y = pos.y;
            world->spots[side][j].pos.z = pos.z;
            world->spots[side][j].mask = lbl_1_rodata_6C8[*fn_1_6C50(&order, j)];
            world->spots[side][j].animNo = *fn_1_6C50(&order, j);
            world->spots[side][j].unk20 = 0;
            world->spots[side][j].lit = 0;
            top = world->spots[side][j].pos;
            top.y += 100.0f;
            for (k = 0; k < 6; k++) {
                fn_1_4890(cache, &top, 4, 2, 4, j % 2, side, j);
            }
        }
    }
    if (order.data) {
        fn_1_1139C(order.data);
    }
}

/* Follows the players' actors each frame. */
void fn_1_6A60(M784_WORLD *world)
{
    M784_VECTOR found;
    s32 i;

    M784_VecClear(&found);
    fn_1_1BAA8(1, &found);
    for (i = 0; i < 8; i++) {
        M784_WPLAYER *wp = &world->players[i];
        M784_ACTOR *actor = M784_ActorAt(&found, i);
        {
            HuVecF pos = actor->pos;
            wp->pos.x = pos.x;
            wp->pos.y = pos.y;
            wp->pos.z = pos.z;
        }
        {
            HuVecF rot = actor->hookPos;
            wp->rot.x = rot.x;
            wp->rot.y = rot.y;
            wp->rot.z = rot.z;
        }
        wp->rot.y = wp->pos.y;
    }
    if (found.data) {
        fn_1_1139C(found.data);
    }
}

s32 fn_1_6B74(M784_WORLD *world, u32 i)
{
    return *fn_1_6C50(&world->a, i);
}

void fn_1_6BB8(M784_WORLD *world) { }

void fn_1_6BBC(M784_WORLD *world) { }

void fn_1_6BC0(M784_WORLD *world) { }

M784_PTMF lbl_1_data_2F8 = { 0, -1, fn_1_6BB8 };

void fn_1_6BC4(M784_WORLD *world, M784_EVMSG *msg)
{
    s32 i;
    s32 j;

    switch (msg->p1) {
        case 0:
            for (i = 0; i < 6; i++) {
                for (j = 0; j < 4; j++) {
                    world->spots[j][i].unk14 = 10;
                    world->spots[j][i].open = 10;
                }
            }
            break;
        case 1:
            break;
    }
}

u32 *fn_1_6C50(M784_VECTOR *vec, u32 i)
{
    if (i >= vec->size) {
        fprintf(M784_STDERR, "vector::at index out of range");
        fn_800F6464();
    }
    return (u32 *)vec->data + i;
}

void fn_1_6CC8(void)
{
    lbl_1_bss_78 = 0.27240694f;
    lbl_1_bss_7C = 100.0f;
    lbl_1_data_2A8[0].x = -50.0f;
    lbl_1_data_2A8[0].y = 0.0f;
    lbl_1_data_2A8[0].z = 750.0f;
    lbl_1_data_2A8[1].x = 50.0f;
    lbl_1_data_2A8[1].y = 0.0f;
    lbl_1_data_2A8[1].z = 650.0f;
    lbl_1_data_2A8[2].x = -50.0f;
    lbl_1_data_2A8[2].y = 0.0f;
    lbl_1_data_2A8[2].z = 150.0f;
    lbl_1_data_2A8[3].x = 50.0f;
    lbl_1_data_2A8[3].y = 0.0f;
    lbl_1_data_2A8[3].z = 50.0f;
    lbl_1_data_2A8[4].x = -50.0f;
    lbl_1_data_2A8[4].y = 0.0f;
    lbl_1_data_2A8[4].z = -300.0f;
    lbl_1_data_2A8[5].x = 50.0f;
    lbl_1_data_2A8[5].y = 0.0f;
    lbl_1_data_2A8[5].z = -350.0f;
    lbl_1_data_2F0[0] = -50.0f;
    lbl_1_data_2F0[1] = 50.0f;
}

/* ---- the game's entry point (eighth file) ---- */



void *lbl_1_data_304[9] = { NULL, NULL, fn_1_62D4, fn_1_63CC, NULL, NULL, fn_1_6EE4, fn_1_6EDC, fn_1_6BC4 };

void *fn_1_6EEC(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_10 = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

void ObjectSetup(void)
{
    M784_GAME *game = fn_1_1129C(2 * (0x378));
    M784_GAME *made;
    if (game) {
        game = fn_1_5638(game);
    }
    made = game;
    fn_1_1E064(&made->core, 1, 0x2000);
}

s32 lbl_1_bss_80;
s32 lbl_1_bss_84;
s32 lbl_1_bss_88;

void fn_1_6FA8(void)
{
    lbl_1_bss_80 = fn_1_6008(2);
    lbl_1_bss_84 = fn_1_5FF4(3.5);
    lbl_1_bss_88 = fn_1_5FF4(3.5);
}

void *fn_1_7028(s32 dataNum)
{
    void *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

/* ---- the boards, holes and lids (ninth file) ---- */

extern void *lbl_1_data_3E0[];
extern M784_PTMF lbl_1_data_380;
extern M784_PTMF lbl_1_data_394;
extern M784_PTMF lbl_1_data_3A0;
extern M784_PTMF lbl_1_data_3AC;
extern M784_PTMF lbl_1_data_3B8;
extern M784_PTMF lbl_1_data_3C4;
extern M784_PTMF lbl_1_data_3D0;
static const u32 lbl_1_rodata_760[4] = { 1, 2, 4, 8 };
static const s32 lbl_1_rodata_7B8[4] = { 0x7A4, 0x7A5, 0x7A6, 0x7A7 };
static const s32 lbl_1_rodata_7C8[4] = { 0x7A9, 0x7A9, 0x7A9, 0x7A9 };
static const s32 lbl_1_rodata_7D8[4] = { 0x7AD, 0x7AD, 0x7AD, 0x7AD };
void __construct_array(void *block, void *ctor, void *dtor, u32 size, u32 num);

static inline M784_MODEL *M784_NewModel(u32 dataNum)
{
    M784_MODEL *model = fn_1_1129C(sizeof(M784_MODEL));
    if (model) {
        model = fn_1_1EB2C(model, dataNum);
    }
    return model;
}

static inline void M784_DeleteModel(M784_MODEL *model)
{
    if (model) {
        if (model) {
            fn_1_1EF90(model, -1);
        }
        fn_1_1139C(model);
    }
}

M784_STAGEW *fn_1_706C(M784_STAGEW *stage)
{
    u8 *base;
    M784_MODEL *boards[4];
    M784_MODEL *src;
    M784_MODEL *copy;
    M784_MODEL *board;
    M784_LID *lid;
    s32 i;
    s32 side;
    s32 j;

    fn_1_1AE5C(&stage->listener, 5);
    base = (u8 *)&stage->recv;
    if (base) {
        base = (u8 *)stage;
    }
    lbl_1_bss_28 = (M784_STAGEW *)base;
    fn_1_165A0(&stage->recv);
    stage->listener.vtbl = lbl_1_data_3E0;
    stage->recv.vtbl = lbl_1_data_3E0 + 4;
    __construct_array(stage->slots, fn_1_760C, NULL, sizeof(u32), 8);
    {
        s32 timer = fn_1_1F40(10.0f);
        stage->timer = timer;
    }
    stage->se = 0;
    fn_1_166A8(&stage->recv, 0);
    boards[0] = M784_NewModel(MP7_DATANUM(0xA20002));
    boards[1] = M784_NewModel(MP7_DATANUM(0xA20003));
    boards[2] = M784_NewModel(MP7_DATANUM(0xA20004));
    boards[3] = M784_NewModel(MP7_DATANUM(0xA20005));
    stage->model = M784_NewModel(MP7_DATANUM(0xA20001));
    fn_1_1F3A4(stage->model, lbl_1_rodata_760[0]);
    fn_1_1F36C(stage->model, 1);
    fn_1_1EFD8(stage->model, 1);
    src = M784_NewModel(MP7_DATANUM(0xA20000));
    fn_1_1F490(src, 0);
    for (i = 0; i < 4; i++) {
        fn_1_1FB58(boards[i]);
        fn_1_1F490(boards[i], 0);
    }
    for (side = 0; side < 4; side++) {
        copy = fn_1_1129C(sizeof(M784_MODEL));
        if (copy) {
            copy = fn_1_1EE2C(copy, src);
        }
        stage->models[side] = copy;
        fn_1_1FB58(stage->models[side]);
        fn_1_1F3A4(stage->models[side], lbl_1_rodata_760[side]);
        fn_1_1F36C(stage->models[side], 1);
        fn_1_1EFD8(stage->models[side], 0x4000);
        fn_1_1F36C(boards[side], 1);
        fn_1_1F3A4(boards[side], lbl_1_rodata_760[side]);
        copy = fn_1_1129C(sizeof(M784_MODEL));
        if (copy) {
            copy = fn_1_1EE2C(copy, boards[side]);
        }
        stage->boards[side] = copy;
        fn_1_1F3A4(stage->boards[side], lbl_1_rodata_760[side]);
        fn_1_1F36C(stage->boards[side], 1);
        fn_1_1EFD8(stage->boards[side], 0x4000);
        board = boards[side];
        M784_DeleteModel(board);
        for (j = 0; j < 6; j++) {
            stage->holes[side][j] = M784_NewModel(MP7_DATANUM(0xA20007));
            fn_1_1F3A4(stage->holes[side][j], lbl_1_rodata_760[side]);
            fn_1_1F36C(stage->holes[side][j], 1);
            fn_1_1EFD8(stage->holes[side][j], 0x4000);
            lid = &stage->lids[side][j];
            lid->model = M784_NewModel(MP7_DATANUM(0xA20008));
            fn_1_1F3A4(lid->model, lbl_1_rodata_760[side]);
            fn_1_1F36C(lid->model, 1);
            fn_1_1EFD8(lid->model, 0x4000);
            lid->obj = (M784_OBJXFORM *)fn_1_1F604(lid->model, "futa");
        }
    }
    M784_DeleteModel(src);
    M784_SETSTATE(stage, lbl_1_data_380);
    return stage;
}

u32 *fn_1_760C(u32 *slot)
{
    *slot = 0;
    return slot;
}

M784_STAGEW *fn_1_7618(M784_STAGEW *stage, s16 del)
{
    if (stage) {
        stage->listener.vtbl = lbl_1_data_3E0;
        stage->recv.vtbl = lbl_1_data_3E0 + 4;
        fn_1_165BC(&stage->recv, 0);
        if (&stage->recv) {
            lbl_1_bss_28 = NULL;
        }
        fn_1_1AF38(&stage->listener, 0);
        if (del > 0) {
            fn_1_1139C(stage);
        }
    }
    return stage;
}

void fn_1_76B4(M784_STAGEW *stage)
{
    if (fn_1_11154(&stage->state)) {
        M784_CALLPTMF1(stage->state, stage);
    }
}

void fn_1_76FC(M784_STAGEW *stage) { }

void fn_1_7700(M784_STAGEW *stage)
{
    fn_1_7D44(stage);
    M784_SETSTATE(stage, lbl_1_data_394);
}

/* After the countdown, the lids lift off together. */
void fn_1_7768(M784_STAGEW *stage)
{
    u8 go = 0;
    s32 side;
    s32 j;

    if (stage->timer > 0 && --stage->timer == 0) {
        go = 1;
    }
    if (go) {
        for (side = 0; side < 4; side++) {
            for (j = 0; j < 6; j++) {
                fn_1_1F010(stage->holes[side][j], 1);
            }
            stage->se = fn_1_C050(lbl_1_rodata_7C8[side]);
        }
        fn_1_C050(0x7A8);
        M784_SETSTATE(stage, lbl_1_data_3A0);
    }
}

void fn_1_787C(M784_STAGEW *stage)
{
    s32 side;
    s32 j;
    M784_LID *lid;

    for (side = 0; side < 4; side++) {
        for (j = 0; j < 6; j++) {
            lid = &stage->lids[side][j];
            PSVECAdd(&lid->pos, &lid->vel, &lid->pos);
            fn_1_8110(stage, lid);
            fn_1_1F0F8(lid->model, &lid->pos);
        }
    }
    if (stage->lids[0][0].pos.y > 500.0f) {
        M784_SETSTATE(stage, lbl_1_data_3AC);
    }
}

void fn_1_7974(M784_STAGEW *stage)
{
    s32 side;
    s32 j;
    M784_LID *lid;

    for (side = 0; side < 4; side++) {
        for (j = 0; j < 6; j++) {
            lid = &stage->lids[side][j];
            fn_1_1EFD8(lid->model, 1);
            lid->pos.x = lid->home.x;
            lid->pos.y = lid->home.y;
            lid->pos.z = lid->home.z;
            lid->obj->mesh.base.rot.x = 0.0f;
            lid->obj->mesh.base.rot.y = 0.0f;
            lid->obj->mesh.base.rot.z = 0.0f;
            fn_1_1F0F8(lid->model, &lid->pos);
        }
    }
    M784_SETSTATE(stage, lbl_1_data_3B8);
}

/* Opens the holes over spots that have just been emptied. */
void fn_1_7A94(M784_STAGEW *stage)
{
    M784_WORLD *world = M784_GetWorld();
    M784_VECTOR *cache = M784_GetCache();
    s32 side;
    s32 j;

    for (side = 0; side < 4; side++) {
        for (j = 0; j < 6; j++) {
            if (world->spots[side][j].unk20 == 0 && world->spots[side][j].open == 0) {
                world->spots[side][j].unk20 = 1;
                world->spots[side][j].lit = 1;
                fn_1_1EFD8(stage->holes[side][j], 1);
                fn_1_1F010(stage->lids[side][j].model, 1);
                fn_1_D2DC(lbl_1_rodata_760[side], lbl_1_rodata_7B8[side], &world->spots[side][j].pos);
                fn_1_C050(lbl_1_rodata_7D8[side]);
            }
        }
    }
}

void fn_1_7C10(M784_STAGEW *stage) { }

void fn_1_7C14(M784_STAGEW *stage, M784_EVMSG *msg)
{
    M784_WORLD *world = M784_GetWorld();
    s32 i;

    switch (msg->p1) {
        case 0: {
            s32 timer = fn_1_1F40(1.5f);
            stage->timer = timer;
            M784_SETSTATE(stage, lbl_1_data_3C4);
            break;
        }
        case 3:
            M784_SETSTATE(stage, lbl_1_data_3D0);
            break;
        case 4:
            for (i = 0; i < 4; i++) {
                if (world->sideRemain[0] == 0) {
                    fn_1_C078(stage->se);
                }
            }
            break;
    }
}

/* Puts each lid over its spot, turning every other one round. */
void fn_1_7D44(M784_STAGEW *stage)
{
    M784_WORLD *world = M784_GetWorld();
    M784_VECTOR *cache = M784_GetCache();
    s32 side;
    s32 j;
    HSF_OBJECT *hole;
    HSF_OBJECT *lidObj;

    for (side = 0; side < 4; side++) {
        for (j = 0; j < 6; j++) {
            HuVecF home = { 0.0f, 0.0f, 0.0f };
            float z = world->spots[side][j].pos.z;
            float y = world->spots[side][j].pos.y;
            home.x = 0.0f;
            home.y = y;
            home.z = z;
            stage->lids[side][j].home.x = home.x;
            stage->lids[side][j].home.y = home.y;
            stage->lids[side][j].home.z = home.z;
            stage->lids[side][j].pos.x = home.x;
            stage->lids[side][j].pos.y = home.y;
            stage->lids[side][j].pos.z = home.z;
            stage->lids[side][j].vel.x = 15.0f;
            stage->lids[side][j].vel.y = 5.0f;
            stage->lids[side][j].vel.z = 0.0f;
            stage->lids[side][j].obj->mesh.base.rot.x = 0.0f;
            stage->lids[side][j].obj->mesh.base.rot.y = 0.0f;
            stage->lids[side][j].obj->mesh.base.rot.z = 0.0f;
            hole = fn_1_1F604(stage->holes[side][j], "ana");
            lidObj = fn_1_1F604(stage->lids[side][j].model, "futa");
            if (j % 2 == 0) {
                HuVecF flip = { -1.0f, 1.0f, 1.0f };
                fn_1_1F2A4(stage->holes[side][j], &flip);
                fn_1_1EFD8(stage->holes[side][j], 0x800000);
                fn_1_1F2A4(stage->lids[side][j].model, &flip);
                fn_1_1EFD8(stage->lids[side][j].model, 0x800000);
                stage->lids[side][j].vel.x *= -1.0f;
            }
            fn_1_1F0F8(stage->holes[side][j], &home);
            fn_1_1F0F8(stage->lids[side][j].model, &home);
        }
    }
}

void fn_1_8110(M784_STAGEW *stage, M784_LID *lid)
{
    lid->obj->mesh.base.rot.z -= 2.0f;
    lid->obj->mesh.base.rot.y += 6.0f;
}

void *fn_1_814C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_28 = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

float lbl_1_bss_90;
float lbl_1_bss_94;

void fn_1_81A8(void)
{
    lbl_1_bss_90 = 0.27240694f;
    lbl_1_bss_94 = 100.0f;
}



M784_PTMF lbl_1_data_380 = { 0, -1, fn_1_7700 };
M784_PTMF lbl_1_data_394 = { 0, -1, fn_1_76FC };
M784_PTMF lbl_1_data_3A0 = { 0, -1, fn_1_787C };
M784_PTMF lbl_1_data_3AC = { 0, -1, fn_1_7974 };
M784_PTMF lbl_1_data_3B8 = { 0, -1, fn_1_76FC };
M784_PTMF lbl_1_data_3C4 = { 0, -1, fn_1_7768 };
M784_PTMF lbl_1_data_3D0 = { 0, -1, fn_1_7A94 };
void *lbl_1_data_3E0[10] = { NULL, NULL, fn_1_7618, fn_1_76B4, NULL, NULL, fn_1_81E4, fn_1_81DC, fn_1_7C14, NULL };

/* ---- the players (tenth file) ---- */

extern void *lbl_1_data_51C[];
extern M784_PTMF lbl_1_data_440;
extern M784_PTMF lbl_1_data_44C;
extern M784_PTMF lbl_1_data_458;
extern M784_PTMF lbl_1_data_464;
extern M784_PTMF lbl_1_data_470;
extern M784_PTMF lbl_1_data_47C;
extern M784_PTMF lbl_1_data_488;
extern M784_PTMF lbl_1_data_4B0;
extern M784_PTMF lbl_1_data_4BC;
extern M784_PTMF lbl_1_data_4C8;
extern M784_PTMF lbl_1_data_4D4;
extern M784_PTMF lbl_1_data_4E0;
extern char lbl_1_data_494[];
extern char lbl_1_data_4EC[];
static const u32 lbl_1_rodata_830[4] = { 1, 2, 4, 8 };
static const s32 lbl_1_rodata_888[4] = { 0x7A4, 0x7A5, 0x7A6, 0x7A7 };

u32 lbl_1_data_408[8] = { MP7_DATANUM(0xB00000), MP7_DATANUM(0xAA0063), MP7_DATANUM(0xAA0064), MP7_DATANUM(0xAA0065), MP7_DATANUM(0xAA00B1), MP7_DATANUM(0xB0001F), MP7_DATANUM(0xAA0031), MP7_DATANUM(0xB00018) };
HuVecF lbl_1_data_428[2] = { { -140.0f, 0.0f, 400.0f }, { 140.0f, 0.0f, 400.0f } };

static inline s16 M784_ModelId(M784_MODEL *model)
{
    s16 id = model->id;
    return id;
}

static inline M784_MODEL *M784_GpModel(M784_GPLAYER *gp)
{
    return gp ? &gp->player.chr.model : NULL;
}

M784_GPLAYER *fn_1_81EC(M784_GPLAYER *gp, s32 playerNo)
{
    void *ctrl;
    void *made;

    fn_1_1AE5C(&gp->listener, 1);
    fn_1_216CC(&gp->player, playerNo, 2);
    fn_1_165A0(&gp->recv);
    gp->listener.vtbl = lbl_1_data_51C;
    gp->recv.vtbl = lbl_1_data_51C + 4;
    if (fn_1_21834(&gp->player)) {
        made = fn_1_1129C(2 * (0x50));
        if (made) {
            made = fn_1_AB04(made, fn_1_21860(&gp->player), playerNo, playerNo % 4);
        }
        ctrl = made;
    }
    else {
        made = fn_1_1129C(2 * (0x2C));
        if (made) {
            made = fn_1_A950(made, playerNo, playerNo % 4);
        }
        ctrl = made;
    }
    {
        void *c = ctrl;
        gp->ctrl = c;
    }
    gp->playerNo = playerNo;
    gp->item = M784_NewModel(MP7_DATANUM(0xA20006));
    gp->hook0 = CharModelItemHookGet(GwPlayerConf[gp->playerNo].charNo, 0x10, 0);
    gp->hook1 = CharModelItemHookGet(GwPlayerConf[gp->playerNo].charNo, 0x10, 4);
    gp->timer = 0;
    {
        float rotYs[2] = { 90.0f, -90.0f };
        HuVecF rot = { 0.0f, 0.0f, 0.0f };
        HuVecF *start;
        M784_SIGN *sign;

        rot.y = rotYs[gp->playerNo / 4];
        fn_1_166A8(&gp->recv, 0);
        M784_SETSTATE(gp, lbl_1_data_440);
        fn_1_1F3A4(&gp->player.chr.model, lbl_1_rodata_830[gp->playerNo % 4]);
        gp->side = gp->playerNo % 4;
        fn_1_1F36C(&gp->player.chr.model, 2);
        CharEffectLayerSet(2);
        fn_1_1FA30(&gp->player.chr.model);
        start = &lbl_1_data_428[gp->playerNo / 4];
        gp->pos.x = start->x;
        gp->pos.y = start->y;
        gp->pos.z = start->z;
        gp->rot.x = rot.x;
        gp->rot.y = rot.y;
        gp->rot.z = rot.z;
        gp->rotY = 180.0f;
        gp->hits = 0;
        gp->charMot = fn_1_217FC(&gp->player);
        fn_1_148E4(&gp->player.chr, lbl_1_data_408, 8);
        CharMotionDataClose(gp->charMot);
        fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0063), 0.0f, 0.0f, 1);
        sign = fn_1_1129C(2 * (0x78));
        if (sign) {
            sign = fn_1_44(sign, gp->playerNo, gp->side);
        }
        {
            s16 item = M784_ModelId(gp->item);
            s16 self = M784_ModelId(M784_GpModel(gp));
            Hu3DModelHookSet(self, gp->hook0, item);
        }
        Hu3DModelCameraSet(M784_ModelId(gp->item), lbl_1_rodata_830[gp->playerNo % 4]);
        switch (gp->playerNo / 4) {
            case 0:
                Hu3DModelLayerSet(M784_ModelId(gp->item), 3);
                Hu3DModelAttrSet(M784_ModelId(gp->item), 0x400000);
                break;
            case 1:
                Hu3DModelLayerSet(M784_ModelId(gp->item), 2);
                Hu3DModelScaleSet(M784_ModelId(gp->item), 0.7f, 0.7f, 0.7f);
                break;
        }
    }
    fn_1_1FE3C(&gp->player.chr.model, gp->hook1, &gp->hookPos);
    fn_1_1F0F8(&gp->player.chr.model, &gp->pos);
    fn_1_1F188(&gp->player.chr.model, &gp->rot);
    return gp;
}

M784_GPLAYER *fn_1_8724(M784_GPLAYER *gp, s16 del)
{
    M784_CTRL *ctrl;

    if (gp) {
        gp->listener.vtbl = lbl_1_data_51C;
        gp->recv.vtbl = lbl_1_data_51C + 4;
        if (&gp->ctrl) {
            ctrl = gp->ctrl;
            if (ctrl) {
                ctrl = ((M784_CTRL * (*)(M784_CTRL *, s16)) ctrl->vtbl[2])(ctrl, 1);
            }
        }
        fn_1_165BC(&gp->recv, 0);
        fn_1_21734(&gp->player, 0);
        fn_1_1AF38(&gp->listener, 0);
        if (del > 0) {
            fn_1_1139C(gp);
        }
    }
    return gp;
}

void fn_1_87EC(M784_GPLAYER *gp) { }

/* The opening: three swings at the air. */
void fn_1_87F0(M784_GPLAYER *gp)
{
    u8 go = 0;
    M784_VECTOR *cache;

    if (gp->timer > 0 && --gp->timer == 0) {
        go = 1;
    }
    if (go) {
        cache = M784_GetCache();
        {
            s32 timer = fn_1_1F40(0.25f);
            gp->timer = timer;
        }
        if (gp->hits < 3) {
            HuVecF pos = gp->pos;
            HuVecF rot = { 90.0f, 0.0f, 0.0f };
            s32 dirs[2] = { 1, -1 };
            float z = pos.z;
            float y = pos.y + 100.0f;
            float x = pos.x + dirs[gp->playerNo / 4] * 100.0f;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            fn_1_D2DC(1, lbl_1_rodata_888[0], &gp->pos);
            fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA00B1), 8.0f, 8.0f, 0);
            CharEffectHitCreate(lbl_1_rodata_830[gp->side], &pos, &rot);
            gp->hits++;
        }
        else {
            M784_SETSTATE(gp, lbl_1_data_44C);
        }
    }
}

void fn_1_8A4C(M784_GPLAYER *gp)
{
    u8 go = 0;

    if (gp->timer > 0 && --gp->timer == 0) {
        go = 1;
    }
    if (go) {
        fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xB00018), 8.0f, 8.0f, 0);
        M784_SETSTATE(gp, lbl_1_data_458);
    }
}

void fn_1_8B14(M784_GPLAYER *gp)
{
    if (fn_1_202DC(&gp->player.chr.model)) {
        if (gp->playerNo / 4 == 0) {
            Hu3DModelLayerSet(M784_ModelId(gp->item), 2);
            Hu3DModelAttrReset(M784_ModelId(gp->item), 0x400000);
        }
        fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0065), 0.0f, 0.0f, 0x40000001);
        M784_SETSTATE(gp, lbl_1_data_464);
    }
}

void fn_1_8C0C(M784_GPLAYER *gp)
{
    if (fn_1_9D60(gp, 0.0f, 3.0f)) {
        fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0063), 8.0f, 8.0f, 0x40000001);
        M784_SETSTATE(gp, lbl_1_data_470);
    }
}

void fn_1_8CC8(M784_GPLAYER *gp)
{
    M784_WORLD *world = M784_GetWorld();
    M784_WPLAYER *wp = &world->players[gp->playerNo];
    M784_SPOT *spot = &world->spots[gp->side][wp->animNo];

    fn_1_8D64(gp);
    fn_1_9698(gp);
    fn_1_1F0F8(&gp->player.chr.model, &gp->pos);
    fn_1_1F188(&gp->player.chr.model, &gp->rot);
}

static inline float M784_CtrlX(M784_CTRL *ctrl)
{
    M784_CTRL *c = ctrl;
    return c->stickX;
}

static inline float M784_CtrlY(M784_CTRL *ctrl)
{
    M784_CTRL *c = ctrl;
    return c->stickY;
}

static inline float M784_CtrlX2(M784_CTRL *ctrl)
{
    M784_CTRL *c = ctrl;
    return c->stick2X;
}

static inline float M784_CtrlY2(M784_CTRL *ctrl)
{
    M784_CTRL *c = ctrl;
    return c->stick2Y;
}

/* Walks the player along the board with the stick: the upper players use the first stick
 * value, the lower ones the second. */
void fn_1_8D64(M784_GPLAYER *gp)
{
    float x = M784_CtrlX(gp->ctrl);
    float y = M784_CtrlY(gp->ctrl);
    float mag = sqrtf(x * x + y * y);
    float x2 = M784_CtrlX2(gp->ctrl);
    float y2 = M784_CtrlY2(gp->ctrl);
    float mag2 = sqrtf(x2 * x2 + y2 * y2);
    float z = 0.0f;
    float sq = pow(x, 2.0) + pow(y, 2.0);
    float sq2 = pow(x2, 2.0) + pow(y2, 2.0);
    u8 moved = 0;

    switch (gp->playerNo) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (mag <= 0.4f) {
                if (mag <= 0.2f) {
                    fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0063), 8.0f, 8.0f, 1);
                }
                else {
                    fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0064), 8.0f, 8.0f, 1);
                    gp->rot.y = 180.0 * (atan2(x, -y) / 3.141592653589793);
                    z = gp->pos.z - 9.333333f * y;
                    moved = 1;
                }
            }
            else {
                gp->rot.y = 180.0 * (atan2(x, -y) / 3.141592653589793);
                fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0065), 8.0f, 8.0f, 1);
                z = gp->pos.z - 9.333333f * y;
                moved = 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (mag2 <= 0.4f) {
                if (mag2 <= 0.2f) {
                    fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0063), 8.0f, 8.0f, 1);
                }
                else {
                    fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0064), 8.0f, 8.0f, 1);
                    gp->rot.y = 180.0 * (atan2(x2, -y2) / 3.141592653589793);
                    z = gp->pos.z - 9.333333f * y2;
                    moved = 1;
                }
            }
            else {
                gp->rot.y = 180.0 * (atan2(x2, -y2) / 3.141592653589793);
                fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0065), 8.0f, 8.0f, 1);
                z = gp->pos.z - 9.333333f * y2;
                moved = 1;
            }
            break;
    }
    if (z < 900.0f && z > -600.0f && moved) {
        gp->pos.z = z;
    }
}

void fn_1_95AC(M784_GPLAYER *gp)
{
    if (fn_1_9D60(gp, 0.0f, 3.0f)) {
        M784_WORLD *world;
        fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xB00000), 8.0f, 8.0f, 1);
        world = M784_GetWorld();
        world->phase++;
        M784_SETSTATE(gp, lbl_1_data_47C);
    }
}

static inline u32 M784_CtrlBtn(M784_CTRL *ctrl)
{
    M784_CTRL *c = ctrl;
    u32 btn = c->btn;
    return btn;
}

/* Taps the picture under the player when its button is pressed. */
void fn_1_9698(M784_GPLAYER *gp)
{
    M784_WORLD *world = M784_GetWorld();
    M784_VECTOR *cache = M784_GetCache();
    M784_WPLAYER *wp = &world->players[gp->playerNo];
    M784_SPOT *spot = &world->spots[gp->side][wp->animNo];
    HuVecF rot = { 90.0f, 0.0f, 0.0f };
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    u32 mask;
    float rotY;

    pos.x = spot->pos.x;
    pos.y = 100.0f;
    pos.z = spot->pos.z;
    if (!wp->inside || spot->open == 0) {
        return;
    }
    mask = spot->mask;
    rotY = 90.0f;
    if (gp->playerNo >= 4) {
        rotY = 270.0f;
    }
    if (mask & M784_CtrlBtn(gp->ctrl)) {
        gp->rot.y = rotY;
        fn_1_D2DC(1, lbl_1_rodata_888[gp->side], &gp->pos);
        fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA00B1), 8.0f, 8.0f, 0);
        CharEffectHitCreate(lbl_1_rodata_830[gp->side], &pos, &rot);
        if (world->sideLeft[gp->side] - 1 != 0) {
            spot->unk14--;
            spot->open--;
            if (spot->open == 0) {
                world->sideLeft[gp->side]--;
                world->sideRemain[gp->side]--;
            }
        }
        else {
            spot->unk14--;
            if (spot->unk14 == 0) {
                printf(lbl_1_data_494, gp->side);
                world->sideRemain[gp->side]--;
                world->unk188[gp->side] = wp->animNo;
            }
        }
        M784_SETSTATE(gp, lbl_1_data_488);
    }
}

void fn_1_996C(M784_GPLAYER *gp)
{
    if (fn_1_202DC(&gp->player.chr.model)) {
        fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0063), 8.0f, 8.0f, 0x40000001);
        M784_SETSTATE(gp, lbl_1_data_4B0);
    }
}

void fn_1_9A10(M784_GPLAYER *gp) { }

void fn_1_9A14(M784_GPLAYER *gp)
{
    M784_CTRL *ctrl;

    if (fn_1_11154(&gp->state)) {
        M784_CALLPTMF1(gp->state, gp);
    }
    ctrl = gp->ctrl;
    ((void (*)(M784_CTRL *, M784_GPLAYER *))ctrl->vtbl[4])(ctrl, gp);
    fn_1_1FE3C(&gp->player.chr.model, gp->hook1, &gp->hookPos);
}

void fn_1_9A90(M784_GPLAYER *gp, M784_EVMSG *msg)
{
    M784_WORLD *world = M784_GetWorld();
    M784_WPLAYER *wp = &world->players[gp->playerNo];

    switch (msg->p1) {
        case 0:
            if (gp->side == 0) {
                s32 timer = fn_1_1F40(0.5f);
                gp->timer = timer;
                M784_SETSTATE(gp, lbl_1_data_4BC);
            }
            else {
                s32 timer = fn_1_1F40(0.5f);
                gp->timer = timer;
                fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0063), 0.0f, 0.0f, 0x40000001);
                M784_SETSTATE(gp, lbl_1_data_4C8);
            }
            break;
        case 3:
            M784_SETSTATE(gp, lbl_1_data_4D4);
            break;
        case 4: {
            HuVecF pos;
            CharModelHookDustCreate(gp->charMot, gp->hook0);
            fn_1_1FE3C(&gp->player.chr.model, gp->hook0, &pos);
            CharEffectSmokeCreate(lbl_1_rodata_830[gp->side], &pos);
            fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0065), 8.0f, 8.0f, 1);
            M784_SETSTATE(gp, lbl_1_data_4E0);
            break;
        }
        case 6:
            if (wp->out) {
                printf(lbl_1_data_4EC, gp->playerNo);
                fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xB0001F), 8.0f, 8.0f, 0);
            }
            else {
                fn_1_14A6C(&gp->player.chr, MP7_DATANUM(0xAA0031), 8.0f, 8.0f, 0);
            }
            break;
    }
}

/* Turns the player toward an angle by step degrees a frame; TRUE once it faces it. */
u8 fn_1_9D60(M784_GPLAYER *gp, float target, float step)
{
    float d = target - gp->rot.y;
    float d2;
    if ((float)fabs(d) <= step) {
        gp->rot.y = target;
        fn_1_1F188(&gp->player.chr.model, &gp->rot);
        return 1;
    }
    d2 = (360.0f + target) - gp->rot.y;
    if ((float)fabs(d2) <= step) {
        gp->rot.y = target;
        fn_1_1F188(&gp->player.chr.model, &gp->rot);
        return 1;
    }
    if (gp->rot.y >= 180.0f || gp->rot.y < 0.0f) {
        gp->rot.y += step;
    }
    else if (gp->rot.y < 180.0f || gp->rot.y >= 360.0f) {
        gp->rot.y -= step;
    }
    fn_1_1F188(&gp->player.chr.model, &gp->rot);
    return 0;
}

M784_CTRL **fn_1_9F44(M784_CTRL **slot, s16 del)
{
    M784_CTRL *ctrl;

    if (slot) {
        ctrl = *slot;
        if (ctrl) {
            ctrl = ((M784_CTRL * (*)(M784_CTRL *, s16)) ctrl->vtbl[2])(ctrl, 1);
        }
        if (del > 0) {
            fn_1_1139C(slot);
        }
    }
    return slot;
}

float lbl_1_bss_98;
float lbl_1_bss_9C;
s32 lbl_1_bss_A0;
s32 lbl_1_bss_A4;
s32 lbl_1_bss_A8;

void fn_1_9FC0(void)
{
    lbl_1_bss_98 = 0.27240694f;
    lbl_1_bss_9C = 100.0f;
    lbl_1_bss_A0 = fn_1_6008(2);
    lbl_1_bss_A4 = fn_1_5FF4(3.5);
    lbl_1_bss_A8 = fn_1_5FF4(3.5);
    lbl_1_data_428[0].x = -140.0f;
    lbl_1_data_428[0].y = 0.0f;
    lbl_1_data_428[0].z = 400.0f;
    lbl_1_data_428[1].x = 140.0f;
    lbl_1_data_428[1].y = 0.0f;
    lbl_1_data_428[1].z = 400.0f;
}



M784_PTMF lbl_1_data_440 = { 0, -1, fn_1_87EC };
M784_PTMF lbl_1_data_44C = { 0, -1, fn_1_8A4C };
M784_PTMF lbl_1_data_458 = { 0, -1, fn_1_8B14 };
M784_PTMF lbl_1_data_464 = { 0, -1, fn_1_8C0C };
M784_PTMF lbl_1_data_470 = { 0, -1, fn_1_87EC };
M784_PTMF lbl_1_data_47C = { 0, -1, fn_1_87EC };
M784_PTMF lbl_1_data_488 = { 0, -1, fn_1_996C };
char lbl_1_data_494[] = "\x8A\xAE\x97\xB9\x82\xB5\x82\xDC\x82\xB5\x82\xBD" "cam_id = %d\n";
M784_PTMF lbl_1_data_4B0 = { 0, -1, fn_1_8CC8 };
M784_PTMF lbl_1_data_4BC = { 0, -1, fn_1_87F0 };
M784_PTMF lbl_1_data_4C8 = { 0, -1, fn_1_8C0C };
M784_PTMF lbl_1_data_4D4 = { 0, -1, fn_1_8CC8 };
M784_PTMF lbl_1_data_4E0 = { 0, -1, fn_1_95AC };
char lbl_1_data_4EC[] = "\x8F\x9F\x97\x98\x8E\xD2\x82\xCD=%d\x82\xC5\x82\xB7\n";
void *lbl_1_data_51C[9] = { NULL, NULL, fn_1_8724, fn_1_9A14, NULL, NULL, fn_1_A108, fn_1_A100, fn_1_9A90 };

/* ---- the marks under the players (eleventh file) ---- */

extern void *lbl_1_data_540[];
static const u32 lbl_1_rodata_9A0[4] = { 1, 2, 4, 8 };
const GXColor lbl_1_rodata_9FC = { 0x00, 0x00, 0x20, 0x60 };
float lbl_1_bss_B0;
float lbl_1_bss_B4;
float lbl_1_bss_B8;

static inline void *M784_ReadAnim(s32 dataNum)
{
    void *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

void *fn_1_A110(s32 dataNum)
{
    void *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    return anim;
}

static inline M784_MODEL *M784_MarkModel(M784_MARK *mark)
{
    return mark ? &mark->hook.model : NULL;
}

M784_MARK *fn_1_A154(M784_MARK *mark, s32 playerNo)
{
    M784_MARK *base = mark;
    M784_WORLD *world;
    s32 side;

    fn_1_1AE5C(&base->listener, 2);
    fn_1_1D3F0(&base->hook);
    base->listener.vtbl = lbl_1_data_68;
    base->hook.vtbl = lbl_1_data_68 + 4;
    mark->listener.vtbl = lbl_1_data_540;
    mark->hook.vtbl = lbl_1_data_540 + 4;
    {
        void *anim = M784_ReadAnim(MP7_DATANUM(0xA20013));
        void *a = anim;
        mark->anim = a;
    }
    world = M784_GetWorld();
    mark->playerNo = playerNo;
    side = world->players[mark->playerNo].unk20;
    Hu3DModelCameraSet(M784_ModelId(M784_MarkModel(mark)), lbl_1_rodata_9A0[side]);
    Hu3DModelLayerSet(M784_ModelId(M784_MarkModel(mark)), 1);
    return mark;
}

M784_MARK *fn_1_A2A4(M784_MARK *mark, s16 del)
{
    if (mark) {
        mark->listener.vtbl = lbl_1_data_540;
        mark->hook.vtbl = lbl_1_data_540 + 4;
        if (mark) {
            mark->listener.vtbl = lbl_1_data_68;
            mark->hook.vtbl = lbl_1_data_68 + 4;
            fn_1_1D444(&mark->hook, 0);
            fn_1_1AF38(&mark->listener, 0);
        }
        if (del > 0) {
            fn_1_1139C(mark);
        }
    }
    return mark;
}

void fn_1_A348(M784_MARK *mark)
{
    M784_WORLD *world = M784_GetWorld();
    M784_WPLAYER *wp = &world->players[mark->playerNo];
    HuVecF *at = &wp->rot;

    mark->pos.x = at->x;
    mark->pos.y = at->y;
    mark->pos.z = at->z;
    mark->pos.y += 1.0f;
}

void fn_1_A3C8(M784_MARK *mark, Mtx *view)
{
    Mtx trans;
    Mtx mtx;
    GXColor color;

    PSMTXTrans(trans, mark->pos.x, mark->pos.y, mark->pos.z);
    PSMTXRotRad(mtx, 'x', 0.0f);
    PSMTXConcat(trans, mtx, mtx);
    PSMTXConcat(*view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    HuSprTexLoad(mark->anim, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    {
        GXColor c = lbl_1_rodata_9FC;
        color = c;
    }
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-lbl_1_bss_B8, 0.0f, lbl_1_bss_B8);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(lbl_1_bss_B8, 0.0f, lbl_1_bss_B8);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(lbl_1_bss_B8, 0.0f, -lbl_1_bss_B8);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-lbl_1_bss_B8, 0.0f, -lbl_1_bss_B8);
    GXTexCoord2f32(0.0f, 1.0f);
}

void fn_1_A7F8(void)
{
    lbl_1_bss_B0 = 0.27240694f;
    lbl_1_bss_B4 = 100.0f;
    lbl_1_bss_B8 = 40.0f;
}



void *lbl_1_data_540[10] = { NULL, NULL, fn_1_A2A4, fn_1_A348, NULL, NULL, fn_1_A84C, fn_1_A844, fn_1_A3C8, NULL };

/* ---- the controllers (twelfth file) ---- */

extern void *lbl_1_data_5E4[];

M784_CTRL *fn_1_A854(M784_CTRL *ctrl)
{
    fn_1_165A0((M784_EVRECV *)ctrl);
    ctrl->vtbl = lbl_1_data_5E4;
    ctrl->stickX = 0.0f;
    ctrl->stickY = 0.0f;
    ctrl->stick2X = 0.0f;
    ctrl->stick2Y = 0.0f;
    ctrl->target = 0;
    fn_1_166A8((M784_EVRECV *)ctrl, 0);
    return ctrl;
}

M784_CTRL *fn_1_A8E8(M784_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_5E4;
        fn_1_165BC((M784_EVRECV *)ctrl, 0);
        if (del > 0) {
            fn_1_1139C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_A94C(M784_CTRL *ctrl) { }

extern void *lbl_1_data_5BC[];
extern void *lbl_1_data_5D0[];
extern M784_PTMF lbl_1_data_568;
extern M784_PTMF lbl_1_data_574;
extern M784_PTMF lbl_1_data_580;
extern M784_PTMF lbl_1_data_58C;
extern M784_PTMF lbl_1_data_598;
extern M784_PTMF lbl_1_data_5A4;
extern M784_PTMF lbl_1_data_5B0;
const u32 lbl_1_rodata_A30[6] = { 0x100, 0x200, 0x400, 0x800, 0x4000, 0x2000 };
const float lbl_1_rodata_A48[8] = { 80.0f, 50.0f, 30.0f, 10.0f, 20.0f, 40.0f, 70.0f, 90.0f };

static inline void M784_CtrlInit(M784_CTRL *ctrl)
{
    fn_1_165A0((M784_EVRECV *)ctrl);
    ctrl->vtbl = lbl_1_data_5E4;
    ctrl->stickX = 0.0f;
    ctrl->stickY = 0.0f;
    ctrl->stick2X = 0.0f;
    ctrl->stick2Y = 0.0f;
    ctrl->target = 0;
    fn_1_166A8((M784_EVRECV *)ctrl, 0);
}

/* The pad controller (0x2C). */
M784_CTRL *fn_1_A950(M784_CTRL *ctrl, s32 playerNo, s32 side)
{
    M784_CTRL *base = ctrl;

    M784_CtrlInit(base);
    ctrl->vtbl = lbl_1_data_5D0;
    ctrl->playerNo = playerNo;
    ctrl->side = side;
    ctrl->isCom = 0;
    return ctrl;
}

M784_CTRL *fn_1_AA1C(M784_CTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->vtbl = lbl_1_data_5D0;
        if (ctrl) {
            ctrl->vtbl = lbl_1_data_5E4;
            fn_1_165BC((M784_EVRECV *)ctrl, 0);
        }
        if (del > 0) {
            fn_1_1139C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_AA94(M784_CTRL *ctrl, M784_GPLAYER *gp)
{
    ctrl->stickX = fn_1_21E34(&gp->player);
    ctrl->stickY = fn_1_21EFC(&gp->player);
    ctrl->stick2X = fn_1_21FC4(&gp->player);
    ctrl->stick2Y = fn_1_2208C(&gp->player);
    ctrl->btn = fn_1_21CD4(&gp->player);
}

/* The computer controller (0x50). */
M784_COMCTRL *fn_1_AB04(M784_COMCTRL *ctrl, s32 level, s32 playerNo, s32 side)
{
    M784_CTRL *base = &ctrl->base;

    M784_CtrlInit(base);
    ctrl->base.vtbl = lbl_1_data_5BC;
    ctrl->level = level;
    ctrl->unk3C = fn_1_22C00() % 2;
    ctrl->timer = 0;
    fn_1_166A8((M784_EVRECV *)ctrl, 0);
    ctrl->base.playerNo = playerNo;
    ctrl->base.side = side;
    ctrl->base.isCom = 1;
    {
        s32 timer = fn_1_1F40(1.0f);
        ctrl->timer = timer;
    }
    ctrl->base.btn = 0;
    ctrl->base.stickY = 0.0f;
    ctrl->base.stick2Y = 0.0f;
    ctrl->goal.x = 0.0f;
    ctrl->goal.y = 0.0f;
    ctrl->goal.z = 0.0f;
    M784_SETSTATE(ctrl, lbl_1_data_568);
    return ctrl;
}

M784_COMCTRL *fn_1_ACC0(M784_COMCTRL *ctrl, s16 del)
{
    if (ctrl) {
        ctrl->base.vtbl = lbl_1_data_5BC;
        if (ctrl) {
            ctrl->base.vtbl = lbl_1_data_5E4;
            fn_1_165BC((M784_EVRECV *)ctrl, 0);
        }
        if (del > 0) {
            fn_1_1139C(ctrl);
        }
    }
    return ctrl;
}

void fn_1_AD38(M784_COMCTRL *ctrl)
{
    if (fn_1_11154(&ctrl->state)) {
        M784_CALLPTMF1(ctrl->state, ctrl);
    }
}

void fn_1_AD80(M784_COMCTRL *ctrl, void *arg)
{
    M784_SETSTATE(ctrl, lbl_1_data_574);
}

/* Picks the nearest open spot on the computer's half of the board. */
void fn_1_ADC4(M784_COMCTRL *ctrl)
{
    M784_WORLD *world = M784_GetWorld();
    M784_WPLAYER *wp = &world->players[ctrl->base.playerNo];
    HuVecF me = wp->pos;
    float best = 10000.0f;
    s32 i;

    for (i = ctrl->base.playerNo / 4; i < 6; i += 2) {
        M784_SPOT *spot = &world->spots[ctrl->base.side][i];
        if (spot->open != 0) {
            HuVecF at = spot->pos;
            float z = at.z;
            float dist;
            at.x = 0.0f;
            at.y = 0.0f;
            at.z = z;
            dist = sqrtf(PSVECSquareDistance(&me, &at));
            if (best > dist) {
                ctrl->base.target = i;
                best = dist;
                ctrl->goal.x = at.x;
                ctrl->goal.y = at.y;
                ctrl->goal.z = at.z;
            }
        }
    }
    M784_SETSTATE(ctrl, lbl_1_data_580);
}

/* Walks to the goal. */
void fn_1_B0BC(M784_COMCTRL *ctrl)
{
    M784_WORLD *world = M784_GetWorld();
    M784_WPLAYER *wp = &world->players[ctrl->base.playerNo];
    HuVecF me = wp->pos;
    u8 upper = 0;
    float stick = 0.0f;
    float dist;

    {
        float z = me.z;
        me.x = 0.0f;
        me.y = 0.0f;
        me.z = z;
    }
    dist = sqrtf(PSVECSquareDistance(&me, &ctrl->goal));
    if (ctrl->base.playerNo <= 3) {
        upper = 1;
    }
    else {
        upper = 0;
    }
    if (ctrl->goal.z >= me.z) {
        stick = -0.8f;
    }
    else {
        stick = 0.8f;
    }
    if (upper) {
        ctrl->base.stickY = stick;
    }
    else {
        ctrl->base.stick2Y = stick;
    }
    if (dist <= 10.0f) {
        if (upper) {
            ctrl->base.stickY = 0.0f;
        }
        else {
            ctrl->base.stick2Y = 0.0f;
        }
        M784_SETSTATE(ctrl, lbl_1_data_58C);
    }
}

/* Taps the spot's button, sometimes the wrong one. */
void fn_1_B3DC(M784_COMCTRL *ctrl)
{
    M784_WORLD *world = M784_GetWorld();
    M784_WPLAYER *wp = &world->players[ctrl->base.playerNo];
    M784_SPOT *spot = &world->spots[ctrl->base.side][ctrl->base.target];
    u8 go;

    ctrl->base.btn = 0;
    go = 0;
    if (ctrl->timer > 0 && --ctrl->timer == 0) {
        go = 1;
    }
    if (go) {
        if ((float)(fn_1_22C00() % 100) >= lbl_1_rodata_A48[ctrl->level]) {
            ctrl->base.btn = spot->mask;
        }
        else {
            ctrl->base.btn = lbl_1_rodata_A30[fn_1_22C00() % 6];
        }
        if (spot->open == 0) {
            M784_SETSTATE(ctrl, lbl_1_data_598);
        }
        {
            s32 timer = fn_1_1F40(0.3f);
            ctrl->timer = timer;
        }
    }
}

void fn_1_B5A0(M784_COMCTRL *ctrl, M784_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            fn_1_B66C(ctrl);
            M784_SETSTATE(ctrl, lbl_1_data_5A4);
            break;
        case 4:
            M784_SETSTATE(ctrl, lbl_1_data_5B0);
            break;
    }
}

/* Picks one of the spots on the computer's half at random. */
void fn_1_B66C(M784_COMCTRL *ctrl)
{
    M784_WORLD *world = M784_GetWorld();
    s32 half = ctrl->base.playerNo / 4;
    s32 i = half + (fn_1_22C00() % 2) * 2;
    M784_SPOT *spot = &world->spots[ctrl->base.side][i];
    HuVecF at = spot->pos;
    float z = at.z;

    at.x = 0.0f;
    at.y = 0.0f;
    at.z = z;
    ctrl->base.target = i;
    ctrl->goal.x = at.x;
    ctrl->goal.y = at.y;
    ctrl->goal.z = at.z;
}

void fn_1_B760(M784_COMCTRL *ctrl) { }

float lbl_1_bss_C0;
float lbl_1_bss_C4;

void fn_1_B764(void)
{
    lbl_1_bss_C0 = 0.27240694f;
    lbl_1_bss_C4 = 100.0f;
}

M784_PTMF lbl_1_data_568 = { 0, -1, fn_1_B760 };
M784_PTMF lbl_1_data_574 = { 0, -1, fn_1_ADC4 };
M784_PTMF lbl_1_data_580 = { 0, -1, fn_1_B0BC };
M784_PTMF lbl_1_data_58C = { 0, -1, fn_1_B3DC };
M784_PTMF lbl_1_data_598 = { 0, -1, fn_1_ADC4 };
M784_PTMF lbl_1_data_5A4 = { 0, -1, fn_1_B0BC };
M784_PTMF lbl_1_data_5B0 = { 0, -1, fn_1_B760 };
void *lbl_1_data_5BC[5] = { NULL, NULL, fn_1_ACC0, fn_1_B5A0, fn_1_AD38 };
void *lbl_1_data_5D0[5] = { NULL, NULL, fn_1_AA1C, fn_1_A94C, fn_1_AA94 };
void *lbl_1_data_5E4[5] = { NULL, NULL, fn_1_A8E8, fn_1_A94C, NULL };

/* ---- the timer (thirteenth file) ---- */

extern void *lbl_1_data_628[];
extern M784_PTMF lbl_1_data_5F8;
extern M784_PTMF lbl_1_data_604;
extern M784_PTMF lbl_1_data_610;
extern M784_PTMF lbl_1_data_61C;

M784_TIMEROBJ *fn_1_B798(M784_TIMEROBJ *t)
{
    u8 *base;

    fn_1_165A0(&t->recv);
    base = (u8 *)&t->listener;
    if (base) {
        base = (u8 *)t;
    }
    lbl_1_bss_58 = (M784_TIMEROBJ *)base;
    fn_1_1AE5C(&t->listener, 0);
    t->recv.vtbl = lbl_1_data_628;
    t->listener.vtbl = lbl_1_data_628 + 4;
    t->started = 0;
    t->stopped = 0;
    t->time = 0.0f;
    fn_1_166A8(&t->recv, 0);
    t->timer = MgTimerCreate(0);
    MgTimerParamSet(t->timer, 1800, 0, 0);
    MgTimerBackColorSet(t->timer, 0, 0, 0);
    M784_SETSTATE(t, lbl_1_data_5F8);
    return t;
}

M784_TIMEROBJ *fn_1_B8B0(M784_TIMEROBJ *t, s16 del)
{
    if (t) {
        t->recv.vtbl = lbl_1_data_628;
        t->listener.vtbl = lbl_1_data_628 + 4;
        MgTimerKill(t->timer);
        fn_1_1AF38(&t->listener, 0);
        if (&t->listener) {
            lbl_1_bss_58 = NULL;
        }
        fn_1_165BC(&t->recv, 0);
        if (del > 0) {
            fn_1_1139C(t);
        }
    }
    return t;
}

void fn_1_B954(M784_TIMEROBJ *t)
{
    if (fn_1_11154(&t->state)) {
        M784_CALLPTMF1(t->state, t);
    }
}

void fn_1_B99C(M784_TIMEROBJ *t)
{
    t->started = 0;
    t->stopped = 1;
}

u8 fn_1_B9B0(M784_TIMEROBJ *t)
{
    u8 done = 0;
    if (MgTimerDoneCheck(t->timer) && t->started) {
        done = 1;
    }
    return done;
}

void fn_1_BA08(M784_TIMEROBJ *t) { }

void fn_1_BA0C(M784_TIMEROBJ *t)
{
    t->time += 0.016666666666666666;
    if (t->time >= 270.0f && !t->started) {
        t->started = 1;
        MgTimerModeOnSet(t->timer, 1);
    }
}

void fn_1_BA8C(M784_TIMEROBJ *t)
{
    if (t->started && t->timer->stopF == 0) {
        t->timer->stopF = 1;
        t->timer->mode = 1;
        M784_SETSTATE(t, lbl_1_data_604);
    }
}

void fn_1_BB04(M784_TIMEROBJ *t, M784_EVMSG *msg)
{
    switch (msg->p1) {
        case 3:
            t->started = 0;
            t->stopped = 1;
            M784_SETSTATE(t, lbl_1_data_610);
            break;
        case 4:
            M784_SETSTATE(t, lbl_1_data_61C);
            break;
    }
}

void *fn_1_BBB0(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_58 = NULL;
        if (del > 0) {
            fn_1_1139C(obj);
        }
    }
    return obj;
}

float lbl_1_bss_C8;
float lbl_1_bss_CC;

void fn_1_BC0C(void)
{
    lbl_1_bss_C8 = 0.27240694f;
    lbl_1_bss_CC = 100.0f;
}



M784_PTMF lbl_1_data_5F8 = { 0, -1, fn_1_BA08 };
M784_PTMF lbl_1_data_604 = { 0, -1, fn_1_BA08 };
M784_PTMF lbl_1_data_610 = { 0, -1, fn_1_BA0C };
M784_PTMF lbl_1_data_61C = { 0, -1, fn_1_BA8C };
void *lbl_1_data_628[10] = { NULL, NULL, fn_1_B8B0, fn_1_BB04, NULL, NULL, fn_1_BC48, fn_1_BC40, fn_1_B954, NULL };

void fn_1_12F8(void *sub, s16 del) { fn_1_1210((M784_SIGN *)((u8 *)sub - offsetof(M784_SIGN, hook)), del); }
void fn_1_1300(void *sub, Mtx *view) { fn_1_8AC((M784_SIGN *)((u8 *)sub - offsetof(M784_SIGN, hook)), view); }
void fn_1_1308(void *sub, s16 del) { fn_1_2E8((M784_SIGN *)((u8 *)sub - offsetof(M784_SIGN, hook)), del); }
void fn_1_1310(void *sub, M784_EVMSG *msg) { fn_1_3F0((M784_SIGN *)((u8 *)sub - offsetof(M784_SIGN, recv)), msg); }
void fn_1_1318(void *sub, s16 del) { fn_1_2E8((M784_SIGN *)((u8 *)sub - offsetof(M784_SIGN, recv)), del); }
void fn_1_1F88(void *sub, M784_EVMSG *msg) { fn_1_19FC((M784_CAMDIR *)((u8 *)sub - offsetof(M784_CAMDIR, recv)), msg); }
void fn_1_1F90(void *sub, s16 del) { fn_1_173C((M784_CAMDIR *)((u8 *)sub - offsetof(M784_CAMDIR, recv)), del); }
void fn_1_2688(void *sub, Mtx *view) { fn_1_2180((M784_SPOTDBG *)((u8 *)sub - offsetof(M784_SPOTDBG, hook)), view); }
void fn_1_2690(void *sub, s16 del) { fn_1_20D8((M784_SPOTDBG *)((u8 *)sub - offsetof(M784_SPOTDBG, hook)), del); }
void fn_1_4584(void *sub, M784_EVMSG *msg) { fn_1_363C((M784_CONFETTI *)((u8 *)sub - offsetof(M784_CONFETTI, recv)), msg); }
void fn_1_458C(void *sub, s16 del) { fn_1_2EDC((M784_CONFETTI *)((u8 *)sub - offsetof(M784_CONFETTI, recv)), del); }
void fn_1_6010(void *sub) { fn_1_5924((M784_GAME *)((u8 *)sub - offsetof(M784_GAME, thread))); }
void fn_1_6018(void *sub, s16 del) { fn_1_577C((M784_GAME *)((u8 *)sub - offsetof(M784_GAME, thread)), del); }
void fn_1_6020(void *sub) { fn_1_5EB4((M784_GAME *)((u8 *)sub - offsetof(M784_GAME, recv))); }
void fn_1_6028(void *sub, s16 del) { fn_1_577C((M784_GAME *)((u8 *)sub - offsetof(M784_GAME, recv)), del); }
void fn_1_6EDC(void *sub, M784_EVMSG *msg) { fn_1_6BC4((M784_WORLD *)((u8 *)sub - offsetof(M784_WORLD, recv)), msg); }
void fn_1_6EE4(void *sub, s16 del) { fn_1_62D4((M784_WORLD *)((u8 *)sub - offsetof(M784_WORLD, recv)), del); }
void fn_1_81DC(void *sub, M784_EVMSG *msg) { fn_1_7C14((M784_STAGEW *)((u8 *)sub - offsetof(M784_STAGEW, recv)), msg); }
void fn_1_81E4(void *sub, s16 del) { fn_1_7618((M784_STAGEW *)((u8 *)sub - offsetof(M784_STAGEW, recv)), del); }
void fn_1_A100(void *sub, M784_EVMSG *msg) { fn_1_9A90((M784_GPLAYER *)((u8 *)sub - offsetof(M784_GPLAYER, recv)), msg); }
void fn_1_A108(void *sub, s16 del) { fn_1_8724((M784_GPLAYER *)((u8 *)sub - offsetof(M784_GPLAYER, recv)), del); }
void fn_1_A844(void *sub, Mtx *view) { fn_1_A3C8((M784_MARK *)((u8 *)sub - offsetof(M784_MARK, hook)), view); }
void fn_1_A84C(void *sub, s16 del) { fn_1_A2A4((M784_MARK *)((u8 *)sub - offsetof(M784_MARK, hook)), del); }
void fn_1_BC40(void *sub) { fn_1_B954((M784_TIMEROBJ *)((u8 *)sub - offsetof(M784_TIMEROBJ, listener))); }
void fn_1_BC48(void *sub, s16 del) { fn_1_B8B0((M784_TIMEROBJ *)((u8 *)sub - offsetof(M784_TIMEROBJ, listener)), del); }
