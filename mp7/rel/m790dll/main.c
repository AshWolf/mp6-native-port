#include "math.h"
#include "REL/m790dll.h"

HuVecF lbl_1_data_0 = { 0.0f, 0.0f, 0.0f };
s32 lbl_1_data_C = 1;
MGSEQ_PARAM lbl_1_data_10 = { 300, 0, fn_1_230, fn_1_264, fn_1_3AC, fn_1_424, fn_1_49C, fn_1_598, fn_1_704, fn_1_770, fn_1_7DC };
u32 lbl_1_data_38[12][13] = {
    { MP7_DATANUM(0x00B00000), MP7_DATANUM(0x00B00001), MP7_DATANUM(0x00B00002), MP7_DATANUM(0x00B0001F), MP7_DATANUM(0x00AA0063), MP7_DATANUM(0x00AA0064), MP7_DATANUM(0x00AA0065), MP7_DATANUM(0x00AA0028), MP7_DATANUM(0x00AA0029), MP7_DATANUM(0x00AA002A), MP7_DATANUM(0x00B00022), MP7_DATANUM(0x00AA005C), MP7_DATANUM(0x00B00003) },
    { MP7_DATANUM(0x004F0000), MP7_DATANUM(0x004F0001), MP7_DATANUM(0x004F0002), MP7_DATANUM(0x004F001F), MP7_DATANUM(0x00490063), MP7_DATANUM(0x00490064), MP7_DATANUM(0x00490065), MP7_DATANUM(0x00490028), MP7_DATANUM(0x00490029), MP7_DATANUM(0x0049002A), MP7_DATANUM(0x004F0022), MP7_DATANUM(0x0049005C), MP7_DATANUM(0x004F0003) },
    { MP7_DATANUM(0x00E10000), MP7_DATANUM(0x00E10001), MP7_DATANUM(0x00E10002), MP7_DATANUM(0x00E1001F), MP7_DATANUM(0x00DB0063), MP7_DATANUM(0x00DB0064), MP7_DATANUM(0x00DB0065), MP7_DATANUM(0x00DB0028), MP7_DATANUM(0x00DB0029), MP7_DATANUM(0x00DB002A), MP7_DATANUM(0x00E10022), MP7_DATANUM(0x00DB005C), MP7_DATANUM(0x00E10003) },
    { MP7_DATANUM(0x010D0000), MP7_DATANUM(0x010D0001), MP7_DATANUM(0x010D0002), MP7_DATANUM(0x010D001F), MP7_DATANUM(0x01070063), MP7_DATANUM(0x01070064), MP7_DATANUM(0x01070065), MP7_DATANUM(0x01070028), MP7_DATANUM(0x01070029), MP7_DATANUM(0x0107002A), MP7_DATANUM(0x010D0022), MP7_DATANUM(0x0107005C), MP7_DATANUM(0x010D0003) },
    { MP7_DATANUM(0x01050000), MP7_DATANUM(0x01050001), MP7_DATANUM(0x01050002), MP7_DATANUM(0x0105001F), MP7_DATANUM(0x00FF0063), MP7_DATANUM(0x00FF0064), MP7_DATANUM(0x00FF0065), MP7_DATANUM(0x00FF0028), MP7_DATANUM(0x00FF0029), MP7_DATANUM(0x00FF002A), MP7_DATANUM(0x01050022), MP7_DATANUM(0x00FF005C), MP7_DATANUM(0x01050003) },
    { MP7_DATANUM(0x00240000), MP7_DATANUM(0x00240001), MP7_DATANUM(0x00240002), MP7_DATANUM(0x0024001F), MP7_DATANUM(0x001E0063), MP7_DATANUM(0x001E0064), MP7_DATANUM(0x001E0065), MP7_DATANUM(0x001E0028), MP7_DATANUM(0x001E0029), MP7_DATANUM(0x001E002A), MP7_DATANUM(0x00240022), MP7_DATANUM(0x001E005C), MP7_DATANUM(0x00240003) },
    { MP7_DATANUM(0x00FE0000), MP7_DATANUM(0x00FE0001), MP7_DATANUM(0x00FE0002), MP7_DATANUM(0x00FE001F), MP7_DATANUM(0x00F80063), MP7_DATANUM(0x00F80064), MP7_DATANUM(0x00F80065), MP7_DATANUM(0x00F80028), MP7_DATANUM(0x00F80029), MP7_DATANUM(0x00F8002A), MP7_DATANUM(0x00FE0022), MP7_DATANUM(0x00F8005C), MP7_DATANUM(0x00FE0003) },
    { MP7_DATANUM(0x00480000), MP7_DATANUM(0x00480001), MP7_DATANUM(0x00480002), MP7_DATANUM(0x0048001F), MP7_DATANUM(0x00420063), MP7_DATANUM(0x00420064), MP7_DATANUM(0x00420065), MP7_DATANUM(0x00420028), MP7_DATANUM(0x00420029), MP7_DATANUM(0x0042002A), MP7_DATANUM(0x00480022), MP7_DATANUM(0x0042005C), MP7_DATANUM(0x00480003) },
    { MP7_DATANUM(0x00EE0000), MP7_DATANUM(0x00EE0001), MP7_DATANUM(0x00EE0002), MP7_DATANUM(0x00EE001F), MP7_DATANUM(0x00E80063), MP7_DATANUM(0x00E80064), MP7_DATANUM(0x00E80065), MP7_DATANUM(0x00E80028), MP7_DATANUM(0x00E80029), MP7_DATANUM(0x00E8002A), MP7_DATANUM(0x00EE0022), MP7_DATANUM(0x00E8005C), MP7_DATANUM(0x00EE0003) },
    { MP7_DATANUM(0x00410000), MP7_DATANUM(0x00410001), MP7_DATANUM(0x00410002), MP7_DATANUM(0x0041001F), MP7_DATANUM(0x003B0063), MP7_DATANUM(0x003B0064), MP7_DATANUM(0x003B0065), MP7_DATANUM(0x003B0028), MP7_DATANUM(0x003B0029), MP7_DATANUM(0x003B002A), MP7_DATANUM(0x00410022), MP7_DATANUM(0x003B005C), MP7_DATANUM(0x00410003) },
    { MP7_DATANUM(0x001D0000), MP7_DATANUM(0x001D0001), MP7_DATANUM(0x001D0002), MP7_DATANUM(0x001D001F), MP7_DATANUM(0x00170063), MP7_DATANUM(0x00170064), MP7_DATANUM(0x00170065), MP7_DATANUM(0x00170028), MP7_DATANUM(0x00170029), MP7_DATANUM(0x0017002A), MP7_DATANUM(0x001D0022), MP7_DATANUM(0x0017005C), MP7_DATANUM(0x001D0003) },
    { MP7_DATANUM(0x003A0000), MP7_DATANUM(0x003A0001), MP7_DATANUM(0x003A0002), MP7_DATANUM(0x003A001F), MP7_DATANUM(0x00340063), MP7_DATANUM(0x00340064), MP7_DATANUM(0x00340065), MP7_DATANUM(0x00340028), MP7_DATANUM(0x00340029), MP7_DATANUM(0x0034002A), MP7_DATANUM(0x003A0022), MP7_DATANUM(0x0034005C), MP7_DATANUM(0x003A0003) },
};
M790_MOTDATA lbl_1_data_2A8[1] = { { MP7_DATANUM(0x00A80017), 0x40000001 } };
M790_MOTDATA lbl_1_data_2B0[4] = { { MP7_DATANUM(0x00A8001A), 0x40000001 }, { MP7_DATANUM(0x00A8001B), 0x40000001 }, { MP7_DATANUM(0x00A8001C), 0x00000000 }, { MP7_DATANUM(0x00A8001D), 0x40000001 } };
M790_COMFUNC lbl_1_data_2D0[4] = { fn_1_A480, fn_1_A658, fn_1_A818, fn_1_A9D8 };
char lbl_1_data_2E0[] = "g1";
char lbl_1_data_2E3[] = "g2";
char lbl_1_data_2E6[] = "g3";
char lbl_1_data_2E9[] = "g4";
char lbl_1_data_2EC[] = "g5";
char lbl_1_data_2EF[] = "g6";
char lbl_1_data_2F2[] = "g7";
char lbl_1_data_2F5[] = "g8";
char lbl_1_data_2F8[] = "g9";
char lbl_1_data_2FB[] = "g10";
char lbl_1_data_2FF[] = "g11";
char lbl_1_data_303[] = "g12";
char lbl_1_data_307[] = "g13";
char lbl_1_data_30B[] = "g14";
char lbl_1_data_30F[] = "g15";
char lbl_1_data_313[] = "g16";
char lbl_1_data_317[] = "g17";
char lbl_1_data_31B[] = "g18";
char lbl_1_data_31F[] = "g19";
char lbl_1_data_323[] = "g20";
char lbl_1_data_327[] = "g21";
char lbl_1_data_32B[] = "g22";
char lbl_1_data_32F[] = "g23";
char lbl_1_data_333[] = "g24";
char lbl_1_data_337[] = "g25";
char lbl_1_data_33B[] = "g26";
char lbl_1_data_33F[] = "g27";
char lbl_1_data_343[] = "g28";
char lbl_1_data_347[] = "g29";
char lbl_1_data_34B[] = "g30";
char lbl_1_data_34F[] = "g31";
char lbl_1_data_353[] = "g32";
char lbl_1_data_357[] = "g33";
char lbl_1_data_35B[] = "g34";
char lbl_1_data_35F[] = "g35";
char lbl_1_data_363[] = "g36";
char lbl_1_data_367[] = "g37";
char lbl_1_data_36B[] = "g38";
char lbl_1_data_36F[] = "g39";
char lbl_1_data_373[] = "g40";
char lbl_1_data_377[] = "g41";
char lbl_1_data_37B[] = "g42";
char lbl_1_data_37F[] = "g43";
char lbl_1_data_383[] = "g44";
char lbl_1_data_387[] = "g45";
char lbl_1_data_38B[] = "g46";
char lbl_1_data_38F[] = "g47";
char lbl_1_data_393[] = "g48";
char lbl_1_data_397[] = "g49";
char lbl_1_data_39B[] = "g50";
char lbl_1_data_39F[] = "g51";
M790_GOAL lbl_1_data_3A4[51] = {
    { lbl_1_data_2E0, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2E3, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2E6, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2E9, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2EC, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2EF, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2F2, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2F5, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2F8, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2FB, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_2FF, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_303, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_307, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_30B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_30F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_313, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_317, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_31B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_31F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_323, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_327, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_32B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_32F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_333, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_337, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_33B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_33F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_343, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_347, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_34B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_34F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_353, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_357, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_35B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_35F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_363, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_367, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_36B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_36F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_373, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_377, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_37B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_37F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_383, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_387, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_38B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_38F, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_393, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_397, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_39B, { 0.0f, 0.0f, 0.0f } },
    { lbl_1_data_39F, { 0.0f, 0.0f, 0.0f } },
};

OMOBJ *lbl_1_bss_0;
OMOBJ *lbl_1_bss_4;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_18;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
M790_WORK *lbl_1_bss_28;


void ObjectSetup(void)
{
    s32 type;

    frandom(0);
    type = frandmod(3);
    switch (type) {
        case 0:
            lbl_1_data_C = 1;
            lbl_1_bss_1C = 0;
            lbl_1_bss_20 = 0;
            break;
        case 1:
            lbl_1_data_C = 0;
            lbl_1_bss_1C = 1;
            lbl_1_bss_20 = 0;
            break;
        case 2:
            lbl_1_data_C = 0;
            lbl_1_bss_1C = 0;
            lbl_1_bss_20 = 1;
            break;
    }
    lbl_1_bss_28 = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_WORK), HU_MEMNUM_OVL);
    memset(lbl_1_bss_28, 0, sizeof(M790_WORK));
    lbl_1_bss_28->unk98 = 0;
    lbl_1_bss_28->unk8 = 1;
    lbl_1_bss_28->objman = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_28->objman);
    ColMapClear();
    MgSeqCreate(&lbl_1_data_10);
}
void fn_1_230(s16 mode, s16 frameNo)
{
    OSReport("---------------M790_MINIGAMEDLLSTART--------------------\n");
    fn_1_A24();
    MgSeqModeNext();
}

void fn_1_264(s16 mode, s16 frameNo)
{
    s32 i = 0;
    M790_CAM *cam;

    if (frameNo == 0) {
        MgSeqModeChangeOff();
    }
    if (!WipeCheckEnd()) {
        if (!lbl_1_bss_28->time) {
            HuAudFXPlay(0x7E6);
        }
        if (60.0f == lbl_1_bss_28->time) {
            for (i = 0; i < 4; i++) {
                cam = lbl_1_bss_28->cam[i];
                cam->func = fn_1_124C;
            }
        }
        if (lbl_1_bss_28->time >= 570.0f) {
            MgSeqModeNext();
            lbl_1_bss_28->time = 0.0f;
        }
        lbl_1_bss_28->time += 1.0f;
    }
}

void fn_1_3AC(s16 mode, s16 frameNo)
{
    if (31.0f == frameNo) {
        lbl_1_bss_28->streamNo = HuAudBGMPlay(0x3C);
    }
}

void fn_1_424(s16 mode, s16 frameNo)
{
    s32 i = 0;
    M790_PL *pl;

    if (frameNo == 0) {
        for (i = 0; i < 8; i++) {
            pl = lbl_1_bss_28->pl[i];
            if (pl && pl->active) {
                pl->func = fn_1_3F18;
            }
        }
    }
}

void fn_1_49C(s16 mode, s16 frameNo)
{
    M790_PL *pl;
    s32 i = 0;

    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_28->streamNo, 1000);
        lbl_1_bss_28->streamNo = 0;
    }
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl) {
            if (pl->ground && (*pl->ground & 1)) {
                pl->unk20 = 0;
            }
            if (pl->func == fn_1_3F18) {
                pl->unk54 = 0.0f;
                pl->unk58 = 0.0f;
            }
        }
    }
}

void fn_1_598(s16 mode, s16 frameNo)
{
    M790_PL *pl;
    s32 i = 0;
    s32 done = 0;

    if (frameNo == 0) {
        MgSeqModeChangeOff();
    }
    if (60.0f == frameNo) {
        for (i = 0; i < 8; i++) {
            pl = lbl_1_bss_28->pl[i];
            if (pl && pl->func == fn_1_8B38) {
                done = 0;
                break;
            }
            done = 1;
        }
        if (done) {
            MgSeqDrawSet();
            MgSeqModeNext();
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl) {
            pl->unk20 = 0;
            if (pl->func == fn_1_3F18) {
                pl->unk54 = 0.0f;
                pl->unk58 = 0.0f;
            }
        }
    }
}

void fn_1_704(s16 mode, s16 frameNo)
{
    s32 i = 0;
    M790_PL *pl;
    s32 num = 0;

    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl) {
            pl->unk20 = 0;
            num++;
        }
    }
}

void fn_1_770(s16 mode, s16 frameNo)
{
    s32 i = 0;
    M790_PL *pl;
    s32 num = 0;

    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl) {
            pl->unk20 = 0;
            num++;
        }
    }
}

void fn_1_7DC(s16 mode, s16 frameNo)
{
    s32 i = 0;

    OSReport("---------------M790_MINIGAMEDLLFINISH--------------------\n");
    ColMapKill();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    if (lbl_1_bss_28->map) {
        HuMemDirectFree(lbl_1_bss_28->map);
        lbl_1_bss_28->map = NULL;
    }
    if (lbl_1_bss_28->col) {
        HuMemDirectFree(lbl_1_bss_28->col);
        lbl_1_bss_28->col = NULL;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_28->jugem[i]) {
            HuMemDirectFree(lbl_1_bss_28->jugem[i]);
            lbl_1_bss_28->jugem[i] = NULL;
        }
    }
    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_28->pl[i]) {
            HuMemDirectFree(lbl_1_bss_28->pl[i]);
            lbl_1_bss_28->pl[i] = NULL;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_28->cam[i]) {
            HuMemDirectFree(lbl_1_bss_28->cam[i]);
            lbl_1_bss_28->cam[i] = NULL;
        }
    }
    if (lbl_1_bss_28) {
        HuMemDirectFree(lbl_1_bss_28);
        lbl_1_bss_28 = NULL;
    }
    omOvlReturnEx(1, 1);
}

void fn_1_A24(void)
{
    fn_1_A68();
    fn_1_22BC();
    fn_1_2380();
    fn_1_279C();
    fn_1_39A0();
    fn_1_CF28();
    fn_1_AB88();
    fn_1_B864();
    fn_1_2FB4();
    fn_1_BD74();
}

