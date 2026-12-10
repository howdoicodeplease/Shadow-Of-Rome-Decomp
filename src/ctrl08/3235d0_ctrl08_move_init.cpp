// Recovered from ctrl08.cpp: ctrl08_move_init at 0x3235d0, 808 bytes.
// ctrl08_move_init

#ifndef RECOVERED_CTRL08_MOVE_INIT_CPP
#define RECOVERED_CTRL08_MOVE_INIT_CPP

#include "include/vu0.h"

class classADJ_SCR;
class classADJ_SCR_MAN;
class classHIT;
class classOBJ_MODEL;
struct BODY_BURN_TBL;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x68 - 1];
    unsigned short mDamage;         // +0x68
    unsigned char _pad_6a[0x70 - 0x6a];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0x80 - 0x78];
    unsigned char m80;              // +0x80
    unsigned char _pad_81;
    short m82;                      // +0x82
};

struct CTRL_MODEL {
    unsigned char _pad_0[0x70];
    sceVu0FVECTOR m70;              // +0x70
    unsigned char _pad_80[0x2b0 - 0x80];
    sceVu0FVECTOR m2b0;             // +0x2b0
};

struct CTRL_DATA {
    unsigned char _pad_0;
    unsigned char mType;            // +0x01
    unsigned char _pad_2[0xe0 - 2];
    CTRL_MODEL *mpModel;            // +0xe0
    unsigned char _pad_e4[0x3b0 - 0xe4];
    unsigned char mAdj[0x5f0 - 0x3b0]; // +0x3b0
    BODY_BURN_TBL **mppBurn;        // +0x5f0
};

class classCTRL {
public:
    unsigned char _pad_0[21];
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
    unsigned char mFree1; // +0x19
    unsigned char _pad_1a[6];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x270 - 0xa0];
    short mTimer0; // +0x270
    short mTimer1; // +0x272
    unsigned char _pad_274[0x380 - 0x274];
    CTRL_DATA *mpData;              // +0x380
    unsigned char mHit[0x3b0 - 0x384]; // +0x384
    int mFree[32]; // +0x3b0
};

extern classADJ_SCR_MAN DAT_004c8a60;
extern unsigned char DAT_004be318;

extern "C" HIT_WORK * init(classHIT *, classOBJ_MODEL *, int);
extern "C" float rad_get(classADJ_SCR *, int);
extern "C" HIT_WORK * hit_work_set(classHIT *, int, int, int, void *, void *, float, float, int, float);
extern "C" unsigned int Set_body_burn(CTRL_DATA *, BODY_BURN_TBL *);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void se_call(unsigned int, classCTRL *, float *, unsigned int, signed char, unsigned char);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, void *, void *);
extern "C" unsigned int Set_ground_burn2(classCTRL *, float *, unsigned short);

void ctrl08_move_init(classCTRL * pCtrl)
{
    sceVu0FVECTOR pos;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    int damage;

    init((classHIT *)pCtrl->mHit, (classOBJ_MODEL *)pCtrl, 1);
    if (pCtrl->mpData) {
        pCtrl->mTimer0 = (int)rad_get((classADJ_SCR *)pCtrl->mpData->mAdj, 0);
        hit_work_set((classHIT *)pCtrl->mHit, 0, 4, (int)pCtrl,
                     pCtrl->mpData->mpModel->m70, pCtrl->mpData->mpModel->m2b0,
                     pCtrl->mTimer0, pCtrl->mTimer0, 3, 1.0f);
        Set_body_burn(pCtrl->mpData, *pCtrl->mpData->mppBurn);
        get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->mAttr = 0x30000080000UL;
        if (pCtrl->mpData->mType < 4) {
            se_call(0x1c00600, pCtrl, pCtrl->mPos, 0, 0, 0);
            pCtrl->mFree[0] = 80;
            pCtrl->mFree[1] = pCtrl->mFree[0];
        } else {
            se_call(0xc00600, pCtrl, pCtrl->mPos, 0, 0, 0);
            pCtrl->mFree[0] = 71;
            pCtrl->mFree[1] = pCtrl->mFree[0];
        }
        damage = 1;
        pCtrl->mRno1 = 1;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    } else {
        sceVu0CopyVector(pos, pCtrl->mPos);
        pos[1] += 50.0f;
        if (!Adj_scr_floor_height_check(&DAT_004c8a60, pos, is_pos, is_norm)) {
            is_norm[0] = 0.0f;
            is_norm[1] = 1.0f;
            is_norm[2] = 0.0f;
            is_norm[3] = 1.0f;
        }
        pCtrl->mPos[1] = is_pos[1];
        hit_work_set((classHIT *)pCtrl->mHit, 0, 4, (int)pCtrl, pCtrl->mPos, pCtrl->mPos,
                     0.0f, 0.0f, 1, 1.0f);
        if (pCtrl->mFree1 == 0) {
            Set_ground_burn2(pCtrl, is_norm, pCtrl->mTimer0 << 4);
        }
        get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->mAttr = 0x30000040000UL;
        if (DAT_004be318 != 2) {
            se_call(0x2c00600, pCtrl, pCtrl->mPos, 0, 0, 0);
        }
        pCtrl->mFree[0] = 90;
        pCtrl->mFree[1] = pCtrl->mFree[0];
        if (pCtrl->mFree0 == 0) damage = 1;
        else damage = 10;
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
        pCtrl->mCondition |= 0x20000000000UL;
    }
    pCtrl->mFree0 = 0;
    get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->mFlag = 1;
    get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->mDamage = damage;
    get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->m80 = 0;
    if (pCtrl->mTimer1 > 0) {
        get_hit_work_adr((classHIT *)pCtrl->mHit, 0)->m82 = pCtrl->mTimer1;
    }
}

#endif
