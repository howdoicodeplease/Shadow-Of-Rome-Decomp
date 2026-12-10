// Recovered from om80.cpp: om80_move at 0x29a780, 628 bytes.
// om80 door: child follows parent dir, adj add/remove inlines from door_wait

// om80_move at 0x29a780, 628 bytes.

#ifndef RECOVERED_OM80_MOVE_CPP
#define RECOVERED_OM80_MOVE_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classLOCKON_MAN;
class classOBJ_MODEL;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(void *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

struct ACT_ATR_PARAM {
    unsigned char _p[4];
    unsigned short mFlag;
};

struct HIT_WORK {
    unsigned char _p[0x90];
    sceVu0FVECTOR pos;
};

class classPLAYER {
public:
    unsigned char _p0[32];
    unsigned long mStatus;
    unsigned char _p1[144 - 40];
    float mPos_x;
    float mPos_y;
    float mPos_z;
};

class classMODEL {
public:
    unsigned int mAttribute;
    unsigned char _pad_4[0x40 - 4];
    float mPos_x;
    float mPos_y;
    float mPos_z;
    float mPos_w;
    unsigned char _pad_50[0x62 - 0x50];
    short mDir_y;
    unsigned char _pad_64[0x94 - 0x64];
};

struct OM80_FREE {
    void *mpHeap;
    ACT_ATR_PARAM *mpAtr;
    unsigned char _pad_8[4];
    struct classOM *mpParent;
    short mDir;
    short mTimer;
    unsigned int mFlag;
    unsigned char _pad_18[2];
    unsigned char mAdd_flag;
    unsigned char mSe_timer;
};

struct OM80_POS {
    unsigned char _pad_0[0x10];
    ADJ_SCR_PRIM_HANDLE handle[2];
};

struct OM80_DATA {
    sceVu0FVECTOR v[8];
};

class classOM {
public:
    unsigned char mBe_flag;
    unsigned char _pad_1;
    unsigned char mId;
    unsigned char _pad_3;
    unsigned char m4;
    unsigned char _pad_5[0x14 - 5];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mType;
    unsigned char mFlag_no;
    unsigned char mArea_no;
    unsigned char _pad_1b[0x50 - 0x1b];
    classMODEL mModel;
    unsigned char _pad_e4[0x270 - 0xe4];
    short mTimer0;
    unsigned char _pad_272[0x28c - 0x272];
    unsigned int mAdj_flag;
    unsigned char _pad_290[0x380 - 0x290];
    short mHp_max;
    short mHp;
    unsigned char _pad_384[0x3a2 - 0x384];
    short mDir_def;
    unsigned char _pad_3a4[0x430 - 0x3a4];
    unsigned char mHit[0xc];
    unsigned char mLockon[0x4cd - 0x43c];
    unsigned char mDamage_timer;
    unsigned char _pad_4ce[0x5a0 - 0x4ce];
    unsigned char mCheck_model_no;
    unsigned char mSw_flag;
    unsigned short mCheck_item_id;
    classPLAYER *mpTarget;
    unsigned char _pad_5a8[0x76c - 0x5a8];
    OM80_POS *mpPos;
    unsigned char _pad_770[0x780 - 0x770];
    unsigned char mOm_free[32];
};


extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern int DAT_00459e70[];
extern OM80_DATA DAT_0045a300[];

void om80_door_wait(classOM *pOm);
void om80_door_explode(classOM *pOm);

#define DATA(p) (DAT_0045a300[DAT_00459e70[(p)->mId]].v)

inline void om80_adj_add(classOM *pOm)
{
    OM80_POS *pos = pOm->mpPos;
    OM80_FREE *pOf = (OM80_FREE *)pOm->mOm_free;
    ADJ_SCR_PRIM_HANDLE *h = pos->handle;
    if (pOf->mAdd_flag == 0) {
        DAT_004c8a60.add_cube_model(pOm, h, &pOm->mModel.mPos_x,
                                    pOm->mModel.mDir_y, DATA(pOm)[6], DATA(pOm)[7], 128, 10);
        DAT_004c8ad0.add_cube_model(pOm, h + 1, &pOm->mModel.mPos_x,
                                    pOm->mModel.mDir_y, DATA(pOm)[6], DATA(pOm)[7], 16, 0);
        pOf->mAdd_flag = 1;
    }
}

inline void om80_adj_remove(classOM *pOm)
{
    OM80_POS *p = pOm->mpPos;
    OM80_FREE *tail = (OM80_FREE *)pOm->mOm_free;
    ADJ_SCR_PRIM_HANDLE *arg = p->handle;
    if (tail->mAdd_flag != 0 && p != 0) {
        DAT_004c8a60.remove_add_model(arg);
        DAT_004c8ad0.remove_add_model(arg + 1);
        tail->mAdd_flag = 0;
    }
}

void om80_move(classOM * pOm)
{
    OM80_FREE * pOf;
    classMODEL * pMod;
    classMODEL * pMod2;

    pOf = (OM80_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    if (pOf->mFlag & 0x800) {
        if (pOf->mpParent) {
            if (pOm->mBe_flag & 8) {
                pOm->mRno0 = 2;
                pOm->mRno1 = 0;
                pOm->mRno2 = 0;
                pOm->mRno3 = 0;
            } else {
                pMod2 = &pOf->mpParent->mModel;
                pMod->mDir_y = (pOm->mDir_def - (pMod2->mDir_y - pOf->mpParent->mDir_def)) & 0xfff;
                if (pMod->mDir_y == pOm->mDir_def) {
                    om80_adj_add(pOm);
                    pOm->mAdj_flag |= 1;
                } else {
                    om80_adj_remove(pOm);
                    pOm->mAdj_flag &= ~1;
                }
                pMod->mAttribute &= ~1;
                pMod->mAttribute |= pMod2->mAttribute & 1;
            }
        } else {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
        }
    } else {
        switch (pOm->mRno2) {
        case 0:
            om80_door_wait(pOm);
            break;
        case 2:
            om80_door_explode(pOm);
            break;
        }
    }
    pOm->mCheck_model_no = 0;
    pOm->mSw_flag = 0;
    pOm->mCheck_item_id = 0;
    pOm->mpTarget = 0;
    pOm->mTimer0++;
}

#endif