void fn_1_A68(void)
{
    s32 ofsX = 16;
    s32 ofsY = 40;
    s32 i = 0;
    M790_CAM *cam;
    OMOBJ *obj;
    float w = 320.0f + ofsX;
    float h = 240.0f + ofsY;
    float x = 640.0f - w;
    float y = 480.0f - h;
    float vx;
    float vw;
    float vy;
    float vh;
    float sumX;
    float sumY;

    sumX = x + w;
    sumY = y + h;
    OSReport("---------------CAMERAINIT--------------------\n");
    obj = omAddObjEx(lbl_1_bss_28->objman, 0x105, 0, 0, 4, fn_1_11A4);
    lbl_1_bss_0 = obj;
    for (i = 0; i < 4; i++) {
        cam = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_CAM), HU_MEMNUM_OVL);
        lbl_1_bss_28->cam[i] = cam;
        memset(cam, 0, sizeof(M790_CAM));
        cam->bit = 1 << i;
        switch (i) {
            case 0:
                cam->vx = 0.0f;
                cam->vy = 0.0f;
                cam->vw = 319.0f;
                cam->vh = 239.0f;
                break;
            case 1:
                cam->vx = 321.0f;
                cam->vy = 0.0f;
                cam->vw = 319.0f;
                cam->vh = 239.0f;
                break;
            case 2:
                cam->vx = 0.0f;
                cam->vy = 241.0f;
                cam->vw = 319.0f;
                cam->vh = 239.0f;
                break;
            case 3:
                cam->vx = 321.0f;
                cam->vy = 241.0f;
                cam->vw = 319.0f;
                cam->vh = 239.0f;
                break;
        }
        cam->fov = 45.0f;
        cam->pos.x = 5600.0f;
        cam->pos.y = 1200.0f;
        cam->pos.z = 1500.0f;
        cam->unk48.x = 0.0f;
        cam->unk48.y = 1200.0f;
        cam->unk48.z = 1500.0f;
        cam->up.x = 0.0f;
        cam->up.y = 1.0f;
        cam->up.z = 0.0f;
        cam->target.x = 5600.0f;
        cam->target.y = 0.0f;
        cam->target.z = 0.0f;
        cam->func = NULL;
        Hu3DCameraCreate(cam->bit);
        fn_1_2248(cam->bit, &cam->pos, &cam->up, &cam->target);
        Hu3DCameraPerspectiveSet(cam->bit, 20.0f, 1.0f, 10000.0f, 1.2f);
        Hu3DCameraScissorSet(cam->bit, cam->vx, cam->vy, cam->vw, cam->vh);
        vx = (i % 2 == 0) ? 0.0f : x;
        cam->vx = vx;
        vw = (i % 2 == 0) ? w : w;
        cam->vw = vw;
        vy = (i < 2) ? 0.0f : y;
        cam->vy = vy;
        vh = (i < 2) ? h : h;
        cam->vh = vh;
        Hu3DCameraViewportSet(cam->bit, cam->vx, cam->vy, cam->vw, cam->vh, 0.1f, 1.0f);
    }
}

void fn_1_FC4(OMOBJ *obj)
{
    s32 i = 0;
    M790_CAM *cam;

    for (i = 0; i < 4; i++) {
        cam = lbl_1_bss_28->cam[i];
        if (HuPadBtn[0] & PAD_BUTTON_RIGHT) {
            lbl_1_data_0.x += 10.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_LEFT) {
            lbl_1_data_0.x -= 10.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_UP) {
            lbl_1_data_0.y += 10.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_DOWN) {
            lbl_1_data_0.y -= 10.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_Y) {
            lbl_1_data_0.z += 20.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_X) {
            lbl_1_data_0.z -= 20.0f;
        }
        fontcolor = 15;
        fn_1_2248(cam->bit, &cam->pos, &cam->up, &cam->target);
    }
}

void fn_1_11A4(OMOBJ *obj)
{
    s32 i = 0;
    M790_CAM *cam;
    M790_CAMFUNC func;

    for (i = 0; i < 4; i++) {
        cam = lbl_1_bss_28->cam[i];
        if (cam && cam->func) {
            func = cam->func;
            if (func) {
                func(i);
            }
        }
        fn_1_2248(cam->bit, &cam->pos, &cam->up, &cam->target);
    }
}

void fn_1_124C(s32 no)
{
    s32 i = 0;
    M790_CAM *cam;
    M790_ITEM *item;
    float s;

    cam = lbl_1_bss_28->cam[no];
    switch (cam->mode) {
        case 0:
            s = sin(M_PI * (0.75f * cam->time) / 180.0);
            cam->pos.x = 5600.0f - 2800.0f * s;
            cam->pos.z = 1500.0f - 300.0f * s;
            cam->target.x = cam->pos.x;
            cam->target.z = -300.0f * s;
            if (cam->time >= 120.0f) {
                cam->time = 0.0f;
                cam->mode++;
            }
            break;
        case 1:
            if (cam->time > 90.0f) {
                cam->time = 0.0f;
                cam->mode++;
            }
            break;
        case 2:
            s = sin(M_PI * (0.75f * cam->time) / 180.0);
            cam->pos.x = 2800.0f - 2970.0f * s;
            cam->pos.z = 1200.0f + 300.0f * s;
            cam->target.x = cam->pos.x;
            cam->target.z = -300.0f + 300.0f * s;
            if (cam->time >= 120.0f) {
                cam->time = 0.0f;
                cam->mode = 0;
                cam->func = fn_1_1538;
                for (i = 0; i < 4; i++) {
                    item = lbl_1_bss_28->item[i];
                    if (item) {
                        item->func = fn_1_BB4C;
                    }
                }
            }
            break;
    }
    cam->time += 1.0f;
}

void fn_1_1538(s32 no)
{
    M790_CAM *cam = lbl_1_bss_28->cam[no];
    M790_PL *pl;
    s32 i;

    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl && no == pl->camNo && pl->active) {
            cam->pos.x = pl->pos.x + lbl_1_data_0.x;
            cam->pos.z = 1500.0f + pl->pos.z + lbl_1_data_0.z;
            cam->target.x = pl->pos.x;
            cam->target.z = pl->pos.z;
            if (pl->ground && (*pl->ground & 1)) {
                cam->pos.y = 1200.0f + pl->pos.y - 10.0f + lbl_1_data_0.y;
                cam->target.y = pl->pos.y - 10.0f;
            }
        }
    }
}

void fn_1_1680(s32 no)
{
    s32 i = 0;
    M790_CAM *cam = lbl_1_bss_28->cam[no];
    M790_PL *pl;

    switch (cam->mode) {
        case 0:
            if (cam->time > 90.0f) {
                for (i = 0; i < 8; i++) {
                    pl = lbl_1_bss_28->pl[i];
                    if (no == pl->camNo && pl->active) {
                        cam->vel.x = (lbl_1_data_3A4[pl->goalNo].pos.x - cam->target.x) / 30.0f;
                        cam->vel.y = (lbl_1_data_3A4[pl->goalNo].pos.y - 100.0f - cam->target.y) / 30.0f;
                        cam->vel.z = (lbl_1_data_3A4[pl->goalNo].pos.z - cam->target.z) / 30.0f;
                        cam->time = 0.0f;
                        cam->mode++;
                    }
                }
            }
            break;
        case 1:
            cam->pos.x += cam->vel.x;
            cam->pos.y += cam->vel.y;
            cam->pos.z += cam->vel.z;
            cam->target.x += cam->vel.x;
            cam->target.y += cam->vel.y;
            cam->target.z += cam->vel.z;
            if (cam->time > 29.0f) {
                cam->mode++;
            }
            break;
        case 2:
            for (i = 0; i < 8; i++) {
                pl = lbl_1_bss_28->pl[i];
                if (no == pl->camNo && pl->active && pl->func == fn_1_3F18) {
                    cam->func = fn_1_1538;
                    cam->mode = 0;
                    cam->time = 0.0f;
                }
            }
            break;
    }
    cam->time += 1.0f;
}

void fn_1_192C(s32 no)
{
    HuVecF from = { 0.0f, 0.0f, 0.0f };
    HuVecF to = { 0.0f, 0.0f, 0.0f };
    M790_CAM *cam;
    M790_PL *pl;
    s32 i = 0;
    s32 found = -1;

    cam = lbl_1_bss_28->cam[no];
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (no == pl->camNo && pl->active) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        switch (cam->mode) {
            case 0:
                from.x = pl->pos.x;
                from.y = pl->pos.y;
                from.z = pl->pos.z;
                to.x = lbl_1_bss_28->pl[pl->partner]->pos.x;
                to.y = lbl_1_bss_28->pl[pl->partner]->pos.y;
                to.z = lbl_1_bss_28->pl[pl->partner]->pos.z;
                cam->vel.x = (to.x - from.x) / 60.0f;
                cam->vel.y = (to.y - from.y) / 60.0f;
                cam->vel.z = (to.z - from.z) / 60.0f;
                cam->time = 0.0f;
                cam->mode++;
                break;
            case 1:
                cam->pos.x += cam->vel.x;
                cam->pos.y += cam->vel.y;
                cam->pos.z += cam->vel.z;
                cam->target.x += cam->vel.x;
                cam->target.y += cam->vel.y;
                cam->target.z += cam->vel.z;
                if (pl->side == 0) {
                    if (cam->pos.x > lbl_1_bss_28->pl[pl->partner]->pos.x) {
                        cam->pos.x = lbl_1_bss_28->pl[pl->partner]->pos.x;
                    }
                }
                else if (cam->pos.x < lbl_1_bss_28->pl[pl->partner]->pos.x) {
                    cam->pos.x = lbl_1_bss_28->pl[pl->partner]->pos.x;
                }
                if (cam->time > 59.0f) {
                    cam->mode++;
                }
                break;
            case 2:
                cam->pos.x = lbl_1_bss_28->pl[pl->partner]->pos.x + lbl_1_data_0.x;
                cam->pos.y = 1200.0f + lbl_1_bss_28->pl[pl->partner]->pos.y - 10.0f + lbl_1_data_0.y;
                cam->pos.z = 1500.0f + lbl_1_bss_28->pl[pl->partner]->pos.z + lbl_1_data_0.z;
                cam->target.x = lbl_1_bss_28->pl[pl->partner]->pos.x;
                cam->target.y = lbl_1_bss_28->pl[pl->partner]->pos.y - 10.0f;
                cam->target.z = lbl_1_bss_28->pl[pl->partner]->pos.z;
                cam->time = 0.0f;
                break;
        }
        cam->time += 1.0f;
    }
}

void fn_1_1DE0(s32 no)
{
    M790_CAM *cam = lbl_1_bss_28->cam[no];

    cam->pos.x = -170.0f;
    cam->pos.y = 1200.0f;
    cam->pos.z = 1350.0f;
    cam->target.x = -170.0f;
    cam->target.y = 0.0f;
    cam->target.z = -150.0f;
    cam->up.x = 0.0f;
    cam->up.y = 1.0f;
    cam->up.z = 1.0f;
    cam->unk48.x = 0.0f;
    cam->unk48.y = 0.0f;
    cam->unk48.z = 0.0f;
    cam->func = NULL;
    cam->fov = 45.0f;
    cam->vx = 0.0f;
    cam->vy = 0.0f;
    cam->vw = 640.0f;
    cam->vh = 480.0f;
    fn_1_2248(cam->bit, &cam->pos, &cam->up, &cam->target);
    Hu3DCameraPerspectiveSet(cam->bit, 20.0f, 1.0f, 10000.0f, cam->vw / cam->vh);
    Hu3DCameraViewportSet(cam->bit, cam->vx, cam->vy, cam->vw, cam->vh, 0.1f, 1.0f);
    Hu3DCameraScissorSet(cam->bit, cam->vx, cam->vy, cam->vw, cam->vh);
}

void fn_1_2014(s32 no)
{
    M790_CAM *cam = lbl_1_bss_28->cam[no];

    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->target.x = 0.0f;
    cam->target.y = 0.0f;
    cam->target.z = 0.0f;
    cam->up.x = 0.0f;
    cam->up.y = 0.0f;
    cam->up.z = 0.0f;
    cam->unk48.x = 0.0f;
    cam->unk48.y = 0.0f;
    cam->unk48.z = 0.0f;
    cam->func = NULL;
    cam->fov = 0.0f;
    cam->vx = 0.0f;
    cam->vy = 0.0f;
    cam->vw = 0.0f;
    cam->vh = 0.0f;
    fn_1_2248(cam->bit, &cam->pos, &cam->up, &cam->target);
    Hu3DCameraPerspectiveSet(cam->bit, 20.0f, 1.0f, 10000.0f, cam->vw / cam->vh);
    Hu3DCameraViewportSet(cam->bit, cam->vx, cam->vy, cam->vw, cam->vh, 0.1f, 1.0f);
    Hu3DCameraScissorSet(cam->bit, cam->vx, cam->vy, cam->vw, cam->vh);
}

void fn_1_2248(s32 bit, HuVecF *pos, HuVecF *up, HuVecF *target)
{
    Hu3DCameraPosSet(bit, pos->x, pos->y, pos->z, up->x, up->y, up->z, target->x, target->y, target->z);
}

void fn_1_22BC(void)
{
    HuVecF pos = { -2000.0f, 10000.0f, -400.0f };
    HuVecF dir = { -0.4f, -0.8f, -0.8f };
    GXColor col = { 255, 255, 255, 0 };
    HU3D_LIGHTID lightId;

    OSReport("---------------LIGHTINIT--------------------\n");
    lightId = Hu3DGLightCreateV(&pos, &dir, &col);
    Hu3DGLightStaticSet(lightId, 1);
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_2380(void)
{
    s32 i = 0;
    HU3D_MODELID linkMdl = 0;
    M790_MAP *map;

    OSReport("---------------MAPINIT--------------------\n");
    map = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_MAP), HU_MEMNUM_OVL);
    lbl_1_bss_28->map = map;
    memset(map, 0, sizeof(M790_MAP));
    map->mdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000), HU_MEMNUM_OVL, HEAP_MODEL));
    map->mdl[2] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 1, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(map->mdl[1], 0x40000001);
    Hu3DModelAttrSet(map->mdl[2], 0x40000001);
    Hu3DModelLayerSet(map->mdl[1], 1);
    Hu3DModelLayerSet(map->mdl[2], 0);
    Hu3DModelCameraSet(map->mdl[1], 15);
    Hu3DModelCameraSet(map->mdl[2], 15);
    if (lbl_1_data_C) {
        map->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 2, HU_MEMNUM_OVL, HEAP_MODEL));
        map->mdl[8] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 7, HU_MEMNUM_OVL, HEAP_MODEL));
        map->mdl[3] = linkMdl = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 3, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(map->mdl[3], 1);
        Hu3DModelAttrSet(map->mdl[3], 0x4000);
        Hu3DModelAttrSet(map->mdl[3], 0x40000002);
        Hu3DModelLayerSet(map->mdl[3], 1);
    }
    else if (lbl_1_bss_1C) {
        map->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 8, HU_MEMNUM_OVL, HEAP_MODEL));
        map->mdl[8] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 12, HU_MEMNUM_OVL, HEAP_MODEL));
        map->mdl[3] = linkMdl = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 9, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(map->mdl[3], 1);
        Hu3DModelAttrSet(map->mdl[3], 0x4000);
        Hu3DModelAttrSet(map->mdl[3], 0x40000002);
        Hu3DModelLayerSet(map->mdl[3], 1);
    }
    else {
        map->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 13, HU_MEMNUM_OVL, HEAP_MODEL));
        map->mdl[8] = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 17, HU_MEMNUM_OVL, HEAP_MODEL));
        map->mdl[3] = linkMdl = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 14, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(map->mdl[3], 1);
        Hu3DModelAttrSet(map->mdl[3], 0x4000);
        Hu3DModelAttrSet(map->mdl[3], 0x40000002);
        Hu3DModelLayerSet(map->mdl[3], 1);
    }
    for (i = 1; i < 4; i++) {
        (&map->mdl[3])[i] = Hu3DModelLink(linkMdl);
        Hu3DModelAttrSet((&map->mdl[3])[i], 0x4000);
        Hu3DModelAttrSet((&map->mdl[3])[i], 0x40000002);
        Hu3DModelLayerSet((&map->mdl[3])[i], 1);
        Hu3DModelCameraSet((&map->mdl[3])[i], 1 << i);
    }
    Hu3DModelAttrSet(map->mdl[8], 1);
    Hu3DModelAttrSet(map->mdl[0], 0x40000001);
    Hu3DModelLayerSet(map->mdl[0], 1);
    Hu3DModelCameraSet(map->mdl[0], 15);
    fn_1_2D50();
    map->pos.x = 0.0f;
    map->pos.y = 0.0f;
    map->pos.z = 0.0f;
    map->rot.x = 0.0f;
    map->rot.y = 0.0f;
    map->rot.z = 0.0f;
    Hu3DModelPosSet(map->mdl[0], map->pos.x, map->pos.y, map->pos.z);
    Hu3DModelRotSet(map->mdl[0], map->rot.x, map->rot.y, map->rot.z);
}

void fn_1_279C(void)
{
    s32 unused = 0;
    OMOBJ *obj;
    M790_COLWORK *col;

    OSReport("---------------COLLISIONINIT--------------------\n");
    obj = omAddObjEx(lbl_1_bss_28->objman, 0x102, 0, 0, 5, fn_1_29C4);
    lbl_1_bss_4 = obj;
    col = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_COLWORK), HU_MEMNUM_OVL);
    lbl_1_bss_28->col = col;
    memset(col, 0, sizeof(M790_COLWORK));
    obj->data = col;
    if (lbl_1_data_C) {
        col->mdl[0].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 4, HU_MEMNUM_OVL, HEAP_MODEL));
        col->mdl[1].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 6, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else if (lbl_1_bss_20) {
        col->mdl[0].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 15, HU_MEMNUM_OVL, HEAP_MODEL));
        col->mdl[1].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 16, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        col->mdl[0].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 10, HU_MEMNUM_OVL, HEAP_MODEL));
        col->mdl[1].mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80000) + 11, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    col->mdl[0].colNo = 1;
    col->mdl[0].rot.y = 0.0f;
    Hu3DModelAttrSet(col->mdl[0].mdlId, 1);
    Hu3DModelPosSet(col->mdl[0].mdlId, col->mdl[0].pos.x, col->mdl[0].pos.y, col->mdl[0].pos.z);
    Hu3DModelRotSet(col->mdl[0].mdlId, col->mdl[0].rot.x, col->mdl[0].rot.y, col->mdl[0].rot.z);
    col->mdl[1].colNo = 2;
    col->mdl[1].rot.y = 0.0f;
    Hu3DModelAttrSet(col->mdl[1].mdlId, 1);
    Hu3DModelPosSet(col->mdl[1].mdlId, col->mdl[1].pos.x, col->mdl[1].pos.y, col->mdl[1].pos.z);
    Hu3DModelRotSet(col->mdl[1].mdlId, col->mdl[1].rot.x, col->mdl[1].rot.y, col->mdl[1].rot.z);
}

