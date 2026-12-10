// Recovered from c_cockpit.cpp: Colosseum_Ext_Cockpit at 0x1fe3c0, 10684 bytes.
// DeepSeek rewrite: duplicated disp_size width expression in the call, x_hosei4 as the third digit-loop accumulator, dead pGauge/pPl as statue-array bases

// Colosseum_Ext_Cockpit at 0x1fe3c0, 10684 bytes (c_cockpit.cpp).

#ifndef RECOVERED_COLOSSEUM_EXT_COCKPIT_CPP
#define RECOVERED_COLOSSEUM_EXT_COCKPIT_CPP

#include "include/vu0.h"

class classANM_SPR;
class classCOLOSSEUM;
class classPAD;
class classWORK_MAN;

struct GAUGE_PARAM {
    unsigned char mType;            // +0x00
};

class classGAUGE {
public:
    GAUGE_PARAM * mpParam;          // +0x00
    unsigned char _pad_4[0x7a - 4];
    unsigned char mUse;             // +0x7a
    unsigned char _pad_7b[0x88 - 0x7b];
};

class classCOCKPIT {
public:
    unsigned char _pad_0[0x2bc];
    classGAUGE mGauge[4];           // +0x2bc
};

class classCHARACTER {
public:
    unsigned char mBe_flag;         // +0x000
    unsigned char mGroup;           // +0x001
    unsigned char mId;              // +0x002
    unsigned char _pad_3[0x11 - 3];
    unsigned char mNo;              // +0x011
    unsigned char _pad_12[0x380 - 0x12];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x450 - 0x384];
    unsigned char mKind;            // +0x450
    unsigned char _pad_451[0x6c2 - 0x451];
    unsigned char mPad_no;          // +0x6c2
};

class classPLAYER : public classCHARACTER {
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST * mpNext;
    classCHARACTER * mpWork;
};

struct COLOSSEUM_WORK {
    unsigned char _pad_0[0x1b];
    signed char mStart;             // +0x1b
};

extern int DAT_004b1c94 __attribute__((section(".sdata")));
extern int DAT_004b1c98 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1c8c __attribute__((section(".sdata")));
extern classCHARACTER * DAT_004b1c90 __attribute__((section(".sdata")));
extern unsigned int DAT_004bd2f4;
extern classPAD DAT_004bc400;
extern classANM_SPR DAT_00500aac;
extern classANM_SPR DAT_004ffb00;
extern classANM_SPR DAT_00502a04;
extern signed char DAT_004411c0[];
extern GAUGE_PARAM DAT_004411d8;
extern unsigned short DAT_00503ab0[12];
extern unsigned short DAT_00503ad0[12];
extern COLOSSEUM_WORK DAT_0055f830;
extern classCOCKPIT DAT_004ff610;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ec270;
extern WORK_MAN_LIST * DAT_004e69e8;
extern unsigned char DAT_00551402;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern classWORK_MAN DAT_004e69e0;

#define test_x DAT_004b1c94
#define test_y DAT_004b1c98
#define partner_gauge DAT_004b1c8c
#define pChr_old DAT_004b1c90
#define tremor_flag DAT_00503ad0
#define old_statue_life DAT_00503ab0
#define Cockpit DAT_004ff610

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void vib_set_large(classPAD *, int, unsigned char, unsigned char, unsigned short);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" classCHARACTER * team_battle_sub_get(COLOSSEUM_WORK *, int);
extern "C" void init(classGAUGE *, GAUGE_PARAM *, int, int);
extern "C" unsigned int move00_normal_gauge(classGAUGE *, int);
extern "C" unsigned int move01_inc_repeat_gauge(classGAUGE *, int);
extern "C" unsigned int move02_dec_repeat_gauge(classGAUGE *, int);
extern "C" void Clear_mem(unsigned int *, unsigned int *);
extern "C" int get_spr_gp_size(classANM_SPR *, int *, unsigned int, unsigned int, int);

