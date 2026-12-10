// Recovered from c_audience.cpp: move at 0x1fca30, 2480 bytes.
// Fable clean C

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

#include "include/vu0.h"

class classCOCKPIT;
class classSAVEDATA;
class classAUDIENCE;

struct AUD_CHAR {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char _pad_3[0x382 - 3];
    short m382;
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    AUD_CHAR *pChar;
};

struct AUD_ITEM {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;     // +0x20
    unsigned long mCondition_old; // +0x28
    unsigned char _pad_30[0x51c - 0x30];
    AUD_ITEM *m51c;
    unsigned char _pad_520[4];
    AUD_ITEM *m524;
};

struct WORK_MAN_HEAD {
    WORK_MAN_LIST *mpList[16];
};

struct AUDIENCE_SE {
    unsigned int m0;
    unsigned int m4;
    unsigned long m8;
    unsigned long m10;
};

struct AUDIENCE_TBL {
    int m0;
    int m4;
};

struct AUDIENCE_WORK {
    unsigned char m0;
    unsigned char m1;
    unsigned char _pad_2[0x30 - 2];
    unsigned long m40;
    unsigned char _pad_38[0x60 - 0x38];
};

typedef void (*AUD_FUNC)(AUDIENCE_WORK *);

extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004be304;
extern AUDIENCE_TBL DAT_0043fb10;
extern AUDIENCE_TBL DAT_004400e0;
extern AUDIENCE_TBL DAT_004406b0;
extern WORK_MAN_HEAD DAT_004e69e0;
extern AUD_FUNC DAT_00441100[];
extern classSAVEDATA DAT_00551c00;
extern int DAT_004bd2ec;
extern AUD_ITEM *DAT_0055f91c;
extern short DAT_00560414;
extern int DAT_00552660;
extern int DAT_00552664;
extern unsigned char DAT_005528c2;
extern unsigned char DAT_004be318;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00552656;
extern classCOCKPIT DAT_004ff610;