void fn_1_29C4(OMOBJ *obj)
{
    s32 i = 0;
    s32 actorNum = 0;
    s32 mdlNum = 0;
    M790_COLWORK *col = obj->data;
    M790_COLMDL *mdl0 = &col->mdl[0];
    M790_COLMDL *mdl1 = &col->mdl[1];
    M790_COLENT *ent;
    COLBODY *body;
    HU3D_MODELID mdlId[2];

    for (i = 0; i < 8; i++) {
        col->ent[i].actorNo = actorNum++;
        col->ent[i].pos = &lbl_1_bss_28->pl[i]->pos;
        col->ent[i].rot = &lbl_1_bss_28->pl[i]->rot;
    }
    mdlId[0] = mdl0->mdlId;
    mdlId[1] = mdl1->mdlId;
    mdl0->colNo = mdlNum++;
    mdl1->colNo = mdlNum++;
    ColMapInit(mdlId, mdlNum, actorNum);
    for (i = 0; i < 8; i++) {
        body = ColMapActorGetSafe(col->ent[i].actorNo);
        ent = &col->ent[i];
        ent->param.height = 150.0f;
        ent->param.radius = 10.0f;
        ent->param.paramA = body->param.paramA;
        ent->param.paramB = body->param.paramB;
        ent->param.type = body->param.type;
        ent->param.bounce = 0.2f;
        ent->param.attr |= 1;
        ent->param.attr |= 0x1000000;
        ent->param.attr |= 0x200;
        ent->param.mask = 15;
        ent->param.narrowHook = body->param.narrowHook;
        ent->param.narrowHook2 = body->param.narrowHook2;
        ent->param.colCorrectHook = NULL;
        ent->param.user = col;
        ColMapActorParamSet((COLBODY_PARAM *)&ent->param, col->ent[i].actorNo);
        ColMapAttrParamGet(&col->ent[i].attrParam, 1);
        col->ent[i].attrParam.speed = 1.0f;
        col->ent[i].attrParam.yDeviate = 0.0f;
        col->ent[i].attrParam.maxDot = 1.0f;
        ColMapAttrParamSet(&col->ent[i].attrParam, 1);
        col->ent[i].body = ColMapActorGet(i);
        lbl_1_bss_28->pl[i]->ground = &col->ent[i].body->groundAttr;
    }
    ColMapMaskSet(mdl0->colNo, 1);
    ColMapMaskSet(mdl1->colNo, 2);
    obj->objFunc = fn_1_2C70;
}

void fn_1_2C70(OMOBJ *obj)
{
    s32 i = 0;
    M790_COLWORK *col = obj->data;
    M790_PL *pl;

    fn_800821B0();
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        ColMapActorPosSet(col->ent[i].pos, col->ent[i].actorNo);
    }
    ColMapActorExec();
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        ColMapActorPosGet(col->ent[i].pos, col->ent[i].actorNo);
    }
}

void fn_1_2D50(void)
{
    s32 i = 0;
    s32 num;

    if (lbl_1_data_C) {
        num = 50;
    }
    else if (lbl_1_bss_1C) {
        num = 51;
    }
    else {
        num = 51;
    }
    for (i = 0; i < num; i++) {
        Hu3DModelObjPosGet(lbl_1_bss_28->map->mdl[8], lbl_1_data_3A4[i].name, &lbl_1_data_3A4[i].pos);
        lbl_1_data_3A4[i].pos.y += 100.0f;
    }
}

void fn_1_2E38(M790_PL *pl)
{
    s32 unused = 0;
    HuVecF pos = { -500.0f, 2000.0f, 500.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { -500.0f, 0.0f, -100.0f };

    Hu3DShadowMultiCreate(30.0f, 20.0f, 3000.0f, pl->camBit);
    Hu3DShadowMultiTPLvlSet(0.4f, pl->camBit);
    Hu3DShadowMultiPosSet(&pos, &up, &target, pl->camBit);
    Hu3DModelShadowSet(pl->mdlId);
    Hu3DModelShadowSet(lbl_1_bss_28->pl[pl->partner]->mdlId);
    Hu3DModelShadowSet(lbl_1_bss_28->item[pl->camNo]->mdlId);
    Hu3DModelShadowSet(lbl_1_bss_28->throwB[pl->camNo]->mdlId);
    Hu3DModelShadowMapSet(lbl_1_bss_28->map->mdl[1]);
}

void fn_1_2FB4(void)
{
    s32 i = 0;
    OMOBJ *obj;
    M790_PL *pl;
    M790_ITEM *item;
    M790_THROW *thr;

    OSReport("---------------SHADOWINIT--------------------\n");
    obj = omAddObjEx(lbl_1_bss_28->objman, 0x103, 0, 0, 1, NULL);
    lbl_1_bss_C = obj;
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl) {
            pl->shadowMdl = Hu3DHookFuncCreate(fn_1_31C8);
            Hu3DModelCameraSet(pl->shadowMdl, pl->camBit);
            Hu3DModelLayerSet(pl->shadowMdl, 2);
            Hu3DModelAttrSet(pl->shadowMdl, 0x4000);
        }
    }
    for (i = 0; i < 4; i++) {
        item = lbl_1_bss_28->item[i];
        if (item) {
            item->shadowMdl = Hu3DHookFuncCreate(fn_1_31C8);
            Hu3DModelCameraSet(item->shadowMdl, item->camBit);
            Hu3DModelLayerSet(item->shadowMdl, 2);
            Hu3DModelAttrSet(item->shadowMdl, 0x4000);
        }
    }
    for (i = 0; i < 4; i++) {
        thr = lbl_1_bss_28->throwA[i];
        if (thr) {
            thr->shadowMdl = Hu3DHookFuncCreate(fn_1_31C8);
            Hu3DModelCameraSet(thr->shadowMdl, thr->camBit);
            Hu3DModelLayerSet(thr->shadowMdl, 2);
            Hu3DModelAttrSet(thr->shadowMdl, 0x4000);
        }
        thr = lbl_1_bss_28->throwB[i];
        if (thr) {
            thr->shadowMdl = Hu3DHookFuncCreate(fn_1_31C8);
            Hu3DModelCameraSet(thr->shadowMdl, thr->camBit);
            Hu3DModelLayerSet(thr->shadowMdl, 2);
            Hu3DModelAttrSet(thr->shadowMdl, 0x4000);
        }
    }
}

static const u8 lbl_1_rodata_140[0x40] ATTRIBUTE_ALIGN(32) = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x20, 0x00, 0x37, 0x37, 0x00, 0x20, 0x40, 0x00, 0x00, 0x37, 0x00, 0xE0, 0x20, 0x00, 0xC9, 0x00, 0x00, 0xC0, 0xE0, 0x00, 0xC9, 0xC9, 0x00, 0xE0, 0xC0, 0x00, 0x00, 0xC9, 0x00, 0x20, 0xE0, 0x00, 0x37, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const u8 lbl_1_rodata_180[0x20] ATTRIBUTE_ALIGN(32) = { 0x00, 0x0B, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const u8 lbl_1_rodata_1A0[0x20] ATTRIBUTE_ALIGN(32) = { 0xA0, 0x00, 0x0E, 0x00, 0x00, 0x01, 0x01, 0x02, 0x01, 0x03, 0x01, 0x04, 0x01, 0x05, 0x01, 0x06, 0x01, 0x07, 0x01, 0x08, 0x01, 0x09, 0x01, 0x0A, 0x01, 0x0B, 0x01, 0x0C, 0x01, 0x01, 0x01, 0x00 };

void fn_1_31C8(HU3D_MODEL *modelP, Mtx *mtx)
{
    s32 mdlNo = 0;
    s32 i = 0;
    s32 draw = 0;
    s32 big = 0;
    HuVecF *posP = NULL;
    GXColor col = { 0, 0, 0, 255 };
    GXColor col2;
    HuVecF pos;
    HuVecF end;
    Mtx m;

    if (lbl_1_bss_28->unk8 == 0) {
        return;
    }
    while (modelP != &Hu3DData[mdlNo]) {
        mdlNo++;
    }
    if (posP == NULL) {
        for (i = 0; i < 8; i++) {
            if (mdlNo == lbl_1_bss_28->pl[i]->shadowMdl) {
                pos.x = lbl_1_bss_28->pl[i]->pos.x;
                pos.y = lbl_1_bss_28->pl[i]->pos.y - 7.0f;
                pos.z = lbl_1_bss_28->pl[i]->pos.z;
                posP = &pos;
                if (lbl_1_bss_28->pl[i]->ground && (*lbl_1_bss_28->pl[i]->ground & 1)) {
                    draw = 1;
                }
                big = 1;
            }
        }
    }
    if (posP == NULL) {
        for (i = 0; i < 4; i++) {
            if (mdlNo == lbl_1_bss_28->item[i]->shadowMdl) {
                pos.x = lbl_1_bss_28->item[i]->pos.x;
                pos.y = 1.0f + lbl_1_bss_28->item[i]->pos.y;
                pos.z = lbl_1_bss_28->item[i]->pos.z;
                posP = &pos;
                draw = 1;
            }
        }
    }
    if (posP == NULL) {
        for (i = 0; i < 4; i++) {
            if (mdlNo == lbl_1_bss_28->throwA[i]->shadowMdl) {
                pos.x = end.x = lbl_1_bss_28->throwA[i]->pos.x;
                pos.y = end.y = lbl_1_bss_28->throwA[i]->pos.y;
                pos.z = end.z = lbl_1_bss_28->throwA[i]->pos.z;
                posP = &pos;
                draw = 1;
                if (0.0f == pos.x && 0.0f == pos.y && 0.0f == pos.z) {
                    draw = 0;
                    break;
                }
                end.y -= 500.0f;
                if (!ColMapPolyGet(&lbl_1_bss_28->throwA[i]->pos, &end, 1, posP, NULL, NULL, NULL, NULL)) {
                    return;
                }
                posP->y += 1.0f;
            }
        }
    }
    if (posP == NULL) {
        for (i = 0; i < 4; i++) {
            if (mdlNo == lbl_1_bss_28->throwB[i]->shadowMdl) {
                pos.x = end.x = lbl_1_bss_28->throwB[i]->pos.x;
                pos.y = end.y = lbl_1_bss_28->throwB[i]->pos.y;
                pos.z = end.z = lbl_1_bss_28->throwB[i]->pos.z;
                posP = &pos;
                draw = 1;
                if (0.0f == pos.x && 0.0f == pos.y && 0.0f == pos.z) {
                    draw = 0;
                    break;
                }
                end.y -= 500.0f;
                if (!ColMapPolyGet(&lbl_1_bss_28->throwB[i]->pos, &end, 1, posP, NULL, NULL, NULL, NULL)) {
                    return;
                }
                posP->y += 1.0f;
            }
        }
    }
    if (big) {
        MTXScale(m, 48.0f, 0.0f, 48.0f);
    }
    else {
        MTXScale(m, 40.0f, 0.0f, 40.0f);
    }
    MTXTransApply(m, m, posP->x, posP->y, posP->z);
    MTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    col2 = col;
    GXSetTevColor(GX_TEVREG0, col2);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX8);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S8, 6);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA4, 0);
    GXSetArray(GX_VA_POS, (void *)lbl_1_rodata_140, 3);
    GXSetArray(GX_VA_CLR0, (void *)lbl_1_rodata_180, 2);
    if (draw) {
        GXCallDisplayList((void *)lbl_1_rodata_1A0, 0x20);
    }
}

void fn_1_39A0(void)
{
    s32 i = 0;
    s32 j = 0;
    HuVecF unusedPos = { 0.0f, 210.0f, 0.0f };
    float unusedF = 0.0f;
    OMOBJ *obj;
    M790_PL *pl;
    M790_PL *other;

    OSReport("---------------PLAYERINIT--------------------\n");
    obj = omAddObjEx(lbl_1_bss_28->objman, 0x100, 0, 0, 0, fn_1_5380);
    lbl_1_bss_8 = obj;
    for (i = 0; i < 8; i++) {
        lbl_1_bss_28->pl[i] = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_PL), HU_MEMNUM_OVL);
        pl = lbl_1_bss_28->pl[i];
        memset(pl, 0, sizeof(M790_PL));
        pl->unkAC = fn_1_C1DC(i);
        pl->mark = fn_1_BDA0(i);
        pl->no = i;
        pl->charNo = GwPlayerConf[pl->no].charNo;
        pl->padNo = GwPlayerConf[pl->no].padNo;
        pl->camNo = GwPlayerConf[pl->no].grpNo;
        pl->camBit = 1 << pl->camNo;
        pl->type = GwPlayerConf[pl->no].type;
        pl->comDif = GwPlayerConf[pl->no].comDif;
        if (lbl_1_bss_24 == 0) {
            pl->mdlId = CharModelCreate(pl->charNo, 8);
        }
        else {
            pl->mdlId = CharModelCreate(pl->charNo, 16);
        }
        pl->unk36 = 0;
        pl->goalNo = 1;
        pl->unk20 = 0;
        pl->side = 0;
        pl->pos.x = -170.0f;
        pl->pos.y = 0.0f;
        pl->pos.z = 0.0f;
        pl->rot.x = 0.0f;
        pl->rot.y = 180.0f;
        pl->rot.z = 0.0f;
        pl->active = 0;
        pl->no2 = i;
        pl->func = fn_1_5448;
        CharEffectLayerSet(2);
        Hu3DModelLayerSet(pl->mdlId, 2);
        Hu3DModelPosSet(pl->mdlId, pl->pos.x, pl->pos.y, pl->pos.z);
        Hu3DModelRotSet(pl->mdlId, pl->rot.x, pl->rot.y, pl->rot.z);
        Hu3DModelCameraSet(pl->mdlId, pl->camBit);
        Hu3DModelAttrSet(pl->mdlId, 0x4000);
        pl->mark->camBit = pl->camBit;
        Hu3DModelCameraSet(pl->mark->mdlId, pl->mark->camBit);
        for (j = 0; j < 13; j++) {
            pl->mot[j] = CharMotionCreate(pl->charNo, lbl_1_data_38[pl->charNo][j]);
        }
        CharMotionSet(pl->charNo, pl->mot[0]);
        Hu3DModelAttrSet(pl->mdlId, 0x40000001);
    }
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        for (j = 0; j < 8; j++) {
            other = lbl_1_bss_28->pl[j];
            if (pl != other && pl->camNo == other->camNo) {
                pl->partner = other->no;
                other->partner = pl->no;
                if (pl->no < other->no) {
                    pl->subStk = 0;
                    other->subStk = 1;
                }
                else {
                    pl->subStk = 1;
                    other->subStk = 0;
                }
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            pl = lbl_1_bss_28->pl[j];
            if (i == pl->camNo) {
                if ((s32)(frand() & 1) == 1) {
                    pl->active = 1;
                    pl->unk20 = 1;
                }
                else {
                    lbl_1_bss_28->pl[pl->partner]->active = 1;
                    lbl_1_bss_28->pl[pl->partner]->unk20 = 1;
                }
                break;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl && pl->active == 0) {
            pl->pos.x = 2900.0f;
            pl->pos.y = 195.0f;
            pl->pos.z = 0.0f;
            pl->rot.y = 0.0f;
        }
    }
}

void fn_1_3F18(M790_PL *pl)
{
    s32 unused = 0;
    HU3D_MODEL *modelP;
    HuVecF dir;
    HuVecF n;
    float lenX;
    float lenY;
    float a;

    modelP = &Hu3DData[pl->mdlId];
    if (pl->type && pl->unk20) {
        fn_1_A178(pl);
    }
    else if (pl->subStk == 0 && pl->unk20) {
        pl->unk58 = -HuPadStkYf[pl->padNo];
        pl->unk54 = HuPadStkXf[pl->padNo];
    }
    else if (pl->unk20) {
        pl->unk58 = -HuPadSubStkYf[pl->padNo];
        pl->unk54 = HuPadSubStkXf[pl->padNo];
    }
    if (pl->unk54 > 1.0f) {
        pl->unk54 = 1.0f;
    }
    if (pl->unk54 < -1.0f) {
        pl->unk54 = -1.0f;
    }
    if (pl->unk58 > 1.0f) {
        pl->unk58 = 1.0f;
    }
    if (pl->unk58 < -1.0f) {
        pl->unk58 = -1.0f;
    }
    pl->pos.x += 10.0f * pl->unk54;
    pl->pos.z += 10.0f * pl->unk58;
    lenX = sqrt(pl->unk54 * pl->unk54);
    lenY = sqrt(pl->unk58 * pl->unk58);
    if (lenX > 0.0f || lenY > 0.0f) {
        dir.x = pl->unk54;
        dir.y = 0.0f;
        dir.z = pl->unk58;
        VECNormalize(&dir, &n);
        if (n.z > 1.0f) {
            n.z = 1.0f;
        }
        if (n.z < -1.0f) {
            n.z = -1.0f;
        }
        a = acosf(n.z);
        if (n.x < 0.0f) {
            a = -a;
        }
        pl->rot.y = 57.29578f * a;
    }
    if (pl->side == 0) {
        if (lenX > 0.4f || lenY > 0.4f) {
            if (pl->mot[6] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[6] != Hu3DMotionIDGet(pl->mdlId)) {
                CharMotionShiftSet(pl->charNo, pl->mot[6], 0.0f, 4.0f, 0x40000001);
            }
        }
        else if ((lenX > 0.0f && lenX < 0.4f) || (lenY > 0.0f && lenY < 0.4f)) {
            if (pl->mot[5] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[5] != Hu3DMotionIDGet(pl->mdlId)) {
                CharMotionShiftSet(pl->charNo, pl->mot[5], 0.0f, 4.0f, 0x40000001);
            }
        }
        else if (0.0f == lenX && 0.0f == lenY) {
            if (pl->mot[4] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[4] != Hu3DMotionIDGet(pl->mdlId)) {
                CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 2.0f, 0x40000001);
            }
        }
    }
    else if (lenX > 0.4f || lenY > 0.4f) {
        if (pl->mot[2] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[2] != Hu3DMotionIDGet(pl->mdlId)) {
            CharMotionShiftSet(pl->charNo, pl->mot[2], 0.0f, 4.0f, 0x40000001);
            Hu3DMotionOverlaySet(pl->mdlId, pl->mot[8]);
        }
    }
    else if ((lenX > 0.0f && lenX < 0.4f) || (lenY > 0.0f && lenY < 0.4f)) {
        if (pl->mot[1] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[1] != Hu3DMotionIDGet(pl->mdlId)) {
            CharMotionShiftSet(pl->charNo, pl->mot[1], 0.0f, 4.0f, 0x40000001);
            Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
        }
    }
    else if (0.0f == lenX && 0.0f == lenY) {
        if ((pl->mot[2] == Hu3DMotionIDGet(pl->mdlId) && pl->mot[9] != Hu3DMotionShiftIDGet(pl->mdlId))
            || (pl->mot[1] == Hu3DMotionIDGet(pl->mdlId) && pl->mot[9] != Hu3DMotionShiftIDGet(pl->mdlId))) {
            CharMotionShiftSet(pl->charNo, pl->mot[9], 30.0f, 4.0f, 0x40000002);
        }
        else if (pl->mot[9] == Hu3DMotionIDGet(pl->mdlId)) {
            Hu3DMotionOverlayReset(pl->mdlId);
            CharMotionShiftSet(pl->charNo, pl->mot[0], 1.0f, 0.0f, 0x40000001);
            Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
        }
    }
}