#define RAND_STEP() \
    (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

#define DEGIT(v) ((v) ? (v) + 25 : 35)

static inline int degit_no(int v)
{
    return v ? v + 25 : 35;
}

static inline int language_sub(void)
{
    if (DAT_00551404 == 2) return 1;
    return DAT_00551404;
}
static inline unsigned char language_get(void)
{
    int lang;
    if (!DAT_0055140f) lang = language_sub();
    else lang = 2;
    return lang;
}

static inline classCHARACTER * statue_get(unsigned char no)
{
    WORK_MAN_LIST * pList;
    classCHARACTER * pChr;

    for (pList = DAT_004e69e8; pList; pList = pList->mpNext) {
        pChr = pList->mpWork;
        if (pChr->mId == 15) {
            if (no != 255) {
                if (pChr->mNo == no) return pChr;
            } else {
                return pChr;
            }
        }
    }
    return 0;
}

#define SCORE_DEGIT(val, X, Y, Z, RGB)                                                      \
    tmp = DEGIT(val);                                                                       \
    if (disp_on_flag) {                                                                     \
        spr_gp_disp(&DAT_004ffb00, tmp, 20, ((X) + disp_on_flag * 13) << 4, Y, Z, 2, RGB, 256, 256, 0); \
        disp_on_flag++;                                                                     \
    } else if (tmp != 35) {                                                                 \
        spr_gp_disp(&DAT_004ffb00, tmp, 20, ((X) + disp_on_flag * 13) << 4, Y, Z, 2, RGB, 256, 256, 0); \
        disp_on_flag++;                                                                     \
    }

#define SCORE_DISP(val, X, Y, Z, RGB)                                                       \
    disp_on_flag = 0;                                                                       \
    SCORE_DEGIT(val / 100000, X, Y, Z, RGB)                                                 \
    SCORE_DEGIT((unsigned char)(val / 10000 % 10), X, Y, Z, RGB)                            \
    SCORE_DEGIT((unsigned char)(val / 1000 % 10), X, Y, Z, RGB)                             \
    SCORE_DEGIT((unsigned char)(val / 100 % 10), X, Y, Z, RGB)                              \
    SCORE_DEGIT((unsigned char)(val / 10 % 10), X, Y, Z, RGB)                               \
    spr_gp_disp(&DAT_004ffb00, DEGIT((unsigned char)(val % 10)), 20, ((X) + disp_on_flag * 13) << 4, Y, Z, 2, RGB, 256, 256, 0);

static inline void gauge_ctrl(classGAUGE * pGauge, int life)
{
    if (!(DAT_004ea170 & 0x8000)) {
        switch (pGauge->mpParam->mType) {
        case 0:
            move00_normal_gauge(pGauge, life);
            break;
        case 1:
            move01_inc_repeat_gauge(pGauge, life);
            break;
        case 2:
            move02_dec_repeat_gauge(pGauge, life);
            break;
        }
    }
}

void Colosseum_Ext_Cockpit(unsigned char disp_mode, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    int x_hosei;
    unsigned char minute;
    unsigned char second;
    unsigned int tmp;
    unsigned char disp_on_flag;
    classCHARACTER * pChr;
    classGAUGE * pGauge;
    unsigned char i;
    int y_hosei;
    int x_hosei2;
    int x_hosei3;
    int x_hosei4;
    unsigned int rgb;
    classPLAYER * pPl;
    sceVu0IVECTOR size_tmp;
    unsigned char degit_size[4][2];
    unsigned int disp_size;
    unsigned char alpha;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (DAT_004bd2f4 & 0x80) test_x--;
    if (DAT_004bd2f4 & 0x20) test_x++;
    if (DAT_004bd2f4 & 0x10) test_y--;
    if (DAT_004bd2f4 & 0x40) test_y++;
    if (DAT_004ea16c & 0x40000000) return;
    if (DAT_004ea16c & 0x4000) return;
    switch (disp_mode) {
    case 0:
        if (arg1 <= arg2) {
            rgb = 0x1010ff;
        } else {
            rgb = 0x7f7f7f;
        }
        switch (arg1) {
        case 299:
        case 239:
        case 179:
        case 119:
        case 59:
            vib_set_large(&DAT_004bc400, pPl->mPad_no, 180, 64, 12);
            break;
        case 1:
            vib_set_large(&DAT_004bc400, pPl->mPad_no, 200, 92, 60);
            break;
        }
        spr_gp_disp(&DAT_00500aac, 290, 20, 3808, 1120, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        if (DAT_00551402 == 2) {
            tmp = (arg1 + 49) / 50 * 50;
            minute = tmp / 3000;
            second = tmp / 50 % 60;
        } else {
            tmp = (arg1 + 59) / 60 * 60;
            minute = tmp / 3600;
            second = tmp / 60 % 60;
        }
        rgb |= 0x80000000;
        spr_gp_disp(&DAT_004ffb00, DEGIT(minute / 10), 20, 3840, (DAT_004411c0[minute / 10] + 45) << 5, 0xfffff9, 2, rgb, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, DEGIT(minute % 10), 20, 4064, (DAT_004411c0[minute % 10] + 45) << 5, 0xfffff9, 2, rgb, 256, 256, 0);
        spr_gp_disp(&DAT_00500aac, 283, 20, 4064, 1440, 0xfffff9, 2, rgb, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, DEGIT(second / 10), 20, 4416, (DAT_004411c0[second / 10] + 45) << 5, 0xfffff9, 2, rgb, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, DEGIT(second % 10), 20, 4640, (DAT_004411c0[second % 10] + 45) << 5, 0xfffff9, 2, rgb, 256, 256, 0);
        break;
    case 1:
        switch (language_get()) {
        case 1:
            x_hosei3 = 9;
            x_hosei4 = 70;
            break;
        case 2:
            x_hosei4 = x_hosei3 = 28;
            break;
        case 4:
            x_hosei3 = 37;
            x_hosei4 = 28;
            break;
        case 5:
            x_hosei4 = x_hosei3 = 28;
            break;
        case 6:
            x_hosei3 = 76;
            x_hosei4 = 28;
            break;
        case 7:
            x_hosei3 = 66;
            x_hosei4 = 19;
            break;
        case 8:
            x_hosei4 = x_hosei3 = 28;
            break;
        }
        if (language_get() == 1) {
            spr_gp_disp(&DAT_004ffb00, 148, 20, x_hosei4 << 4, 6496, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        } else {
            spr_gp_disp(&DAT_00500aac, 293, 20, x_hosei4 << 4, 6496, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        }
        SCORE_DISP(arg1, x_hosei3 + 123, 6496, 0xfffff9, 0x807f7f7f)
        break;
    case 2:
        switch (language_get()) {
        case 1:
        case 2:
            x_hosei = 3;
            y_hosei = 2;
            x_hosei3 = 28;
            break;
        case 4:
            x_hosei = 4;
            y_hosei = -12;
            x_hosei3 = 37;
            break;
        case 5:
            y_hosei = x_hosei = -8;
            x_hosei3 = 28;
            break;
        case 6:
            x_hosei = 51;
            y_hosei = 25;
            x_hosei3 = 76;
            break;
        case 7:
            x_hosei = 0;
            y_hosei = 10;
            x_hosei3 = 55;
            break;
        case 8:
            x_hosei = 3;
            y_hosei = 2;
            x_hosei3 = 28;
            break;
        }
        if (arg1 > 99) arg1 = 99;
        if (arg2 > 99) arg2 = 99;
        spr_gp_disp(&DAT_00500aac, 291, 20, (x_hosei + 28) << 4, 6176, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, DEGIT(arg1 / 10), 20, (x_hosei3 + 120) << 4, 6176, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, DEGIT(arg1 % 10), 20, (x_hosei3 + 134) << 4, 6176, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
        spr_gp_disp(&DAT_00500aac, 292, 20, (y_hosei + 41) << 4, 6496, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, DEGIT(arg2 / 10), 20, (x_hosei3 + 120) << 4, 6496, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
        spr_gp_disp(&DAT_004ffb00, DEGIT(arg2 % 10), 20, (x_hosei3 + 134) << 4, 6496, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
        break;
    case 3:
        switch (language_get()) {
        case 1:
            x_hosei = 44;
            y_hosei = 41;
            x_hosei3 = 18;
            x_hosei4 = 79;
            break;
        case 2:
            x_hosei = 3;
            y_hosei = 2;
            x_hosei4 = x_hosei3 = 28;
            break;
        case 4:
            x_hosei = 4;
            y_hosei = -12;
            x_hosei3 = 37;
            x_hosei4 = 28;
            break;
        case 5:
            y_hosei = x_hosei = -8;
            x_hosei4 = x_hosei3 = 28;
            break;
        case 6:
            x_hosei = 43;
            y_hosei = 15;
            x_hosei3 = 76;
            x_hosei4 = 28;
            break;
        case 7:
            x_hosei = 12;
            y_hosei = -4;
            x_hosei3 = 66;
            x_hosei4 = 19;
            break;
        case 8:
            x_hosei = 3;
            y_hosei = 2;
            x_hosei4 = x_hosei3 = 28;
            break;
        }
        if (arg2 > 99) arg2 = 99;
        if (arg3 > 99) arg3 = 99;
        if (language_get() == 1) {
            spr_gp_disp(&DAT_004ffb00, 146, 20, (x_hosei + 28) << 4, 5856, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg2 / 10), 20, (x_hosei3 + 123) << 4, 5856, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg2 % 10), 20, (x_hosei3 + 137) << 4, 5856, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, 147, 20, (y_hosei + 41) << 4, 6176, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg3 / 10), 20, (x_hosei3 + 123) << 4, 6176, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg3 % 10), 20, (x_hosei3 + 137) << 4, 6176, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
            x_hosei2 = 2;
            spr_gp_disp(&DAT_004ffb00, 148, 20, x_hosei4 << 4, 6560, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        } else {
            spr_gp_disp(&DAT_00500aac, 291, 20, (x_hosei + 28) << 4, 5856, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg2 / 10), 20, (x_hosei3 + 123) << 4, 5856, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg2 % 10), 20, (x_hosei3 + 137) << 4, 5856, 0xfffff9, 2, 0x80ff6060, 256, 256, 0);
            spr_gp_disp(&DAT_00500aac, 292, 20, (y_hosei + 41) << 4, 6176, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg3 / 10), 20, (x_hosei3 + 123) << 4, 6176, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
            spr_gp_disp(&DAT_004ffb00, DEGIT(arg3 % 10), 20, (x_hosei3 + 137) << 4, 6176, 0xfffff9, 2, 0x806060ff, 256, 256, 0);
            x_hosei2 = 2;
            spr_gp_disp(&DAT_00500aac, 293, 20, x_hosei4 << 4, 6560, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        }
        SCORE_DISP(arg1, x_hosei3 + 123, (x_hosei2 + 203) << 5, 0xfffff9, 0x807f7f7f)
        break;
    case 4:
        if (!DAT_0055f830.mStart) {
            for (i = 0; i < 12; i++) {
                old_statue_life[i] = 0;
                tremor_flag[i] = 0;
            }
        }
        pChr = team_battle_sub_get(&DAT_0055f830, 0);
        if (pChr) {
            if (!partner_gauge) {
                for (i = 1; i < 4; i++) {
                    if (!Cockpit.mGauge[i].mUse) break;
                }
                if (i == 4) break;
                init(&Cockpit.mGauge[i], &DAT_004411d8, pChr->mLife, pChr->mLife_max);
                partner_gauge = i;
            }
            spr_gp_disp(&DAT_00500aac, 297, 20, 448, 6496, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
            gauge_ctrl(&Cockpit.mGauge[partner_gauge], pChr->mLife);
        } else if (pChr_old) {
            pGauge = &Cockpit.mGauge[partner_gauge];
            Clear_mem((unsigned int *)pGauge, (unsigned int *)(pGauge + 1));
        }
        if (pChr_old != pChr) partner_gauge = 0;
        pChr_old = pChr;
        {
        int x4;
        int x3;
        i = 0;
        if (i < arg1) {
        pGauge = (classGAUGE *)old_statue_life;
        pPl = (classPLAYER *)tremor_flag;
        x4 = 36;
        x3 = 36;
        do {
            pChr = statue_get(i);
            if (!pChr) goto next;
            if (pChr->mLife != ((unsigned short *)pGauge)[i] && DAT_0055f830.mStart) ((unsigned short *)pPl)[i] = 30;
            if (((unsigned short *)pPl)[i]) {
                x_hosei = ((RAND_STEP() >> 3) & 7) - 4;
                x_hosei2 = ((RAND_STEP() >> 5) & 4) - 2;
                ((unsigned short *)pPl)[i]--;
            } else {
                x_hosei = 0;
                x_hosei2 = 0;
            }
            if (pChr->mKind == 5) {
                spr_gp_disp(&DAT_004ffb00, 92, 20, (x_hosei + x4) << 4, (x_hosei2 + 166) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
                x4 += 16;
            } else {
                spr_gp_disp(&DAT_004ffb00, 91, 20, (x_hosei + x3) << 4, (x_hosei2 + 186) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
                x3 += 16;
            }
            ((unsigned short *)pGauge)[i] = pChr->mLife;
        next:;
        } while (++i < arg1);
        }
        }
        break;
    case 5:
        if (arg1 < 42) {
            if (arg1 > 30) {
                alpha = 128 - (42 - arg1) * 10;
                disp_size = 256;
            } else {
                alpha = 0;
                disp_size = 256;
            }
        } else if (arg1 > 146) {
            alpha = (150 - arg1) << 5;
            disp_size = (arg1 - 146) * 50 + 256;
        } else {
            alpha = 128;
            disp_size = 256;
        }
        spr_gp_disp(&DAT_00502a04, 257, 20, 4096, 3584, 0xfffff9, 2, (alpha << 24) | 0x7f7f7f, disp_size, disp_size, 0);
        break;
    case 6:
        switch (language_get()) {
        case 1:
        case 2:
            x_hosei3 = 0;
            break;
        case 4:
            x_hosei3 = 9;
            break;
        case 5:
            x_hosei3 = 9;
            break;
        case 6:
            x_hosei3 = 9;
            break;
        case 7:
            x_hosei3 = 11;
            break;
        case 8:
            x_hosei3 = 0;
            break;
        }
        if (arg2 > 9999) arg2 = 9999;
        for (i = 0; i < 4; i++) {
            degit_size[i][0] = arg2 % 10;
            get_spr_gp_size(&DAT_004ffb00, size_tmp, DEGIT(degit_size[i][0]), 0, -1);
            degit_size[i][1] = size_tmp[2];
            arg2 /= 10;
        }
        get_spr_gp_size(&DAT_00502a04, size_tmp, 254, 0, -1);
        size_tmp[2] += x_hosei3 + 6;
        disp_size = 0;
        for (i = 4; i > 0;) {
            i--;
            if (degit_size[i][0] || disp_size) disp_size += degit_size[i][1];
        }
        x_hosei3 = 256 - (disp_size = disp_size + size_tmp[2]) / 2;
        spr_gp_disp(&DAT_00502a04, 254, 20, (256 - disp_size / 2) << 4, (size_tmp[3] / 4 + 112) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        for (i = 4, x_hosei4 = 0; i > 0;) {
            i--;
            tmp = degit_size[i][0];
            if (tmp || x_hosei4) {
                spr_gp_disp(&DAT_004ffb00, DEGIT(tmp), 20, (x_hosei3 + size_tmp[2] + x_hosei4) << 4, (size_tmp[3] / 4 + 112) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
                x_hosei4 += degit_size[i][1];
            }
        }
        break;
    case 7:
        if (arg1 > 90) {
            alpha = 128;
            disp_size = 256;
        } else if (arg1 > 12) {
            alpha = 128;
            disp_size = 256;
        } else {
            alpha = 128 - (12 - arg1) * 10;
            disp_size = (12 - arg1) * 30 + 256;
        }
        spr_gp_disp(&DAT_00502a04, 255, 20, 4096, 3584, 0xfffff9, 2, (alpha << 24) | 0x7f7f7f, disp_size, disp_size, 0);
        break;
    case 8:
        get_spr_gp_size(&DAT_00502a04, size_tmp, 255, 0, -1);
        spr_gp_disp(&DAT_00502a04, 258, 20, (256 - size_tmp[2] / 2) << 4, (size_tmp[3] / 4 + 112) << 5, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        break;
    case 9:
        switch (language_get()) {
        case 1:
        case 2:
            x_hosei4 = 0;
            x_hosei3 = 0;
            break;
        case 4:
            x_hosei4 = -5;
            x_hosei3 = 23;
            break;
        case 5:
            x_hosei4 = 0;
            x_hosei3 = 0;
            break;
        case 6:
            x_hosei4 = 0;
            x_hosei3 = 0;
            break;
        case 7:
            x_hosei4 = -6;
            x_hosei3 = 11;
            break;
        case 8:
            x_hosei4 = 0;
            x_hosei3 = 0;
            break;
        }
        spr_gp_disp(&DAT_00500aac, 303, 20, (x_hosei4 + 28) << 4, 6176, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        SCORE_DISP(arg1, x_hosei3 + 93, 6176, 0xfffff9, 0x807f7f7f)
        break;
    }
}

#endif
