// Recovered from c_act_atr.cpp: pl_hit_check at 0x1d8330, 380 bytes.
// Fable clean C

#ifndef RECOVERED_PL_HIT_CHECK_CPP
#define RECOVERED_PL_HIT_CHECK_CPP

// classACT_ATR::pl_hit_check  0x1d8330  (380 bytes)
// Checks the action-attribute areas against the player: returns -1 when
// checks are off (or the game is paused), 0 when the player cannot be hit,
// else the hit area's action id/type word (or -1 when none is hit).

class classWORK_MAN;

struct ACT_ATR_PARAM {
    unsigned char mAct_id;          // +0x0
    unsigned char mAct_type;        // +0x1
    unsigned char _pad_2[2];
    unsigned short mFlag;           // +0x4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x382 - 0xb4];
    short mLife;                    // +0x382
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00503b48;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);

class classACT_ATR {
public:
    unsigned char _pad_0[4];
    ACT_ATR_PARAM *mpHit;           // +0x4
    ACT_ATR_PARAM *mpHit_now;       // +0x8
    ACT_ATR_PARAM *mpHit_old;       // +0xc
    ACT_ATR_PARAM *mpHit_10;        // +0x10
    unsigned char _pad_14[0x3c - 0x14];
    int mNum;                       // +0x3c
    int pl_hit_check();
    void prepare();
    ACT_ATR_PARAM *hit_check(float *pos, short dir_y, unsigned int flag);
};

// inline (retail aligns both arms like an inline's return)
static inline ACT_ATR_PARAM *pl_param_get(classACT_ATR *pAtr, classPLAYER *pPl)
{
    if (pPl)
        return pAtr->hit_check(pPl->mPos, pPl->mDir_y, 0);
    return 0;
}

static inline ACT_ATR_PARAM *pg(classACT_ATR *pAtr, classPLAYER *pPl)
{
    if (pPl) {
        ACT_ATR_PARAM *p = pAtr->hit_check(pPl->mPos, pPl->mDir_y, 0);
        return p;
    }
    return 0;
}
int classACT_ATR::pl_hit_check()
{
    classPLAYER *pPl;
    ACT_ATR_PARAM *pParam;
    int act_id_type;

    act_id_type = -1;
    mpHit_old = mpHit_now;
    mpHit_now = 0;
    mpHit = 0;
    mpHit_10 = 0;
    if (!mNum)
        return act_id_type;
    prepare();
    if ((DAT_004ea16c & 0x40000000) || (DAT_004ea16c & 0x8000) || (DAT_004ea16c & 0x10000000)
        || ((DAT_004ea16c & 0x20000000) && (DAT_00503b48 & 4)))
        return -1;
    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl || pPl->mLife < 0)
        return 0;
    if (pPl->mCondition & 0x0000000400000000UL)
        return 0;
    pParam = pg(this, pPl);
    if (pParam) {
        mpHit_now = pParam;
        mpHit = pParam;
        if ((pParam->mFlag & 0x40) && mpHit_old == pParam)
            mpHit = 0;
        act_id_type = (pParam->mAct_id << 8) | pParam->mAct_type;
    }
    return act_id_type;
}

#endif