void fn_1_4948(M790_PL *pl)
{
    pl->unk20 = 0;
    pl->unk54 = pl->unk58 = 0.0f;
    pl->func = fn_1_4A30;
    if (pl->side == 0) {
        CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
    }
    else {
        Hu3DMotionOverlayReset(pl->mdlId);
        CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
    }
    lbl_1_bss_28->cam[pl->camNo]->func = fn_1_1680;
}

void fn_1_4A30(M790_PL *pl)
{
    HuVecF dir;
    HuVecF n;
    HuVecF hook;
    float a;

    Hu3DModelHookReset(pl->mdlId);
    Hu3DModelObjPosGet(pl->mdlId, "c000m1-itemhook-r", &hook);
    dir.x = lbl_1_data_3A4[pl->goalNo].pos.x - hook.x;
    dir.y = 0.0f;
    dir.z = lbl_1_data_3A4[pl->goalNo].pos.z - hook.z;
    VECNormalize(&dir, &n);
    if (n.z > 1.0f) {
        n.z = 1.0f;
    }
    if (n.z < -1.0f) {
        n.z = -1.0f;
    }
    a = acosf(n.z);
    if (n.x < 0.0f) {
        a = -a;
    }
    if (pl->side == 0) {
        lbl_1_bss_28->throwA[pl->camNo]->pos.x = hook.x;
        lbl_1_bss_28->throwA[pl->camNo]->pos.y = hook.y;
        lbl_1_bss_28->throwA[pl->camNo]->pos.z = hook.z;
        lbl_1_bss_28->throwA[pl->camNo]->rot.x = 0.0f;
        lbl_1_bss_28->throwA[pl->camNo]->rot.y = 90.0f;
        lbl_1_bss_28->throwA[pl->camNo]->rot.z = 0.0f;
        lbl_1_bss_28->throwA[pl->camNo]->dir.x = dir.x;
        lbl_1_bss_28->throwA[pl->camNo]->dir.y = dir.y;
        lbl_1_bss_28->throwA[pl->camNo]->dir.z = dir.z;
        lbl_1_bss_28->throwA[pl->camNo]->goal.x = lbl_1_data_3A4[pl->goalNo].pos.x;
        lbl_1_bss_28->throwA[pl->camNo]->goal.y = lbl_1_data_3A4[pl->goalNo].pos.y;
        lbl_1_bss_28->throwA[pl->camNo]->goal.z = lbl_1_data_3A4[pl->goalNo].pos.z;
        lbl_1_bss_28->throwA[pl->camNo]->func = fn_1_DB88;
    }
    else {
        lbl_1_bss_28->throwB[pl->camNo]->pos.x = hook.x;
        lbl_1_bss_28->throwB[pl->camNo]->pos.y = hook.y;
        lbl_1_bss_28->throwB[pl->camNo]->pos.z = hook.z;
        lbl_1_bss_28->throwB[pl->camNo]->dir.x = dir.x;
        lbl_1_bss_28->throwB[pl->camNo]->dir.y = dir.y;
        lbl_1_bss_28->throwB[pl->camNo]->dir.z = dir.z;
        lbl_1_bss_28->throwB[pl->camNo]->goal.x = lbl_1_data_3A4[pl->goalNo].pos.x;
        lbl_1_bss_28->throwB[pl->camNo]->goal.y = lbl_1_data_3A4[pl->goalNo].pos.y;
        lbl_1_bss_28->throwB[pl->camNo]->goal.z = lbl_1_data_3A4[pl->goalNo].pos.z;
        lbl_1_bss_28->throwB[pl->camNo]->func = fn_1_E588;
    }
    pl->func = fn_1_4F8C;
}

void fn_1_4F8C(M790_PL *pl)
{
}

void fn_1_4F90(M790_PL *pl)
{
    if (pl->ground && (*pl->ground & 1)) {
        pl->oldPos.x = pl->pos.x;
        pl->oldPos.y = pl->pos.y;
        pl->oldPos.z = pl->pos.z;
        if (pl->active) {
            pl->unk20 = 1;
        }
        pl->vy = -1500.0f;
        pl->fallTime = 0.0f;
    }
    else {
        pl->fallTime += 1.0f;
    }
    pl->vy -= 100.0f * (pl->fallTime / 2.0f);
    pl->pos.y += pl->vy / 100.0f;
    if (pl->oldPos.y > 80.0f + pl->pos.y && pl->unk20) {
        pl->unk20 = 0;
        pl->unk54 = pl->unk58 = 0.0f;
        pl->func = fn_1_4A30;
        if (pl->side == 0) {
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        else {
            Hu3DMotionOverlayReset(pl->mdlId);
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        lbl_1_bss_28->cam[pl->camNo]->func = fn_1_1680;
    }
    else if (pl->oldPos.y > 40.0f + pl->pos.y && MgSeqModeGet() == 6 && pl->func != fn_1_4F8C) {
        pl->unk20 = 0;
        pl->unk54 = pl->unk58 = 0.0f;
        pl->func = fn_1_4A30;
        if (pl->side == 0) {
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        else {
            Hu3DMotionOverlayReset(pl->mdlId);
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        lbl_1_bss_28->cam[pl->camNo]->func = fn_1_1680;
    }
    if (pl->pos.y < -100.0f) {
        fn_1_C354(pl->no);
        fn_1_BFE0(pl);
    }
    fn_1_C45C(pl->no);
    fn_1_C14C(pl);
    fn_1_C0A0(pl->camNo);
    if (pl->pos.y < -350.0f) {
        pl->pos.y = -350.0f;
        pl->goalPos = lbl_1_data_3A4[pl->goalNo].pos;
        pl->active = 1;
        lbl_1_bss_28->jugem[pl->camNo]->func = fn_1_AEB4;
    }
    Hu3DModelPosSet(pl->mdlId, pl->pos.x, pl->pos.y + 5.0, pl->pos.z);
    Hu3DModelRotSet(pl->mdlId, pl->rot.x, pl->rot.y, pl->rot.z);
}

void fn_1_5380(OMOBJ *obj)
{
    s32 i = 0;
    M790_PL *pl;
    M790_PLFUNC func;

    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl) {
            if (pl->func) {
                func = pl->func;
                func(pl);
            }
            fn_1_4F90(pl);
            fn_1_7860(pl);
            if (pl->ground && (*pl->ground & 1)) {
                fn_1_9C38(pl);
            }
        }
    }
    fn_1_985C();
}

void fn_1_5448(M790_PL *pl)
{
    s32 i = 0;
    M790_THROW *thr;
    HuVecF d;
    float dist;

    if (pl->active) {
        for (i = 0; i < 4; i++) {
            thr = lbl_1_bss_28->throwA[i];
            if (pl->camNo == i) {
                break;
            }
        }
        if (i >= 4) {
            return;
        }
        switch (pl->mode) {
            case 0:
                if (thr->unk4) {
                    CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 4.0f, 0x40000001);
                    pl->timer = 0.0f;
                    thr->unk4 = 0;
                    pl->mode++;
                }
                break;
            case 1:
                if (10.0f == pl->timer) {
                    Hu3DModelObjPosGet(pl->mdlId, "c000m1-itemhook-r", &thr->goal);
                }
                if (pl->timer > 10.0f) {
                    d.x = (thr->goal.x - thr->pos.x) * (thr->goal.x - thr->pos.x);
                    d.y = (thr->goal.y - thr->pos.y) * (thr->goal.y - thr->pos.y);
                    d.z = (thr->goal.z - thr->pos.z) * (thr->goal.z - thr->pos.z);
                    dist = sqrt(d.z + (d.x + d.y));
                    if (dist < 10.0f) {
                        thr->unk4 = 1;
                        Hu3DModelHookSet(pl->mdlId, "c000m1-itemhook-r", thr->hookMdl);
                        thr->pos.x = thr->pos.y = thr->pos.z = 0.0f;
                        thr->rot.x = thr->rot.y = thr->rot.z = 0.0f;
                        if (pl->camBit == 1 || pl->camBit == 4) {
                            HuAudFXPlay(0x7D9);
                        }
                        else {
                            HuAudFXPlay(0x7DA);
                        }
                    }
                }
                if (pl->timer > 120.0f) {
                    pl->unk54 = 6.1666665f;
                    CharMotionShiftSet(pl->charNo, pl->mot[6], 0.0f, 4.0f, 0x40000001);
                    pl->mode++;
                }
                break;
            case 2:
                pl->pos.x += pl->unk54;
                pl->rot.y -= 18.0f;
                if (pl->rot.y <= 90.0f) {
                    pl->rot.y = 90.0f;
                }
                if (pl->pos.x >= 210.0f) {
                    pl->pos.x = 210.0f;
                    pl->mode++;
                }
                break;
            case 3:
                CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 4.0f, 0x40000001);
                pl->func = NULL;
                pl->mode = 0;
                break;
        }
    }
    else {
        switch (pl->mode) {
            case 0:
                if (!WipeCheckEnd()) {
                    pl->rot.y = 0.0f;
                    pl->timer = 0.0f;
                    pl->mode++;
                }
                break;
            case 1:
                if (180.0f == pl->timer) {
                    CharMotionShiftSet(pl->charNo, pl->mot[11], 0.0f, 4.0f, 0);
                    pl->mode++;
                }
                break;
            case 2:
                if (pl->timer > 360.0f) {
                    CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                    pl->func = NULL;
                    pl->mode = 0;
                    pl->timer = 0.0f;
                }
                break;
        }
    }
    pl->timer += 1.0f;
    Hu3DModelPosSet(pl->mdlId, pl->pos.x, pl->pos.y, pl->pos.z);
    Hu3DModelRotSet(pl->mdlId, pl->rot.x, pl->rot.y, pl->rot.z);
}


void fn_1_5A98(M790_PL *pl)
{
    HU3D_MODEL *modelP;
    HuVecF d;
    HuVecF n;
    HuVecF d2;
    float dist;
    float a;

    modelP = &Hu3DData[pl->mdlId];
    if (pl->active) {
        switch (pl->mode) {
            case 0:
                if (pl->side == 0) {
                    d.x = 2700.0f - pl->pos.x;
                }
                else {
                    d.x = 2900.0f - pl->pos.x;
                }
                d.y = 0.0f;
                d.z = -pl->pos.z;
                VECNormalize(&d, &n);
                if (n.z > 1.0f) {
                    n.z = 1.0f;
                }
                if (n.z < -1.0f) {
                    n.z = -1.0f;
                }
                a = acosf(n.z);
                if (n.x < 0.0f) {
                    a = -a;
                }
                pl->rot.y = 57.29578f * a;
                pl->unk54 = d.x / 60.0f;
                pl->unk58 = d.z / 60.0f;
                if (pl->side == 0) {
                    if (pl->mot[5] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[5] != Hu3DMotionIDGet(pl->mdlId)) {
                        CharMotionShiftSet(pl->charNo, pl->mot[5], 0.0f, 4.0f, 0x40000001);
                    }
                }
                else if (pl->mot[1] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[1] != Hu3DMotionIDGet(pl->mdlId)) {
                    CharMotionShiftSet(pl->charNo, pl->mot[1], 0.0f, 4.0f, 0x40000001);
                    Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
                }
                CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[1], 0.0f, 4.0f, 0x40000001);
                pl->timer = 0.0f;
                pl->mode++;
                break;
            case 1:
                pl->pos.x += pl->unk54;
                pl->pos.z += pl->unk58;
                if (pl->side == 0) {
                    M790_PARTNER(pl)->rot.y -= 1.5f;
                    if (pl->pos.x > 2700.0f) {
                        pl->pos.x = 2700.0f;
                    }
                    if (M790_PARTNER(pl)->rot.y < -90.0f) {
                        M790_PARTNER(pl)->rot.y = -90.0f;
                    }
                }
                else {
                    M790_PARTNER(pl)->rot.y += 1.5f;
                    if (pl->pos.x < 2900.0f) {
                        pl->pos.x = 2900.0f;
                    }
                    if (M790_PARTNER(pl)->rot.y > 90.0f) {
                        M790_PARTNER(pl)->rot.y = 90.0f;
                    }
                }
                if (pl->timer > 60.0f) {
                    if (pl->side == 0) {
                        CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[4], 0.0f, 4.0f, 0x40000001);
                        pl->rot.y = 90.0f;
                    }
                    else {
                        CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[9], 30.0f, 4.0f, 0x40000002);
                        pl->rot.y = -90.0f;
                    }
                    pl->timer = 0.0f;
                    pl->mode++;
                }
                break;
            case 2:
                if (M790_PARTNER(pl)->mot[9] == Hu3DMotionIDGet(M790_PARTNER(pl)->mdlId)) {
                    CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[0], 1.0f, 1.0f, 0x40000001);
                    Hu3DMotionOverlaySet(M790_PARTNER(pl)->mdlId, M790_PARTNER(pl)->mot[7]);
                }
                if (pl->timer > 10.0f) {
                    Hu3DModelHookReset(pl->mdlId);
                    Hu3DModelHookReset(M790_PARTNER(pl)->mdlId);
                    if (pl->side == 0) {
                        Hu3DModelObjPosGet(pl->mdlId, "c000m1-itemhook-r", &lbl_1_bss_28->throwA[pl->camNo]->pos);
                        CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 4.0f, 0x40000001);
                        Hu3DModelObjPosGet(M790_PARTNER(pl)->mdlId, "c000m1-itemhook-r", &lbl_1_bss_28->throwA[pl->camNo]->goal);
                        lbl_1_bss_28->throwA[pl->camNo]->rot.x = 0.0f;
                        lbl_1_bss_28->throwA[pl->camNo]->rot.y = 90.0f;
                        lbl_1_bss_28->throwA[pl->camNo]->rot.z = 0.0f;
                        lbl_1_bss_28->throwA[pl->camNo]->func = fn_1_D718;
                    }
                    else {
                        Hu3DModelObjPosGet(pl->mdlId, "c000m1-itemhook-r", &lbl_1_bss_28->throwB[pl->camNo]->pos);
                        Hu3DModelObjPosGet(M790_PARTNER(pl)->mdlId, "c000m1-itemhook-r", &lbl_1_bss_28->throwB[pl->camNo]->goal);
                        Hu3DMotionOverlayReset(pl->mdlId);
                        CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                        Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
                        lbl_1_bss_28->throwB[pl->camNo]->func = fn_1_E39C;
                    }
                    if (pl->camBit == 1 || pl->camBit == 4) {
                        HuAudFXPlay(0x7DB);
                    }
                    else {
                        HuAudFXPlay(0x7DC);
                    }
                    lbl_1_bss_28->cam[pl->camNo]->func = fn_1_192C;
                    pl->timer = 0.0f;
                    pl->mode++;
                }
                break;
            case 3:
                if (pl->side == 0) {
                    d2.x = (lbl_1_bss_28->throwA[pl->camNo]->goal.x - lbl_1_bss_28->throwA[pl->camNo]->pos.x) * (lbl_1_bss_28->throwA[pl->camNo]->goal.x - lbl_1_bss_28->throwA[pl->camNo]->pos.x);
                    d2.y = (lbl_1_bss_28->throwA[pl->camNo]->goal.y - lbl_1_bss_28->throwA[pl->camNo]->pos.y) * (lbl_1_bss_28->throwA[pl->camNo]->goal.y - lbl_1_bss_28->throwA[pl->camNo]->pos.y);
                    d2.z = (lbl_1_bss_28->throwA[pl->camNo]->goal.z - lbl_1_bss_28->throwA[pl->camNo]->pos.z) * (lbl_1_bss_28->throwA[pl->camNo]->goal.z - lbl_1_bss_28->throwA[pl->camNo]->pos.z);
                }
                else {
                    d2.x = (lbl_1_bss_28->throwB[pl->camNo]->goal.x - lbl_1_bss_28->throwB[pl->camNo]->pos.x) * (lbl_1_bss_28->throwB[pl->camNo]->goal.x - lbl_1_bss_28->throwB[pl->camNo]->pos.x);
                    d2.y = (lbl_1_bss_28->throwB[pl->camNo]->goal.y - lbl_1_bss_28->throwB[pl->camNo]->pos.y) * (lbl_1_bss_28->throwB[pl->camNo]->goal.y - lbl_1_bss_28->throwB[pl->camNo]->pos.y);
                    d2.z = (lbl_1_bss_28->throwB[pl->camNo]->goal.z - lbl_1_bss_28->throwB[pl->camNo]->pos.z) * (lbl_1_bss_28->throwB[pl->camNo]->goal.z - lbl_1_bss_28->throwB[pl->camNo]->pos.z);
                }
                dist = sqrt(d2.z + (d2.x + d2.y));
                if (dist < 20.0f) {
                    if (pl->side == 0) {
                        lbl_1_bss_28->throwA[pl->camNo]->unk4 = 1;
                        lbl_1_bss_28->throwA[pl->camNo]->pos.x = lbl_1_bss_28->throwA[pl->camNo]->pos.y = lbl_1_bss_28->throwA[pl->camNo]->pos.z = 0.0f;
                        lbl_1_bss_28->throwA[pl->camNo]->goal.x = lbl_1_bss_28->throwA[pl->camNo]->goal.y = lbl_1_bss_28->throwA[pl->camNo]->goal.z = 0.0f;
                        lbl_1_bss_28->throwA[pl->camNo]->rot.x = lbl_1_bss_28->throwA[pl->camNo]->rot.y = lbl_1_bss_28->throwA[pl->camNo]->rot.z = 0.0f;
                        Hu3DModelHookSet(M790_PARTNER(pl)->mdlId, "c000m1-itemhook-r", lbl_1_bss_28->throwA[pl->camNo]->hookMdl);
                    }
                    else {
                        lbl_1_bss_28->throwB[pl->camNo]->unk4 = 1;
                        lbl_1_bss_28->throwB[pl->camNo]->pos.x = lbl_1_bss_28->throwB[pl->camNo]->pos.y = lbl_1_bss_28->throwB[pl->camNo]->pos.z = 0.0f;
                        lbl_1_bss_28->throwB[pl->camNo]->goal.x = lbl_1_bss_28->throwB[pl->camNo]->goal.y = lbl_1_bss_28->throwB[pl->camNo]->goal.z = 0.0f;
                        lbl_1_bss_28->throwB[pl->camNo]->rot.x = lbl_1_bss_28->throwB[pl->camNo]->rot.y = lbl_1_bss_28->throwB[pl->camNo]->rot.z = 0.0f;
                        Hu3DModelHookSet(M790_PARTNER(pl)->mdlId, "c000m1-itemhook-r", lbl_1_bss_28->throwB[pl->camNo]->hookMdl);
                    }
                    if (pl->camBit == 1 || pl->camBit == 4) {
                        HuAudFXPlay(0x7D9);
                    }
                    else {
                        HuAudFXPlay(0x7DA);
                    }
                    pl->mode++;
                }
                break;
            case 4:
                if (pl->timer > 60.0f) {
                    pl->mode++;
                    pl->timer = 0.0f;
                }
                break;
            case 5:
                pl->timer = 0.0f;
                pl->mode++;
                break;
            case 6:
                if (pl->timer > 10.0f) {
                    M790_PARTNER(pl)->unk54 = 5.0f;
                    if (pl->side == 0) {
                        CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[5], 0.0f, 4.0f, 0x40000001);
                        CharMotionShiftSet(pl->charNo, pl->mot[1], 0.0f, 4.0f, 0x40000001);
                    }
                    else {
                        Hu3DMotionOverlayReset(M790_PARTNER(pl)->mdlId);
                        CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[1], 0.0f, 4.0f, 0x40000001);
                        Hu3DMotionOverlaySet(M790_PARTNER(pl)->mdlId, M790_PARTNER(pl)->mot[7]);
                        Hu3DMotionOverlayReset(pl->mdlId);
                        CharMotionShiftSet(pl->charNo, pl->mot[9], 30.0f, 0.0f, 0x40000002);
                    }
                    pl->timer = 0.0f;
                    pl->mode++;
                }
                break;
            case 7:
                if (pl->mot[1] != Hu3DMotionIDGet(pl->mdlId) && pl->mot[1] != Hu3DMotionShiftIDGet(pl->mdlId)) {
                    CharMotionShiftSet(pl->charNo, pl->mot[1], 1.0f, 4.0f, 0x40000001);
                }
                if (pl->side == 0) {
                    M790_PARTNER(pl)->pos.x += M790_PARTNER(pl)->unk54;
                    M790_PARTNER(pl)->rot.y += 18.0f;
                    if (M790_PARTNER(pl)->pos.x > 3000.0f) {
                        M790_PARTNER(pl)->pos.x = 3000.0f;
                    }
                    if (M790_PARTNER(pl)->rot.y > 90.0f) {
                        M790_PARTNER(pl)->rot.y = 90.0f;
                    }
                    pl->rot.y -= 3.0f;
                    if (pl->rot.y < 0.0f) {
                        pl->rot.y = 0.0f;
                    }
                }
                else {
                    M790_PARTNER(pl)->pos.x -= M790_PARTNER(pl)->unk54;
                    M790_PARTNER(pl)->rot.y -= 18.0f;
                    if (M790_PARTNER(pl)->pos.x < 2550.0f) {
                        M790_PARTNER(pl)->pos.x = 2550.0f;
                    }
                    if (M790_PARTNER(pl)->rot.y < -90.0f) {
                        M790_PARTNER(pl)->rot.y = -90.0f;
                    }
                    pl->rot.y += 3.0f;
                    if (pl->rot.y > 0.0f) {
                        pl->rot.y = 0.0f;
                    }
                }
                if (pl->timer > 30.0f) {
                    if (pl->side == 0) {
                        CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[4], 0.0f, 4.0f, 0x40000001);
                    }
                    else {
                        Hu3DMotionOverlayReset(M790_PARTNER(pl)->mdlId);
                        CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[0], 0.0f, 4.0f, 0x40000001);
                        Hu3DMotionOverlaySet(M790_PARTNER(pl)->mdlId, M790_PARTNER(pl)->mot[7]);
                    }
                    CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                    pl->mode++;
                }
                break;
            case 8:
                if (MgSeqModeGet() == 5) {
                    pl->unk20 = 0;
                }
                pl->active = 0;
                pl->mode = 0;
                pl->timer = 0.0f;
                pl->unk54 = 0.0f;
                pl->unk58 = 0.0f;
                if (pl->side == 0) {
                    pl->unk36 = 0;
                }
                else {
                    pl->unk36 = 2;
                }
                pl->func = NULL;
                M790_PARTNER(pl)->unk54 = 0.0f;
                M790_PARTNER(pl)->unk58 = 0.0f;
                if (MgSeqModeGet() == 5) {
                    M790_PARTNER(pl)->unk20 = 1;
                }
                M790_PARTNER(pl)->active = 1;
                if (pl->side == 0) {
                    M790_PARTNER(pl)->unk36 = 1;
                    if (lbl_1_data_C) {
                        M790_PARTNER(pl)->goalNo = 28;
                    }
                    else if (lbl_1_bss_1C) {
                        M790_PARTNER(pl)->goalNo = 24;
                    }
                    else if (lbl_1_bss_20) {
                        M790_PARTNER(pl)->goalNo = 25;
                    }
                }
                else {
                    M790_PARTNER(pl)->unk36 = 3;
                    if (lbl_1_data_C) {
                        M790_PARTNER(pl)->goalNo = 25;
                    }
                    else if (lbl_1_bss_1C) {
                        M790_PARTNER(pl)->goalNo = 23;
                    }
                    else if (lbl_1_bss_20) {
                        M790_PARTNER(pl)->goalNo = 24;
                    }
                }
                M790_PARTNER(pl)->func = fn_1_3F18;
                lbl_1_bss_28->cam[pl->camNo]->func = fn_1_1538;
                lbl_1_bss_28->cam[pl->camNo]->time = 0.0f;
                lbl_1_bss_28->cam[pl->camNo]->mode = 0;
                break;
        }
    }
    pl->timer += 1.0f;
}