extern "C" int control(classAUDIENCE *);
extern "C" int one_shot_control(classAUDIENCE *);
extern "C" int one_shot_loop_control(classAUDIENCE *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void Se_kill(unsigned int, unsigned int);
extern "C" int flower_control(classAUDIENCE *);
extern "C" int blur_control(classAUDIENCE *);
extern "C" classPLAYER * get_pl_work_adr(WORK_MAN_HEAD *, int, void *);
extern "C" int get_career(classSAVEDATA *, int);
extern "C" int set_career(classSAVEDATA *, int, int);
extern "C" unsigned char salvo_rank_check(classAUDIENCE *, unsigned short, int);
extern "C" int level_disp_move(classCOCKPIT *, int, int, int, int, int);

#define TRG(cur, old, m) (((cur) & (m)) & ~((old) & (m)))

static inline classPLAYER *get_pl(void)
{
    return get_pl_work_adr(&DAT_004e69e0, 0, 0);
}

static inline unsigned long pl_cond(unsigned long m)
{
    return get_pl()->mCondition & m;
}

static inline unsigned long pl_cond_old(unsigned long m)
{
    return get_pl()->mCondition_old & m;
}

static inline unsigned long trg(unsigned long c, unsigned long o) { return c & ~o; }
static inline unsigned long trg3(unsigned long o, unsigned long c) { return c & ~o; }
static inline unsigned long trg2(unsigned long c, unsigned long o, unsigned long m) { return (c & m) & ~(o & m); }
static inline int em_exist(unsigned char id)
{
    WORK_MAN_LIST *pList;
    AUD_CHAR *p;
    for (pList = DAT_004e69e0.mpList[4]; pList; pList = pList->next) {
        p = pList->pChar;
        if ((p->m0 & 2) && p->m382 > 0 && p->m2 == id) return 1;
    }
    return 0;
}

static inline int pl_hold(unsigned char id)
{
    classPLAYER *pPl = get_pl();
    if (pPl == 0) return 0;
    if (pPl->m51c && pPl->m51c->m2 == id) return 1;
    if (pPl->m524 && pPl->m524->m2 == id) return 1;
    return 0;
}

static inline void career_max(int no, int v)
{
    if (get_career(&DAT_00551c00, no) < v) set_career(&DAT_00551c00, no, v);
}

class classAUDIENCE {
public:
    unsigned long mFlag;            // +0x0
    unsigned char _pad_8[8];
    AUDIENCE_WORK mWork[32];        // +0x10
    unsigned char _pad_c10[0xc44 - 0xc10];
    AUDIENCE_SE *mpSe;              // +0xc44
    unsigned char _pad_c48[4];
    AUDIENCE_TBL *mpTbl;            // +0xc4c
    unsigned char mLv;              // +0xc50
    unsigned char mLv_old;          // +0xc51
    unsigned char _pad_c52[1];
    unsigned char mc53;             // +0xc53
    unsigned char mc54;             // +0xc54
    unsigned char mc55;             // +0xc55
    short mc56;                     // +0xc56
    unsigned char _pad_c58[0xc74 - 0xc58];
    int mc74;                       // +0xc74
    int mc78;
    int mc7c;                       // +0xc7c
    int mc80;                       // +0xc80
    int mc84;                       // +0xc84
    int mc88;
    int mc8c;                       // +0xc8c
    int mc90;                       // +0xc90
    int mc94;                       // +0xc94
    int mc98;                       // +0xc98
    int mc9c;                       // +0xc9c
    int mca0;                       // +0xca0
    int mca4;                       // +0xca4
    int mca8;                       // +0xca8
    int mcac;                       // +0xcac
    int mcb0;                       // +0xcb0
    int mcb4;                       // +0xcb4
    int mcb8;                       // +0xcb8
    int move(void);
};

int classAUDIENCE::move(void)
{
    AUDIENCE_WORK * pAd_tgt;
    int i;

    if (DAT_004ea16c & 0x40000000) return 0;
    if (mc9c <= 0) {
        switch (DAT_004be304) {
        default: mpTbl = &DAT_0043fb10; break;
        case 1: mpTbl = &DAT_004400e0; break;
        case 2: mpTbl = &DAT_004406b0; break;
        }
        mc9c = mpTbl->m4;
    }
    control(this);
    mLv_old = mLv;
    mLv = (mc9c > mc98) ? mc98 * 5 / mc9c : 4;
    one_shot_control(this);
    one_shot_loop_control(this);
    if (mpSe != 0 && mLv != mLv_old) {
        se_call(mpSe[mLv].m0, (unsigned int)this, 0, 0, 0, 0);
        Se_kill(mpSe[mLv_old].m0, (unsigned int)this);
        if (mLv > mLv_old) {
            if (mpSe[mLv].m8 != 0) se_call(mpSe[mLv].m8, (unsigned int)this, 0, 0, 0, 0);
        } else {
            if (mpSe[mLv].m10 != 0) se_call(mpSe[mLv].m10, (unsigned int)this, 0, 0, 0, 0);
        }
    }
    flower_control(this);
    blur_control(this);
    if (mc74 > 0) {
        mc7c = 60;
        if (mc80 < mc74) mc80 = mc74;
    } else {
        if (--mc7c < 0) {
            mc7c = 0;
            mc80 = 0;
        }
    }
    if (DAT_004bd2ec == 0 && (mc54 == 0 || mc54 == 1)) {
        mca8--;
        if (mca8 <= 0) {
            mca8 = 180;
            mc98 *= 0.9f;
            if (mc98 < 0) {
                mc98 = 0;
            } else if (mc98 > mc9c) {
                mc98 = mc9c;
            }
        }
    } else {
        mca8 = 180;
    }
    if (mc98 >= mc9c) {
        mc98 = mc9c;
        switch (mc54) {
        case 0:
            mc54 = 1;
            break;
        case 1:
            if (trg3(pl_cond_old(0x2000000), pl_cond(0x2000000))) {
                mc54 = 2;
            }
            break;
        case 2:
            if (DAT_0055f91c != 0) {
                mc55 = DAT_0055f91c->m2;
                mc54 = 3;
                mc56 = 20;
            }
            break;
        case 3:
            if (!em_exist(mc55)) {
                if (--mc56 <= 0) {
                    mc54 = 0;
                    mLv = 1;
                    mc98 = mc9c / 4;
                }
            } else {
                mc56 = 20;
                if (pl_hold(mc55) == 1) {
                    mc54 = 4;
                }
            }
            break;
        case 4:
            if (!em_exist(mc55)) {
                if (mc56 > 0) mc56--;
                if (mc56 == 0) {
                    if (DAT_00560414 <= 0) {
                        if (!(get_pl()->mCondition & 0x2000000)) {
                            mc54 = 0;
                            mLv = 1;
                            mc98 = mc9c / 4;
                        }
                    }
                }
            } else {
                mc56 = 20;
                if (!pl_hold(mc55)) {
                    mc54 = 3;
                }
            }
            break;
        }
    } else {
        mc54 = 0;
    }
    for (pAd_tgt = mWork, i = 0; i < 32; i++, pAd_tgt++) {
        if (pAd_tgt->m0) {
            DAT_00441100[pAd_tgt->m1](pAd_tgt);
        }
    }
    mFlag = 0;
    for (i = 0; i < 32; i++) {
        if (mWork[i].m0) {
            mFlag |= mWork[i].m40;
        }
    }
    mc94 *= 0.97f;
    if (mc94 < (mc84 << 4)) {
        mc94 = mc84 << 4;
        if (mc94 > 100) mc94 = 100;
    }
    mc8c = mc84;
    mc53 = 0;
    mc84 = 0;
    mc74 = 0;
    DAT_00552660 = mca0;
    DAT_00552664 = mca4;
    career_max(4, mca0);
    if (DAT_005528c2 != 0) {
        set_career(&DAT_00551c00, 99, mca4);
    }
    if (DAT_004be318 == 0 || DAT_004be318 == 6) {
        DAT_00552656 = salvo_rank_check(this, DAT_004be2e8, DAT_00552660);
    }
    if (!(DAT_004ea16c & 0x4000)) {
        if (mc90 > 0) {
            mcb4 = mcb0 * (mcac * mc90) / 10;
            if (mcb8 < mcb4) mcb8 = mcb4;
            career_max(49, mcb8);
        } else if (mc90 < 0) {
            mcb4 = -1;
        }
        level_disp_move(&DAT_004ff610, mc98, mcb4, mcac, mcb0, mca0);
    }
    mc90 = 0;
    mcb4 = 0;
    return 0;
}

#endif