void fn_1_7860(M790_PL *pl)
{
    if (pl->func == fn_1_3F18 && pl->ground && (*pl->ground & 1)) {
        if (pl->side) {
            if (pl->pos.x >= 5390.0f && pl->active && pl->unk36 == 2) {
                pl->pos.x = 5390.0f;
            }
            if (pl->pos.x >= 2600.0f && pl->active && pl->unk36 == 3) {
                pl->pos.x = 2600.0f;
            }
            if (pl->pos.x > 2600.0f && pl->pos.x < 3000.0f && pl->active && pl->pos.z >= -120.0f && pl->pos.z <= 120.0f) {
                pl->func = fn_1_5A98;
                M790_PARTNER(pl)->func = NULL;
            }
            if (pl->pos.x <= 200.0f && pl->active && pl->pos.z >= -120.0f && pl->pos.z <= 120.0f) {
                pl->func = fn_1_8AFC;
                M790_PARTNER(pl)->func = NULL;
            }
        }
        else {
            if (pl->pos.x <= 210.0f && pl->active && pl->unk36 == 0) {
                pl->pos.x = 210.0f;
            }
            if (pl->pos.x <= 3000.0f && pl->active && pl->unk36 == 1) {
                pl->pos.x = 3000.0f;
            }
            if (pl->pos.x > 2600.0f && pl->pos.x < 3000.0f && pl->active && pl->pos.z >= -120.0f && pl->pos.z <= 120.0f) {
                pl->func = fn_1_5A98;
                M790_PARTNER(pl)->func = NULL;
            }
            if (pl->pos.x >= 5400.0f && pl->pos.z >= -120.0f && pl->pos.z <= 120.0f) {
                pl->func = fn_1_7C14;
                M790_PARTNER(pl)->func = NULL;
            }
        }
    }
}

void fn_1_7C14(M790_PL *pl)
{
    s32 unused = 0;
    HuVecF d;
    HuVecF n;
    HuVecF d2;
    float dist;
    float a;

    if (!pl->ground || !(*pl->ground & 1)) {
        pl->unk20 = 0;
        pl->unk54 = pl->unk58 = 0.0f;
        pl->func = fn_1_4A30;
        if (pl->side == 0) {
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        else {
            Hu3DMotionOverlayReset(pl->mdlId);
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        lbl_1_bss_28->cam[pl->camNo]->func = fn_1_1680;
        pl->mode = 0;
        pl->timer = 0.0f;
        return;
    }
    switch (pl->mode) {
        case 0:
            d.x = 5500.0f - pl->pos.x;
            d.y = 0.0f;
            d.z = -pl->pos.z;
            VECNormalize(&d, &n);
            if (n.z > 1.0f) {
                n.z = 1.0f;
            }
            if (n.z < -1.0f) {
                n.z = -1.0f;
            }
            a = acosf(n.z);
            if (n.x < 0.0f) {
                a = -a;
            }
            pl->rot.y = 57.29578f * a;
            pl->unk54 = d.x / 30.0f;
            pl->unk58 = d.z / 30.0f;
            if (pl->mot[5] != Hu3DMotionShiftIDGet(pl->mdlId) && pl->mot[5] != Hu3DMotionIDGet(pl->mdlId)) {
                CharMotionShiftSet(pl->charNo, pl->mot[5], 0.0f, 4.0f, 0x40000001);
            }
            pl->timer = 0.0f;
            pl->mode++;
            break;
        case 1:
            pl->pos.x += pl->unk54;
            pl->pos.z += pl->unk58;
            if (pl->pos.x > 5500.0f) {
                pl->pos.x = 5500.0f;
            }
            if (pl->timer > 30.0f) {
                pl->rot.y = 90.0f;
                CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                pl->mode++;
            }
            break;
        case 2:
            lbl_1_bss_28->throwA[pl->camNo]->rot.x = 0.0f;
            lbl_1_bss_28->throwA[pl->camNo]->rot.y = 90.0f;
            lbl_1_bss_28->throwA[pl->camNo]->rot.z = 0.0f;
            Hu3DModelObjPosGet(pl->mdlId, "c000m1-itemhook-r", &lbl_1_bss_28->throwA[pl->camNo]->pos);
            Hu3DModelHookReset(pl->mdlId);
            if (pl->camBit == 1 || pl->camBit == 4) {
                HuAudFXPlay(0x7DB);
            }
            else {
                HuAudFXPlay(0x7DC);
            }
            Hu3DModelAttrReset(lbl_1_bss_28->throwA[pl->camNo]->lite->mdlId, 1);
            lbl_1_bss_28->throwA[pl->camNo]->func = fn_1_D8EC;
            pl->timer = 0.0f;
            pl->mode++;
            break;
        case 3:
            if (28.0f == pl->timer) {
                if (pl->camBit == 1 || pl->camBit == 4) {
                    HuAudFXPlay(0x7E2);
                }
                else {
                    HuAudFXPlay(0x7E3);
                }
            }
            if (lbl_1_bss_28->throwA[pl->camNo]->unk4) {
                Hu3DModelAttrReset(lbl_1_bss_28->hook[pl->camNo]->hookMdl, 0x40000002);
                lbl_1_bss_28->throwA[pl->camNo]->lite->unk0 = 1;
                fn_1_C65C(pl->camNo);
                CharMotionShiftSet(pl->charNo, pl->mot[9], 30.0f, 4.0f, 0x40000002);
                lbl_1_bss_28->throwA[pl->camNo]->unk4 = 0;
                pl->timer = 0.0f;
                pl->mode++;
            }
            break;
        case 4:
            if (pl->mot[9] == Hu3DMotionIDGet(pl->mdlId)) {
                CharMotionShiftSet(pl->charNo, pl->mot[0], 1.0f, 0.0f, 0x40000001);
                Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
            }
            if (10.0f == pl->timer) {
                if (pl->camBit == 1 || pl->camBit == 4) {
                    HuAudFXPlay(0x7E4);
                }
                else {
                    HuAudFXPlay(0x7E5);
                }
            }
            if (pl->timer > 45.0f) {
                Hu3DModelObjPosGet(pl->mdlId, "c000m1-itemhook-r", &lbl_1_bss_28->throwB[pl->camNo]->goal);
                Hu3DModelObjPosGet(lbl_1_bss_28->hook[pl->camNo]->hookMdl, "hook_j", &lbl_1_bss_28->throwB[pl->camNo]->pos);
                Hu3DModelHookReset(lbl_1_bss_28->hook[pl->camNo]->hookMdl);
                lbl_1_bss_28->throwB[pl->camNo]->func = fn_1_E1C0;
                pl->mode++;
            }
            break;
        case 5:
            d2.x = (lbl_1_bss_28->throwB[pl->camNo]->goal.x - lbl_1_bss_28->throwB[pl->camNo]->pos.x) * (lbl_1_bss_28->throwB[pl->camNo]->goal.x - lbl_1_bss_28->throwB[pl->camNo]->pos.x);
            d2.y = (lbl_1_bss_28->throwB[pl->camNo]->goal.y - lbl_1_bss_28->throwB[pl->camNo]->pos.y) * (lbl_1_bss_28->throwB[pl->camNo]->goal.y - lbl_1_bss_28->throwB[pl->camNo]->pos.y);
            d2.z = (lbl_1_bss_28->throwB[pl->camNo]->goal.z - lbl_1_bss_28->throwB[pl->camNo]->pos.z) * (lbl_1_bss_28->throwB[pl->camNo]->goal.z - lbl_1_bss_28->throwB[pl->camNo]->pos.z);
            dist = sqrt(d2.z + (d2.x + d2.y));
            if (dist < 30.0f) {
                lbl_1_bss_28->throwB[pl->camNo]->pos.x = lbl_1_bss_28->throwB[pl->camNo]->pos.y = lbl_1_bss_28->throwB[pl->camNo]->pos.z = 0.0f;
                lbl_1_bss_28->throwB[pl->camNo]->rot.x = lbl_1_bss_28->throwB[pl->camNo]->rot.y = lbl_1_bss_28->throwB[pl->camNo]->rot.z = 0.0f;
                Hu3DModelHookSet(pl->mdlId, "c000m1-itemhook-r", lbl_1_bss_28->throwB[pl->camNo]->hookMdl);
                lbl_1_bss_28->throwB[pl->camNo]->unk4 = 1;
                if (pl->camBit == 1 || pl->camBit == 4) {
                    HuAudFXPlay(0x7D9);
                }
                else {
                    HuAudFXPlay(0x7DA);
                }
                pl->timer = 0.0f;
                pl->mode++;
            }
            break;
        case 6:
            if (pl->timer > 10.0f) {
                Hu3DModelAttrReset((&lbl_1_bss_28->map->mdl[3])[pl->camNo], 0x40000002);
                Hu3DMotionOverlayReset(pl->mdlId);
                CharMotionShiftSet(pl->charNo, pl->mot[1], 0.0f, 4.0f, 0x40000001);
                Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
                lbl_1_bss_28->throwB[pl->camNo]->unk4 = 0;
                pl->timer = 0.0f;
                pl->mode++;
            }
            break;
        case 7:
            pl->rot.y -= 6.0f;
            pl->pos.x -= 3.3333333f;
            if (pl->rot.y < -90.0f) {
                pl->rot.y = -90.0f;
            }
            if (pl->timer > 30.0f) {
                pl->mode++;
                Hu3DMotionOverlayReset(pl->mdlId);
                CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 4.0f, 0x40000001);
                Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
            }
            break;
        case 8:
            if (MgSeqModeGet() != 5) {
                pl->unk20 = 0;
            }
            pl->side = 1;
            pl->unk36 = 2;
            pl->mode = 0;
            pl->timer = 0.0f;
            pl->unk54 = pl->unk58 = 0.0f;
            M790_PARTNER(pl)->side = 1;
            M790_PARTNER(pl)->unk36 = 3;
            pl->func = fn_1_3F18;
            break;
    }
    pl->timer += 1.0f;
}

void fn_1_8AFC(M790_PL *pl)
{
    if (pl->side && pl->unk20 && pl->active) {
        pl->done = 1;
        pl->func = fn_1_3F18;
    }
}

/* The shadow setup at the start of fn_1_2E38, inlined into fn_1_8B38. */
static inline void M790_ShadowSet(M790_PL *pl)
{
    s32 unused = 0;
    HuVecF pos = { -500.0f, 2000.0f, 500.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { -500.0f, 0.0f, -100.0f };

    Hu3DShadowMultiCreate(30.0f, 20.0f, 3000.0f, pl->camBit);
    Hu3DShadowMultiTPLvlSet(0.4f, pl->camBit);
    Hu3DShadowMultiPosSet(&pos, &up, &target, pl->camBit);
}

void fn_1_8B38(M790_PL *pl)
{
    s32 i = 0;
    HuVecF d;
    HuVecF n;
    float a;

    if (!pl->ground || !(*pl->ground & 1)) {
        pl->unk20 = 0;
        pl->unk54 = pl->unk58 = 0.0f;
        pl->func = fn_1_4A30;
        if (pl->side == 0) {
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        else {
            Hu3DMotionOverlayReset(pl->mdlId);
            CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
        }
        lbl_1_bss_28->cam[pl->camNo]->func = fn_1_1680;
        return;
    }
    switch (pl->mode) {
        case 0:
            MgSeqModeNext();
            d.x = 150.0f - pl->pos.x;
            d.y = -pl->pos.y;
            d.z = -pl->pos.z;
            VECNormalize(&d, &n);
            if (n.z > 1.0f) {
                n.z = 1.0f;
            }
            if (n.z < -1.0f) {
                n.z = -1.0f;
            }
            a = acosf(n.z);
            if (n.x < 0.0f) {
                a = -a;
            }
            pl->rot.y = 57.29578f * a;
            pl->unk54 = d.x / 20.0f;
            pl->unk58 = d.z / 20.0f;
            Hu3DMotionOverlayReset(pl->mdlId);
            CharMotionShiftSet(pl->charNo, pl->mot[1], 0.0f, 4.0f, 0x40000001);
            Hu3DMotionOverlaySet(pl->mdlId, pl->mot[8]);
            pl->mode++;
            break;
        case 1:
            pl->pos.x += pl->unk54;
            pl->pos.z += pl->unk58;
            if (pl->pos.x < -170.0f) {
                pl->pos.x = -170.0f;
            }
            if (pl->timer > 20.0f) {
                pl->mode++;
            }
            break;
        case 2:
            d.x = -170.0f - pl->pos.x;
            d.y = -pl->pos.y;
            d.z = -pl->pos.z;
            VECNormalize(&d, &n);
            if (n.z > 1.0f) {
                n.z = 1.0f;
            }
            if (n.z < -1.0f) {
                n.z = -1.0f;
            }
            a = acosf(n.z);
            if (n.x < 0.0f) {
                a = -a;
            }
            pl->rot.y = 57.29578f * a;
            pl->unk54 = d.x / 60.0f;
            pl->unk58 = d.z / 60.0f;
            pl->mode++;
            break;
        case 3:
            pl->pos.x += pl->unk54;
            pl->pos.z += pl->unk58;
            if (pl->pos.x < -170.0f) {
                pl->pos.x = -170.0f;
            }
            if (pl->timer > 80.0f) {
                pl->mode++;
            }
            break;
        case 4:
            pl->rot.y += 1.5f;
            if (pl->rot.y > 0.0f) {
                Hu3DMotionOverlayReset(pl->mdlId);
                CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
                pl->mode++;
            }
            break;
        case 5:
            WipeCreate(2, 0, 60);
            pl->mode++;
            break;
        case 6:
            if (!WipeCheckEnd()) {
                pl->pos.x = -290.0f;
                pl->pos.y = 0.0f;
                pl->pos.z = 0.0f;
                Hu3DMotionOverlayReset(pl->mdlId);
                CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                M790_PARTNER(pl)->pos.x = -50.0f;
                M790_PARTNER(pl)->pos.y = 0.0f;
                M790_PARTNER(pl)->pos.z = 0.0f;
                Hu3DMotionOverlayReset(M790_PARTNER(pl)->mdlId);
                CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[0], 0.0f, 4.0f, 0x40000001);
                for (i = 0; i < 4; i++) {
                    if (i == pl->camNo) {
                        lbl_1_bss_28->cam[i]->func = fn_1_1DE0;
                    }
                    else {
                        Hu3DCameraKill(lbl_1_bss_28->cam[i]->bit);
                    }
                }
                M790_ShadowSet(pl);
                Hu3DModelShadowSet(pl->mdlId);
                Hu3DModelShadowSet(M790_PARTNER(pl)->mdlId);
                Hu3DModelShadowSet(lbl_1_bss_28->item[pl->camNo]->mdlId);
                Hu3DModelShadowSet(lbl_1_bss_28->throwB[pl->camNo]->mdlId);
                Hu3DModelShadowMapSet(lbl_1_bss_28->map->mdl[1]);
                lbl_1_bss_28->unk8 = 0;
                Hu3DModelHookReset(pl->mdlId);
                Hu3DModelHookReset(lbl_1_bss_28->throwB[pl->camNo]->hookMdl);
                Hu3DModelAttrSet(lbl_1_bss_28->throwB[pl->camNo]->hookMdl, 1);
                Hu3DModelHookReset(lbl_1_bss_28->throwB[pl->camNo]->lite->mdlId);
                Hu3DModelAttrReset(lbl_1_bss_28->throwB[pl->camNo]->lite->mdlId, 1);
                Hu3DModelHookSet(lbl_1_bss_28->throwB[pl->camNo]->mdlId, "hook_lite", lbl_1_bss_28->throwB[pl->camNo]->lite->mdlId);
                Hu3DModelAttrReset(lbl_1_bss_28->throwB[pl->camNo]->mdlId, 1);
                fn_1_C838(pl->camNo);
                lbl_1_bss_28->throwB[pl->camNo]->pos.x = -170.0f;
                lbl_1_bss_28->throwB[pl->camNo]->pos.y = 0.0f;
                lbl_1_bss_28->throwB[pl->camNo]->pos.z = 0.0f;
                pl->mode++;
            }
            break;
        case 7:
            WipeCreate(1, 0, 60);
            M790_PARTNER(pl)->pos.y = 0.0f;
            pl->mode++;
            break;
        case 8:
            if (!WipeCheckEnd()) {
                CharMotionShiftSet(pl->charNo, pl->mot[3], 0.0f, 4.0f, 0);
                CharMotionShiftSet(M790_PARTNER(pl)->charNo, M790_PARTNER(pl)->mot[3], 0.0f, 4.0f, 0);
                Hu3DMotionShiftSet(lbl_1_bss_28->item[pl->camNo]->mdlId, lbl_1_bss_28->item[pl->camNo]->mot[3], 0.0f, 4.0f, 0x40000001);
                MgSeq8PWinSet(pl->charNo, M790_PARTNER(pl)->charNo, -1, -1, -1, -1, -1, -1);
                {
                    s32 playerNo = pl->no;
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                    }
                }
                {
                    s32 playerNo = M790_PARTNER(pl)->no;
                    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                        GwPlayer[(playerNo) & 3].mgCoinBonus = 10;
                    }
                }
                pl->mode++;
            }
            break;
        case 9:
            if (pl->timer > 120.0f) {
                pl->mode = 0;
                pl->func = NULL;
                pl->timer = 0.0f;
                MgSeqModeNext();
            }
            break;
    }
    pl->timer += 1.0f;
}

void fn_1_985C(void)
{
    s32 i = 0;
    s32 num = 0;
    s32 unused = 0;
    s32 best = 0;
    float oldX = 0.0f;
    float oldZ = 0.0f;
    struct {
        s32 no;
        s32 rnd;
    } list[4];
    M790_PL *pl;

    for (i = 0, num = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl && pl->done && pl->active) {
            list[num].no = i;
            list[num].rnd = frand() & 0xFF;
            pl->mode = 0;
            pl->timer = 0.0f;
            pl->active = 0;
            pl->unk20 = 0;
            pl->done = 0;
            num++;
        }
    }
    if (num > 0) {
        if (num == 1) {
            lbl_1_bss_28->pl[list[0].no]->active = 1;
            lbl_1_bss_28->pl[list[0].no]->func = fn_1_8B38;
            best = 0;
        }
        else if (num > 1) {
            for (i = 0; i < 4; i++) {
                if (list[best].rnd < list[i].rnd) {
                    best = i;
                }
            }
            lbl_1_bss_28->pl[list[best].no]->active = 1;
            lbl_1_bss_28->pl[list[best].no]->func = fn_1_8B38;
        }
        for (i = 0; i < 8; i++) {
            pl = lbl_1_bss_28->pl[i];
            if (i != list[best].no) {
                oldX = pl->unk54;
                oldZ = pl->unk58;
                pl->unk54 = 0.0f;
                pl->unk58 = 0.0f;
                if (pl->ground && (*pl->ground & 1)) {
                    pl->active = 0;
                }
                if (pl->ground && (*pl->ground & 1)) {
                    pl->unk20 = 0;
                }
                if (pl->func == fn_1_3F18 || pl->func == fn_1_8AFC) {
                    pl->func = NULL;
                    if (pl->side == 0) {
                        CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 4.0f, 0x40000001);
                    }
                    else {
                        CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                    }
                }
                else if (pl->func == NULL) {
                    CharMotionShiftSet(pl->charNo, pl->mot[0], 0.0f, 4.0f, 0x40000001);
                }
                else {
                    pl->active = 1;
                    pl->unk54 = oldX;
                    pl->unk58 = oldZ;
                }
            }
        }
    }
}

void fn_1_9C38(M790_PL *pl)
{
    s32 i = 0;
    s32 max;
    HuVecF d;
    float distCur;
    float distNew;

    if (lbl_1_data_C) {
        max = 50;
    }
    else if (lbl_1_bss_1C) {
        max = 51;
    }
    else {
        max = 51;
    }
    for (i = pl->goalNo - 1; i < pl->goalNo + 2; i++) {
        if (i < 1) {
            continue;
        }
        if (i > max - 2) {
            break;
        }
        d.x = lbl_1_data_3A4[pl->goalNo].pos.x - pl->oldPos.x;
        d.y = lbl_1_data_3A4[pl->goalNo].pos.y - pl->oldPos.y;
        d.z = lbl_1_data_3A4[pl->goalNo].pos.z - pl->oldPos.z;
        distCur = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        d.x = lbl_1_data_3A4[i].pos.x - pl->oldPos.x;
        d.y = lbl_1_data_3A4[i].pos.y - pl->oldPos.y;
        d.z = lbl_1_data_3A4[i].pos.z - pl->oldPos.z;
        distNew = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (distCur > distNew && (pl->type == 0 || distNew <= 150.0f)) {
            pl->goalNo = i;
        }
    }
}

void fn_1_A178(M790_PL *pl)
{
    s32 idx;
    s32 next;
    s32 max;
    float div;
    float dx;
    float dz;
    HuVecF d;
    HuVecF n;

    if (lbl_1_data_2D0[pl->comDif](pl)) {
        if (lbl_1_data_C) {
            max = 50;
        }
        else if (lbl_1_bss_1C) {
            max = 51;
        }
        else {
            max = 51;
        }
        switch (pl->comDif) {
            case 0:
                div = 15.0f;
                break;
            case 1:
                div = 12.0f;
                break;
            case 2:
                div = 10.0f;
                break;
            case 3:
                div = 6.0f;
                break;
        }
        if (pl->side) {
            next = pl->goalNo - 1;
        }
        else {
            next = pl->goalNo + 1;
        }
        idx = next < 0 ? 0 : (next > 50 ? 50 : next);
        d.x = lbl_1_data_3A4[idx].pos.x - pl->pos.x;
        d.z = lbl_1_data_3A4[idx].pos.z - pl->pos.z;
        VECNormalize(&d, &n);
        if (n.z > 1.0f) {
            n.z = 1.0f;
        }
        if (n.z < -1.0f) {
            n.z = -1.0f;
        }
        if (n.x > 1.0f) {
            n.x = 1.0f;
        }
        if (n.x < -1.0f) {
            n.z = -1.0f;
        }
        pl->oldStkX = pl->unk54;
        pl->oldStkY = pl->unk58;
        pl->unk54 = n.x;
        pl->unk58 = n.z;
        dx = (pl->unk54 - pl->oldStkX) / div;
        dz = (pl->unk58 - pl->oldStkY) / div;
        pl->unk54 = pl->oldStkX + dx;
        pl->unk58 = pl->oldStkY + dz;
        if (pl->side == 0 && pl->goalNo >= max - 2) {
            pl->unk54 = 0.8f;
            pl->goalNo = max - 1;
        }
        else if (pl->side && pl->goalNo == 1) {
            pl->unk54 = -0.8f;
        }
    }
}

s32 fn_1_A480(M790_PL *pl)
{
    if ((s32)pl->comTime % 30 == 0 && (s32)(frand() & 0x30) >= 0x20) {
        pl->unk54 /= 3.0f;
        pl->unk58 /= 3.0f;
    }
    if ((s32)pl->comTime % 10 == 0) {
        if ((s32)(frand() & 100) > 85) {
            pl->comStop = 1;
        }
        else {
            pl->comStop = 0;
        }
    }
    if ((s32)pl->comTime % 30 == 0 && pl->unk54 <= 0.1f && pl->unk58 <= 0.1f) {
        pl->comStop = 1;
    }
    if (pl->comTime >= 30.0f) {
        pl->comTime = 0.0f;
    }
    pl->comTime += 1.0f;
    if (pl->comStop) {
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_A658(M790_PL *pl)
{
    if ((s32)pl->comTime % 30 == 0 && (s32)(frand() & 0x30) >= 0x20) {
        pl->unk54 /= 3.0f;
        pl->unk58 /= 3.0f;
    }
    if ((s32)pl->comTime % 10 == 0) {
        pl->comStop = frand() & 1;
    }
    if ((s32)pl->comTime % 30 == 0 && pl->unk54 <= 0.1f && pl->unk58 <= 0.1f) {
        pl->comStop = 1;
    }
    if (pl->comTime >= 30.0f) {
        pl->comTime = 0.0f;
    }
    pl->comTime += 1.0f;
    if (pl->comStop) {
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_A818(M790_PL *pl)
{
    if ((s32)pl->comTime % 30 == 0 && (s32)(frand() & 0x30) >= 0x20) {
        pl->unk54 /= 3.0f;
        pl->unk58 /= 3.0f;
    }
    if ((s32)pl->comTime % 5 == 0) {
        pl->comStop = frand() & 1;
    }
    if ((s32)pl->comTime % 30 == 0 && pl->unk54 <= 0.1f && pl->unk58 <= 0.1f) {
        pl->comStop = 1;
    }
    if (pl->comTime >= 30.0f) {
        pl->comTime = 0.0f;
    }
    pl->comTime += 1.0f;
    if (pl->comStop) {
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_A9D8(M790_PL *pl)
{
    if ((s32)pl->comTime % 30 == 0 && (s32)(frand() & 0x30) >= 0x30) {
        pl->unk54 /= 1.5f;
        pl->unk58 /= 1.5f;
    }
    if ((s32)pl->comTime % 2 == 0) {
        pl->comStop = frand() & 1;
    }
    if ((s32)pl->comTime % 30 == 0 && pl->unk54 <= 0.1f && pl->unk58 <= 0.1f) {
        pl->comStop = 1;
    }
    if (pl->comTime >= 30.0f) {
        pl->comTime = 0.0f;
    }
    pl->comTime += 1.0f;
    if (pl->comStop) {
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_AB88(void)
{
    s32 i = 0;
    OMOBJ *obj;
    M790_JUGEM *jugem;
    HU3D_MODELID mdlId;

    OSReport("---------------JUGEMINIT--------------------\n");
    obj = omAddObjEx(lbl_1_bss_28->objman, 0x101, 0, 0, 2, fn_1_AE24);
    lbl_1_bss_10 = obj;
    for (i = 0; i < 4; i++) {
        jugem = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_JUGEM), HU_MEMNUM_OVL);
        lbl_1_bss_28->jugem[i] = jugem;
        memset(jugem, 0, sizeof(M790_JUGEM));
        jugem->mark = fn_1_BDA0(i);
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80016), HU_MEMNUM_OVL, HEAP_MODEL));
            jugem->mdlId = mdlId;
        }
        else {
            jugem->mdlId = Hu3DModelLink(mdlId);
        }
        jugem->motData = lbl_1_data_2A8;
        jugem->motId = Hu3DJointMotion(jugem->mdlId, HuDataSelHeapReadNum(jugem->motData->dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DMotionSet(jugem->mdlId, jugem->motId);
        Hu3DModelAttrSet(jugem->mdlId, jugem->motData->attr);
        jugem->pos.x = 0.0f;
        jugem->pos.y = 0.0f;
        jugem->pos.z = 0.0f;
        jugem->rot.x = 0.0f;
        jugem->rot.y = 0.0f;
        jugem->rot.z = 0.0f;
        jugem->vel.x = 0.0f;
        jugem->vel.y = 0.0f;
        jugem->vel.z = 0.0f;
        jugem->camBit = 1 << i;
        jugem->func = NULL;
        Hu3DModelAttrSet(jugem->mdlId, 1);
        Hu3DModelAttrSet(jugem->mdlId, 0x4000);
        Hu3DModelLayerSet(jugem->mdlId, 1);
        Hu3DModelCameraSet(jugem->mdlId, (u16)jugem->camBit);
        Hu3DModelObjPosGet(jugem->mdlId, "itemhook_I", &jugem->hookPos);
        jugem->hookPos.y -= 150.0f;
        Hu3DModelPosSet(jugem->mdlId, jugem->pos.x, jugem->pos.y, jugem->pos.z);
        Hu3DModelRotSet(jugem->mdlId, jugem->rot.x, jugem->rot.y, jugem->rot.z);
    }
}

void fn_1_AE24(OMOBJ *obj)
{
    s32 i = 0;
    M790_JUGEMFUNC func;

    for (i = 0; i < 4; i++) {
        func = lbl_1_bss_28->jugem[i]->func;
        if (func) {
            func(lbl_1_bss_28->jugem[i], i);
        }
    }
}

void fn_1_AEB4(M790_JUGEM *jugem, s32 no)
{
    s32 i = 0;
    s32 found = -1;
    M790_PL *pl;
    HuVecF d;
    HuVecF n;
    float a;

    for (i = 0; i < 8; i++) {
        pl = lbl_1_bss_28->pl[i];
        if (pl->camNo == no && pl->active) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        return;
    }
    pl = lbl_1_bss_28->pl[found];
    pl->unk20 = 0;
    switch (jugem->mode) {
        case 0:
            jugem->pos.x = pl->pos.x;
            jugem->pos.y = 2000.0f + jugem->hookPos.y;
            jugem->pos.z = pl->pos.z;
            jugem->target.x = pl->goalPos.x;
            jugem->target.y = pl->goalPos.y;
            jugem->target.z = pl->goalPos.z;
            d.x = pl->goalPos.x - pl->pos.x;
            d.y = 0.0f;
            d.z = pl->goalPos.z - pl->pos.z;
            VECNormalize(&d, &n);
            if (n.z > 1.0f) {
                n.z = 1.0f;
            }
            if (n.z < -1.0f) {
                n.z = -1.0f;
            }
            a = acosf(n.z);
            if (n.x < 0.0f) {
                a = -a;
            }
            jugem->vel.x = d.x / 10.0f;
            jugem->vel.y = 33.333332f;
            jugem->vel.z = d.z / 10.0f;
            jugem->rot.x = jugem->rot.y = jugem->rot.z = 0.0f;
            Hu3DModelAttrReset(jugem->mdlId, 1);
            jugem->time = 0.0f;
            jugem->mode++;
            break;
        case 1:
            jugem->pos.y -= jugem->vel.y;
            if (jugem->pos.y < 0.0f) {
                jugem->pos.y = 0.0f;
            }
            if (jugem->time > 60.0f) {
                jugem->mode++;
            }
            break;
        case 2:
            pl->unk54 = pl->unk58 = 0.0f;
            if (pl->side == 0) {
                CharMotionShiftSet(pl->charNo, pl->mot[10], 0.0f, 4.0f, 0x40000001);
            }
            else {
                Hu3DMotionOverlayReset(pl->mdlId);
                CharMotionShiftSet(pl->charNo, pl->mot[10], 0.0f, 4.0f, 0x40000001);
            }
            Hu3DModelObjPosGet(jugem->mdlId, "itemhook_I", &pl->pos);
            pl->pos.x = jugem->pos.x;
            pl->pos.y -= 350.0f;
            pl->pos.z = jugem->pos.z;
            pl->vy = 0.0f;
            jugem->vel.y = (150.0f + (400.0f + jugem->target.y)) / 40.0f;
            jugem->time = 0.0f;
            jugem->mode++;
            break;
        case 3:
            jugem->pos.y += jugem->vel.y;
            pl->pos.y += jugem->vel.y;
            pl->vy = 0.0f;
            if (1.0f == jugem->time) {
                fn_1_BEF4(jugem);
            }
            if (jugem->time >= 40.0f) {
                jugem->mode++;
            }
            break;
        case 4:
            jugem->pos.x += jugem->vel.x;
            jugem->pos.z += jugem->vel.z;
            pl->pos.x += jugem->vel.x;
            pl->pos.z += jugem->vel.z;
            pl->vy = 0.0f;
            if (jugem->time >= 50.0f) {
                Hu3DModelHookReset(jugem->mdlId);
                CharMotionShiftSet(pl->charNo, pl->mot[12], 0.0f, 2.0f, 0);
                pl->vy -= 1500.0f;
                jugem->time = 0.0f;
                jugem->mode++;
            }
            break;
        case 5:
            if (pl->ground && (*pl->ground & 1)) {
                pl->pos.x = pl->goalPos.x;
                pl->pos.z = pl->goalPos.z;
                pl->vy = 0.0f;
                if (pl->side == 0) {
                    CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 3.0f, 0x40000001);
                }
                else {
                    CharMotionShiftSet(pl->charNo, pl->mot[0], 1.0f, 3.0f, 0x40000001);
                    Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
                }
                jugem->time = 0.0f;
                jugem->mode++;
            }
            break;
        case 6:
            if (3.0f == jugem->time) {
                pl->unkAC->unk0 = 1;
                pl->mark->unk0 = 1;
                jugem->mark->unk0 = 1;
                if (pl->side == 0) {
                    lbl_1_bss_28->throwA[pl->camNo]->rot.x = 0.0f;
                    lbl_1_bss_28->throwA[pl->camNo]->rot.y = 0.0f;
                    lbl_1_bss_28->throwA[pl->camNo]->rot.z = 0.0f;
                    CharMotionShiftSet(pl->charNo, pl->mot[4], 0.0f, 4.0f, 0x40000001);
                    lbl_1_bss_28->throwA[pl->camNo]->pos.x = lbl_1_bss_28->throwA[pl->camNo]->pos.y = lbl_1_bss_28->throwA[pl->camNo]->pos.z = 0.0f;
                    Hu3DModelHookSet(pl->mdlId, "c000m1-itemhook-r", lbl_1_bss_28->throwA[pl->camNo]->hookMdl);
                }
                else {
                    CharMotionShiftSet(pl->charNo, pl->mot[0], 1.0f, 4.0f, 0x40000001);
                    Hu3DMotionOverlaySet(pl->mdlId, pl->mot[7]);
                    lbl_1_bss_28->throwB[pl->camNo]->pos.x = lbl_1_bss_28->throwB[pl->camNo]->pos.y = lbl_1_bss_28->throwB[pl->camNo]->pos.z = 0.0f;
                    Hu3DModelHookSet(pl->mdlId, "c000m1-itemhook-r", lbl_1_bss_28->throwB[pl->camNo]->hookMdl);
                }
                if (MgSeqModeGet() == 5) {
                    pl->unk20 = 1;
                }
                pl->vy -= 150.0f;
                pl->func = fn_1_3F18;
                jugem->time = 0.0f;
                jugem->mode++;
            }
            break;
        case 7:
            jugem->mode = 0;
            jugem->time = 0.0f;
            jugem->func = NULL;
            Hu3DModelAttrSet(jugem->mdlId, 1);
            break;
    }
    Hu3DModelPosSet(jugem->mdlId, jugem->pos.x, jugem->pos.y, jugem->pos.z);
    Hu3DModelRotSet(jugem->mdlId, jugem->rot.x, jugem->rot.y, jugem->rot.z);
    jugem->time += 1.0f;
    if (pl && jugem->mode <= 7) {
        pl->fallTime = 0.0f;
    }
}

void fn_1_B864(void)
{
    s32 i = 0;
    s32 j = 0;
    OMOBJ *obj;
    M790_ITEM *item;
    HU3D_MODELID mdlId;

    obj = omAddObjEx(lbl_1_bss_28->objman, 0x104, 0, 0, 3, fn_1_BABC);
    lbl_1_bss_14 = obj;
    for (i = 0; i < 4; i++) {
        item = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_ITEM), HU_MEMNUM_OVL);
        lbl_1_bss_28->item[i] = item;
        memset(item, 0, sizeof(M790_ITEM));
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80019), HU_MEMNUM_OVL, HEAP_MODEL));
            item->mdlId = mdlId;
        }
        else {
            item->mdlId = Hu3DModelLink(mdlId);
        }
        for (j = 0; j < 4; j++) {
            item->motData = lbl_1_data_2B0;
            item->mot[j] = Hu3DJointMotion(item->mdlId, HuDataSelHeapReadNum(item->motData[j].dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DMotionSet(item->mdlId, item->mot[0]);
        Hu3DModelAttrSet(item->mdlId, item->motData[0].attr);
        Hu3DModelHookSet(item->mdlId, "itemhook_H", lbl_1_bss_28->throwA[i]->hookMdl);
        item->camBit = 1 << i;
        item->func = NULL;
        item->pos.x = -170.0f;
        item->pos.y = 80.0f;
        item->pos.z = -190.0f;
        item->rot.x = 0.0f;
        item->rot.y = 0.0f;
        item->rot.z = 0.0f;
        Hu3DModelAttrSet(item->mdlId, 0x4000);
        Hu3DModelCameraSet(item->mdlId, (u16)item->camBit);
        Hu3DModelLayerSet(item->mdlId, 1);
        Hu3DModelPosSet(item->mdlId, item->pos.x, item->pos.y, item->pos.z);
        Hu3DModelRotSet(item->mdlId, item->rot.x, item->rot.y, item->rot.z);
    }
}

void fn_1_BABC(OMOBJ *obj)
{
    s32 i = 0;
    M790_ITEM *item;
    M790_ITEMFUNC func;

    for (i = 0; i < 4; i++) {
        item = lbl_1_bss_28->item[i];
        if (item && item->func) {
            func = item->func;
            func(item, i);
        }
    }
}

void fn_1_BB4C(M790_ITEM *item, s32 no)
{
    switch (item->mode) {
        case 0:
            if (item->time > 30.0f) {
                Hu3DMotionShiftSet(item->mdlId, item->mot[2], 0.0f, 4.0f, item->motData[2].attr);
                lbl_1_bss_28->throwA[no]->unk4 = 1;
                item->mode++;
            }
            break;
        case 1:
            if (item->time > 46.0f) {
                item->time = 0.0f;
                item->mode++;
            }
            break;
        case 2:
            Hu3DModelHookReset(item->mdlId);
            Hu3DModelObjPosGet(item->mdlId, "itemhook_H", &lbl_1_bss_28->throwA[no]->pos);
            lbl_1_bss_28->throwA[no]->func = fn_1_D4E4;
            if (item->camBit == 1 || item->camBit == 4) {
                HuAudFXPlay(0x7DB);
            }
            else {
                HuAudFXPlay(0x7DC);
            }
            item->mode++;
            break;
        case 3:
            if (Hu3DMotionEndCheck(item->mdlId)) {
                Hu3DMotionShiftSet(item->mdlId, item->mot[0], 0.0f, 4.0f, item->motData[0].attr);
                item->mode++;
            }
            break;
        case 4:
            item->func = NULL;
            item->mode = 0;
            item->time = 0.0f;
            break;
    }
    item->time += 1.0f;
}

void fn_1_BD74(void)
{
    OSReport("---------------EFFECTINIT--------------------\n");
}

M790_EFF *fn_1_BDA0(s32 no)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << no;
    eff->unk0 = 1;
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA8001F), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 0);
    Hu3DModelTPLvlSet(eff->mdlId, 1.0f);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000002);
    eff->pos.x = eff->pos.y = eff->pos.z = 0.0f;
    eff->rot.x = eff->rot.y = eff->rot.z = 0.0f;
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    return eff;
}

void fn_1_BEF4(M790_JUGEM *jugem)
{
    M790_EFF *eff = jugem->mark;

    if (eff->unk0) {
        eff->unk0 = 0;
        eff->pos.x = jugem->pos.x;
        eff->pos.y = -99.0f;
        eff->pos.z = jugem->pos.z;
        Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
        Hu3DModelAttrReset(eff->mdlId, 0x40000002);
        Hu3DModelAttrReset(eff->mdlId, 1);
        Hu3DMotionTimeSet(eff->mdlId, 0.0f);
        Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
        if (jugem->camBit == 1 || jugem->camBit == 4) {
            HuAudFXPlay(0x7DF);
        }
        else {
            HuAudFXPlay(0x7E0);
        }
    }
}

void fn_1_BFE0(M790_PL *pl)
{
    M790_EFF *eff = pl->mark;

    if (eff->unk0) {
        eff->unk0 = 0;
        eff->pos.x = pl->pos.x;
        eff->pos.y = -99.0f;
        eff->pos.z = pl->pos.z;
        Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
        Hu3DModelAttrReset(eff->mdlId, 0x40000002);
        Hu3DModelAttrReset(eff->mdlId, 1);
        Hu3DMotionTimeSet(eff->mdlId, 0.0f);
        Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    }
}

void fn_1_C0A0(s32 camNo)
{
    M790_JUGEM *jugem = lbl_1_bss_28->jugem[camNo];
    M790_EFF *eff = jugem->mark;

    if (eff && Hu3DMotionEndCheck(eff->mdlId)) {
        Hu3DModelAttrSet(eff->mdlId, 0x40000002);
        Hu3DModelAttrSet(eff->mdlId, 1);
        Hu3DMotionTimeSet(eff->mdlId, 0.0f);
        Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    }
}

void fn_1_C14C(M790_PL *pl)
{
    M790_EFF *eff = pl->mark;

    if (eff && Hu3DMotionEndCheck(eff->mdlId)) {
        Hu3DModelAttrSet(eff->mdlId, 0x40000002);
        Hu3DModelAttrSet(eff->mdlId, 1);
        Hu3DMotionTimeSet(eff->mdlId, 0.0f);
        Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    }
}

M790_EFF *fn_1_C1DC(s32 no)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << GwPlayerConf[no].grpNo;
    eff->unk0 = 1;
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA8001E), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 3);
    Hu3DModelTPLvlSet(eff->mdlId, 1.0f);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DModelAttrSet(eff->mdlId, 0x40000001);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000002);
    eff->pos.x = eff->pos.y = eff->pos.z = 0.0f;
    eff->rot.x = eff->rot.y = eff->pos.z = 0.0f;
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
    return eff;
}

void fn_1_C354(s32 no)
{
    M790_PL *pl = lbl_1_bss_28->pl[no];
    M790_EFF *eff = pl->unkAC;

    if (eff->unk0) {
        eff->unk0 = 0;
        eff->pos.x = pl->pos.x;
        eff->pos.y = -99.0f;
        eff->pos.z = pl->pos.z;
        Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
        Hu3DModelAttrReset(eff->mdlId, 0x40000002);
        Hu3DModelAttrReset(eff->mdlId, 1);
        Hu3DMotionTimeSet(eff->mdlId, 0.0f);
        Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
        if (pl->camBit == 1 || pl->camBit == 4) {
            HuAudFXPlay(0x7DD);
        }
        else {
            HuAudFXPlay(0x7DE);
        }
    }
}

void fn_1_C45C(s32 no)
{
    M790_PL *pl = lbl_1_bss_28->pl[no];
    M790_EFF *eff = pl->unkAC;

    if (Hu3DMotionTimeGet(eff->mdlId) >= 100.0f) {
        Hu3DModelAttrSet(eff->mdlId, 0x40000002);
        Hu3DModelAttrSet(eff->mdlId, 1);
        Hu3DMotionTimeSet(eff->mdlId, 0.0f);
        Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
    }
}

M790_EFF *fn_1_C510(s32 no)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << no;
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80021), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 3);
    Hu3DModelTPLvlSet(eff->mdlId, 1.0f);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000001);
    eff->pos.x = eff->pos.y = eff->pos.z = 0.0f;
    eff->rot.x = eff->rot.y = eff->pos.z = 0.0f;
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
    return eff;
}

void fn_1_C65C(s32 camNo)
{
    M790_THROW *thr = lbl_1_bss_28->throwB[camNo];
    M790_EFF *eff = thr->lite;

    Hu3DModelAttrReset(eff->mdlId, 1);
    Hu3DMotionTimeSet(eff->mdlId, 0.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
}

M790_EFF *fn_1_C6E0(s32 no)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << no;
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80020), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 3);
    Hu3DModelTPLvlSet(eff->mdlId, 1.0f);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000001);
    eff->pos.x = -170.0f;
    eff->pos.y = eff->pos.z = 0.0f;
    eff->rot.x = eff->rot.y = eff->pos.z = 0.0f;
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
    return eff;
}

void fn_1_C838(s32 camNo)
{
    M790_THROW *thr = lbl_1_bss_28->throwB[camNo];
    M790_EFF *eff = thr->eff60;

    Hu3DModelAttrReset(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000001);
    Hu3DMotionTimeSet(eff->mdlId, 0.0f);
    Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
}

M790_EFF *fn_1_C8CC(s32 no)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << no;
    eff->anim = HuSprAnimRead(HuDataReadNum(MP7_DATANUM(0xA80022), HU_MEMNUM_OVL));
    eff->mdlId = Hu3DParticleCreate(eff->anim, 60);
    Hu3DModelPosSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 2);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x4000);
    Hu3DParticleColSet(eff->mdlId, 255, 255, 255);
    Hu3DParticleTPLvlSet(eff->mdlId, 1.0f);
    Hu3DParticleScaleSet(eff->mdlId, 30.0f);
    Hu3DParticleAttrSet(eff->mdlId, 1);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DParticleBlendModeSet(eff->mdlId, 1);
    Hu3DParticleHookSet(eff->mdlId, fn_1_CA44);
    return eff;
}

void fn_1_CA44(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    s32 j = 0;
    s32 i = 0;
    s32 mdlNo = 0;
    HuVecF *pos;
    HU3D_PARTICLE_DATA *data;

    while (modelP != &Hu3DData[mdlNo]) {
        mdlNo++;
    }
    for (i = 0; i < 4; i++) {
        if (mdlNo == lbl_1_bss_28->throwA[i]->lite->mdlId) {
            pos = &lbl_1_bss_28->throwA[i]->pos;
            break;
        }
    }
    if (pos != NULL) {
        if (particleP->count == 0) {
            data = particleP->data;
            for (j = 0; j < particleP->maxCnt; j++, data++) {
                data->time = 0;
                data->parManId = 0;
                data->zRot = 30.0f + (s32)(frand() & 100);
            }
        }
        data = particleP->data;
        for (j = 0; j < particleP->maxCnt; j++, data++) {
            switch (data->time) {
                case 0:
                    data->color.r = 255;
                    data->color.g = 255;
                    data->color.b = 255;
                    data->color.a = 255;
                    data->scale = 0.0f;
                    data->time++;
                    break;
                case 1:
                    if ((s32)frandmod(400) > 370) {
                        data->time++;
                    }
                    break;
                case 2:
                    data->color.r = 255;
                    data->color.g = 255;
                    data->color.b = 255;
                    data->scale = 30.0f;
                    data->pos.x = pos->x;
                    data->pos.y = pos->y;
                    data->pos.z = pos->z;
                    if (lbl_1_bss_28->throwA[i]->time >= 10.0f) {
                        data->pos.x += (s32)frandmod(100) * cos(M_PI * (4.5f * (lbl_1_bss_28->throwA[i]->time - 10.0f)) / 180.0) - 50.0;
                        data->pos.y += (s32)frandmod(100) * sin(M_PI * (4.5f * (lbl_1_bss_28->throwA[i]->time - 10.0f)) / 180.0) - 50.0;
                    }
                    data->time++;
                    break;
                case 3:
                    data->pos.y -= 2.0f;
                    data->zRot += 0.2f;
                    data->color.a = data->color.a - 1.0f;
                    if (data->color.a <= 5.0f) {
                        data->color.a = 0;
                        data->time = 0;
                        if (lbl_1_bss_28->throwA[i]->lite->unk0) {
                            data->time = -1;
                        }
                    }
                    break;
            }
        }
    }
}

void fn_1_CF28(void)
{
    s32 unused = 0;
    OMOBJ *obj;

    OSReport("---------------ItemINIT--------------------\n");
    obj = omAddObjEx(lbl_1_bss_28->objman, 0x106, 0, 0, 6, fn_1_CFAC);
    lbl_1_bss_18 = obj;
    fn_1_D1CC();
    fn_1_DCD0();
    fn_1_E6D0();
}

void fn_1_CFAC(OMOBJ *obj)
{
    s32 i = 0;
    M790_THROW *thr;
    M790_THROWFUNC func;

    for (i = 0; i < 4; i++) {
        thr = lbl_1_bss_28->throwA[i];
        if (thr && thr->func) {
            func = thr->func;
            func(thr);
        }
        Hu3DModelPosSet(thr->hookMdl, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelRotSet(thr->hookMdl, thr->rot.x, thr->rot.y, thr->rot.z);
        Hu3DModelScaleSet(thr->hookMdl, thr->scale.x, thr->scale.y, thr->scale.z);
    }
    for (i = 0; i < 4; i++) {
        thr = lbl_1_bss_28->throwB[i];
        if (thr && thr->func) {
            func = thr->func;
            func(thr);
        }
        Hu3DModelPosSet(thr->lite->mdlId, thr->lite->pos.x, thr->lite->pos.y, thr->lite->pos.z);
        Hu3DModelPosSet(thr->hookMdl, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelPosSet(thr->mdlId, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelRotSet(thr->hookMdl, thr->rot.x, thr->rot.y, thr->rot.z);
        Hu3DModelScaleSet(thr->hookMdl, thr->scale.x, thr->scale.y, thr->scale.z);
    }
    for (i = 0; i < 4; i++) {
        thr = lbl_1_bss_28->hook[i];
        if (thr && thr->func) {
            func = thr->func;
            func(thr);
        }
        Hu3DModelPosSet(thr->hookMdl, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelRotSet(thr->hookMdl, thr->rot.x, thr->rot.y, thr->rot.z);
        Hu3DModelScaleSet(thr->hookMdl, thr->scale.x, thr->scale.y, thr->scale.z);
    }
}

static inline M790_EFF *M790_ThrowEffCreate(s32 i)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << i;
    eff->anim = HuSprAnimRead(HuDataReadNum(MP7_DATANUM(0xA80022), HU_MEMNUM_OVL));
    eff->mdlId = Hu3DParticleCreate(eff->anim, 60);
    Hu3DModelPosSet(eff->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 2);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x4000);
    Hu3DParticleColSet(eff->mdlId, 255, 255, 255);
    Hu3DParticleTPLvlSet(eff->mdlId, 1.0f);
    Hu3DParticleScaleSet(eff->mdlId, 30.0f);
    Hu3DParticleAttrSet(eff->mdlId, 1);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DParticleBlendModeSet(eff->mdlId, 1);
    Hu3DParticleHookSet(eff->mdlId, fn_1_CA44);
    return eff;
}

void fn_1_D1CC(void)
{
    s32 i = 0;
    M790_THROW *thr;
    HU3D_MODELID mdlId;

    for (i = 0; i < 4; i++) {
        thr = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_THROW), HU_MEMNUM_OVL);
        lbl_1_bss_28->throwA[i] = thr;
        memset(thr, 0, sizeof(M790_THROW));
        lbl_1_bss_28->throwA[i]->lite = M790_ThrowEffCreate(i);
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80012), HU_MEMNUM_OVL, HEAP_MODEL));
            thr->hookMdl = mdlId;
        }
        else {
            thr->hookMdl = Hu3DModelLink(mdlId);
        }
        thr->camBit = 1 << i;
        thr->func = NULL;
        thr->pos.x = 0.0f;
        thr->pos.y = 0.0f;
        thr->pos.z = 0.0f;
        thr->rot.x = 0.0f;
        thr->rot.y = 180.0f;
        thr->rot.z = 90.0f;
        thr->scale.x = 1.0f;
        thr->scale.y = 1.0f;
        thr->scale.z = 1.0f;
        Hu3DModelCameraSet(thr->hookMdl, (u16)thr->camBit);
        Hu3DModelAttrSet(thr->hookMdl, 0x4000);
        Hu3DModelLayerSet(thr->hookMdl, 2);
        Hu3DModelPosSet(thr->hookMdl, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelRotSet(thr->hookMdl, thr->rot.x, thr->rot.y, thr->rot.z);
    }
}

void fn_1_D4E4(M790_THROW *thr)
{
    s32 unused1 = 0;
    s32 unused2 = 0;

    switch (thr->mode) {
        case 0:
            thr->dir.x = (thr->goal.x - thr->pos.x) / 50.0f;
            thr->dir.z = (thr->goal.z - thr->pos.z) / 50.0f;
            thr->time = 0.0f;
            thr->mode++;
            break;
        case 1:
            if (thr->time <= 50.0f) {
                thr->pos.x += thr->dir.x;
                thr->pos.z += thr->dir.z;
            }
            thr->vy -= 0.4f;
            thr->dir.y = 10.0f + thr->vy;
            thr->pos.y += thr->dir.y;
            thr->rot.z += -1.8f;
            if (thr->rot.y < 0.0f) {
                thr->rot.y = 0.0f;
            }
            if (thr->rot.z < 0.0f) {
                thr->rot.z = 0.0f;
            }
            if (thr->time > 90.0f || thr->unk4) {
                thr->pos.x = thr->pos.y = thr->pos.z = 0.0f;
                thr->time = 0.0f;
                thr->unk4 = 0;
                thr->mode++;
            }
            break;
        case 2:
            thr->func = NULL;
            thr->mode = 0;
            thr->time = 0.0f;
            thr->vy = 0.0f;
            break;
    }
    thr->time += 1.0f;
}

void fn_1_D718(M790_THROW *thr)
{
    s32 unused1 = 0;
    s32 unused2 = 0;

    switch (thr->mode) {
        case 0:
            thr->dir.x = (thr->goal.x - thr->pos.x) / 50.0f;
            thr->dir.y = 0.0f;
            thr->vy = 0.0f;
            thr->dir.z = (thr->goal.z - thr->pos.z) / 50.0f;
            thr->time = 0.0f;
            thr->mode++;
            break;
        case 1:
            if (thr->time <= 50.0f) {
                thr->pos.x += thr->dir.x;
                thr->pos.z += thr->dir.z;
            }
            thr->vy -= 0.35f;
            thr->dir.y = 10.0f + thr->vy;
            thr->pos.y += thr->dir.y;
            if (thr->time > 90.0f || thr->unk4) {
                thr->time = 0.0f;
                thr->unk4 = 0;
                thr->mode++;
            }
            break;
        case 2:
            thr->func = NULL;
            thr->mode = 0;
            thr->time = 0.0f;
            thr->vy = 0.0f;
            break;
    }
    thr->time += 1.0f;
}

void fn_1_D8EC(M790_THROW *thr)
{
    switch (thr->mode) {
        case 0:
            thr->dir.x = 10.0f;
            thr->dir.y = (100.0f - thr->pos.y) / 20.0f;
            thr->dir.z = -thr->pos.z / 20.0f;
            if (thr->time > 10.0f) {
                thr->mode++;
            }
            break;
        case 1:
            thr->rot.y += 18.0f;
            thr->rot.z += 9.0f;
            if (thr->rot.y >= 180.0f) {
                thr->rot.y = 180.0f;
            }
            if (thr->rot.z >= 90.0f) {
                thr->rot.z = 90.0f;
            }
            thr->pos.x += thr->dir.x;
            thr->pos.y += thr->dir.y;
            thr->pos.z += thr->dir.z;
            if (thr->pos.x > 5700.0f) {
                thr->pos.x = 5700.0f;
            }
            if (thr->time > 20.0f) {
                thr->scale.x -= 0.1f;
                thr->scale.y -= 0.1f;
                thr->scale.z -= 0.1f;
            }
            if (thr->time > 30.0f) {
                thr->mode++;
            }
            break;
        case 2:
            Hu3DModelAttrSet(thr->hookMdl, 1);
            Hu3DModelAttrSet(thr->shadowMdl, 1);
            thr->unk4 = 1;
            thr->mode = 0;
            thr->time = 0.0f;
            thr->func = NULL;
            thr->vy = 0.0f;
            break;
    }
    thr->time += 1.0f;
}

void fn_1_DB88(M790_THROW *thr)
{
    thr->vy -= 1.1f;
    thr->dir.y = 20.0f + thr->vy;
    thr->pos.y += thr->dir.y;
    if (thr->pos.y < thr->goal.y - 50.0f && thr->time > 30.0f) {
        thr->pos.y = thr->goal.y - 50.0f;
    }
    if (thr->time <= 35.0f) {
        thr->pos.x += thr->dir.x / 35.0f;
        thr->pos.z += thr->dir.z / 35.0f;
    }
    if (thr->time > 100.0f) {
        thr->func = NULL;
        thr->time = 0.0f;
        thr->vy = 0.0f;
    }
    thr->time += 1.0f;
}

static inline M790_EFF *M790_ThrowLiteCreate(s32 i)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << i;
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80021), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 3);
    Hu3DModelTPLvlSet(eff->mdlId, 1.0f);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000001);
    eff->pos.x = eff->pos.y = eff->pos.z = 0.0f;
    eff->rot.x = eff->rot.y = eff->pos.z = 0.0f;
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
    return eff;
}

static inline M790_EFF *M790_ThrowEff2Create(s32 i)
{
    M790_EFF *eff = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_EFF), HU_MEMNUM_OVL);

    memset(eff, 0, sizeof(M790_EFF));
    eff->camBit = 1 << i;
    eff->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80020), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(eff->mdlId, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(eff->mdlId, 3);
    Hu3DModelTPLvlSet(eff->mdlId, 1.0f);
    Hu3DModelCameraSet(eff->mdlId, (u16)eff->camBit);
    Hu3DModelAttrSet(eff->mdlId, 1);
    Hu3DModelAttrSet(eff->mdlId, 0x40000001);
    eff->pos.x = -170.0f;
    eff->pos.y = eff->pos.z = 0.0f;
    eff->rot.x = eff->rot.y = eff->pos.z = 0.0f;
    Hu3DModelPosSet(eff->mdlId, eff->pos.x, eff->pos.y, eff->pos.z);
    Hu3DModelRotSet(eff->mdlId, eff->rot.x, eff->rot.y, eff->rot.z);
    return eff;
}

void fn_1_DCD0(void)
{
    s32 i = 0;
    M790_THROW *thr;
    HU3D_MODELID hookMdl;
    HU3D_MODELID mdlId;

    for (i = 0; i < 4; i++) {
        thr = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_THROW), HU_MEMNUM_OVL);
        lbl_1_bss_28->throwB[i] = thr;
        memset(thr, 0, sizeof(M790_THROW));
        if (i == 0) {
            hookMdl = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80014), HU_MEMNUM_OVL, HEAP_MODEL));
            thr->hookMdl = hookMdl;
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80013), HU_MEMNUM_OVL, HEAP_MODEL));
            thr->mdlId = mdlId;
        }
        else {
            thr->hookMdl = Hu3DModelLink(hookMdl);
            thr->mdlId = Hu3DModelLink(mdlId);
        }
        lbl_1_bss_28->throwB[i]->lite = M790_ThrowLiteCreate(i);
        Hu3DModelHookSet(thr->hookMdl, "hook_lite", lbl_1_bss_28->throwB[i]->lite->mdlId);
        lbl_1_bss_28->throwB[i]->eff60 = M790_ThrowEff2Create(i);
        thr->camBit = 1 << i;
        thr->func = NULL;
        thr->pos.x = 0.0f;
        thr->pos.y = 0.0f;
        thr->pos.z = 0.0f;
        thr->rot.x = 0.0f;
        thr->rot.y = 0.0f;
        thr->rot.z = 0.0f;
        thr->scale.x = 1.0f;
        thr->scale.y = 1.0f;
        thr->scale.z = 1.0f;
        Hu3DModelCameraSet(thr->mdlId, (u16)thr->camBit);
        Hu3DModelCameraSet(thr->hookMdl, (u16)thr->camBit);
        Hu3DModelAttrSet(thr->hookMdl, 0x4000);
        Hu3DModelAttrSet(thr->mdlId, 0x4000);
        Hu3DModelAttrSet(thr->mdlId, 1);
        Hu3DModelLayerSet(thr->hookMdl, 2);
        Hu3DModelLayerSet(thr->mdlId, 2);
        Hu3DModelPosSet(thr->hookMdl, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelRotSet(thr->hookMdl, thr->rot.x, thr->rot.y, thr->rot.z);
        Hu3DModelPosSet(thr->mdlId, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelRotSet(thr->mdlId, thr->rot.x, thr->rot.y, thr->rot.z);
    }
}

void fn_1_E1C0(M790_THROW *thr)
{
    switch (thr->mode) {
        case 0:
            thr->dir.x = (thr->goal.x - thr->pos.x) / 50.0f;
            thr->dir.z = (thr->goal.z - thr->pos.z) / 50.0f;
            thr->dir.y = 0.0f;
            thr->vy = 0.0f;
            thr->mode++;
            break;
        case 1:
            thr->vy -= 0.8f;
            thr->dir.y = 20.0f + thr->vy;
            thr->pos.y += thr->dir.y;
            if (thr->time <= 50.0f) {
                thr->pos.x += thr->dir.x;
                thr->pos.z += thr->dir.z;
            }
            if (thr->time > 60.0f || thr->unk4) {
                thr->pos.x = thr->pos.y = thr->pos.z = 0.0f;
                thr->time = 0.0f;
                thr->unk4 = 0;
                thr->mode++;
            }
            break;
        case 2:
            if (thr->time > 30.0f) {
                thr->time = 0.0f;
                thr->func = NULL;
                thr->mode = 0;
                thr->vy = 0.0f;
            }
            break;
    }
    thr->time += 1.0f;
}

void fn_1_E39C(M790_THROW *thr)
{
    s32 unused1 = 0;
    s32 unused2 = 0;

    switch (thr->mode) {
        case 0:
            thr->dir.x = (thr->goal.x - thr->pos.x) / 50.0f;
            thr->dir.y = 0.0f;
            thr->vy = 0.0f;
            thr->dir.z = (thr->goal.z - thr->pos.z) / 50.0f;
            thr->time = 0.0f;
            thr->mode++;
            break;
        case 1:
            if (thr->time <= 50.0f) {
                thr->pos.x += thr->dir.x;
                thr->pos.z += thr->dir.z;
            }
            thr->vy -= 0.4f;
            thr->dir.y = 10.0f + thr->vy;
            thr->pos.y += thr->dir.y;
            if (thr->time > 90.0f || thr->unk4) {
                thr->pos.x = thr->pos.y = thr->pos.z = 0.0f;
                thr->time = 0.0f;
                thr->unk4 = 0;
                thr->mode++;
            }
            break;
        case 2:
            thr->func = NULL;
            thr->mode = 0;
            thr->time = 0.0f;
            thr->vy = 0.0f;
            break;
    }
    thr->time += 1.0f;
}

void fn_1_E588(M790_THROW *thr)
{
    thr->vy -= 1.1f;
    thr->dir.y = 20.0f + thr->vy;
    thr->pos.y += thr->dir.y;
    if (thr->pos.y < thr->goal.y - 75.0f && thr->time > 30.0f) {
        thr->pos.y = thr->goal.y - 75.0f;
    }
    if (thr->time <= 35.0f) {
        thr->pos.x += thr->dir.x / 35.0f;
        thr->pos.z += thr->dir.z / 35.0f;
    }
    if (thr->time > 100.0f) {
        thr->func = NULL;
        thr->time = 0.0f;
        thr->vy = 0.0f;
    }
    thr->time += 1.0f;
}

void fn_1_E6D0(void)
{
    s32 i = 0;
    M790_THROW *thr;
    HU3D_MODELID mdlId;

    for (i = 0; i < 4; i++) {
        thr = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M790_THROW), HU_MEMNUM_OVL);
        lbl_1_bss_28->hook[i] = thr;
        memset(thr, 0, sizeof(M790_THROW));
        if (i == 0) {
            mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(MP7_DATANUM(0xA80015), HU_MEMNUM_OVL, HEAP_MODEL));
            thr->hookMdl = mdlId;
        }
        else {
            thr->hookMdl = Hu3DModelLink(mdlId);
        }
        thr->camBit = 1 << i;
        thr->func = NULL;
        thr->pos.x = 5800.0f;
        thr->pos.y = 0.0f;
        thr->pos.z = 0.0f;
        thr->rot.x = 0.0f;
        thr->rot.y = 0.0f;
        thr->rot.z = 0.0f;
        thr->scale.x = 1.0f;
        thr->scale.y = 1.0f;
        thr->scale.z = 1.0f;
        Hu3DModelHookSet(thr->hookMdl, "hook_j", lbl_1_bss_28->throwB[i]->hookMdl);
        Hu3DModelCameraSet(thr->hookMdl, (u16)thr->camBit);
        Hu3DModelLayerSet(thr->hookMdl, 2);
        Hu3DModelAttrSet(thr->hookMdl, 0x4000);
        Hu3DModelAttrSet(thr->hookMdl, 0x40000002);
        Hu3DModelPosSet(thr->hookMdl, thr->pos.x, thr->pos.y, thr->pos.z);
        Hu3DModelRotSet(thr->hookMdl, thr->rot.x, thr->rot.y, thr->rot.z);
    }
}

float fn_1_E8C0(float a, float b, float c)
{
    float t = (b - a) / (c - a);

    if (t > 1.0f) {
        t = 1.0f;
    }
    return t * t;
}
