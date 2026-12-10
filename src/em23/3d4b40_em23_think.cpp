// Recovered from em23.cpp: em23_think at 0x3d4b40, 2172 bytes.
// em23_think byte-exact

#ifndef RECOVERED_EM23_THINK_CPP
#define RECOVERED_EM23_THINK_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classADJ_SCR_MAN;
class classSE_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];
    unsigned char _pad_e4[0x382 - 0xe4];
    short mHp;
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4][4];
    unsigned char _pad_e4[0x380 - 0xe4];
    short mHp_max;
    short mHp;
    unsigned char _pad_384[0x4c8 - 0x384];
    signed char mJump_flag;
    unsigned char m4c9;
    unsigned char _pad_4ca[0x738 - 0x4ca];
    unsigned int mThink;
};

struct EM23_OBJ {
    unsigned char _p[3];
    unsigned char mUse;
};

struct EM23_SHARE {
    unsigned int mThink_old;
    unsigned char _pad_4[2];
    short mTimer;
    unsigned char mWait;
    unsigned char mAction;
    unsigned char _pad_a[6];
    float mDist;
    short mDir;
    short mDir2;
    unsigned int mCount;
    unsigned char _pad_1c;
    unsigned char mTired;
    short mTired_timer;
    unsigned char _pad_20[2];
    short mBerserk_timer;
    unsigned char mBerserk;
    unsigned char mBerserk_cnt;
    unsigned char _pad_26;
    unsigned char mGuard_rate;
    EM23_OBJ *mpObj;
};

extern EM23_SHARE *DAT_004b1fe4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classSE_MAN DAT_00547280;
extern unsigned char DAT_00485630[];
extern unsigned char DAT_00485650[];
extern unsigned char DAT_00485670[];
extern unsigned char DAT_00485690[];
extern unsigned char DAT_004856b0[];
extern unsigned char DAT_004856d0[];

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void pos_location_info_calc(classEMNPC_CORE *, float *, float *, short *, short *);
extern "C" void em23_camera_control(classEMNPC_CORE *);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" int em_sight_check(classEMNPC_CORE *, float *, int, float *, float, int, int, int, unsigned char);
extern "C" void remove(classSE_MAN *, EM23_OBJ *);
extern "C" int em23_avoid_check(classEMNPC_CORE *);
extern "C" void em23_avoid_think(classEMNPC_CORE *, unsigned char);

extern unsigned int DAT_004ec270;
#define RAND_P (&DAT_004ec270)
#define RAND_STEP() (*RAND_P = ((*RAND_P << 1) + (*RAND_P >> 31) + 1) ^ 0x873ca9e5u)

inline bool em23_hp_check(int rate, int max, int hp)
{
    return (hp < max * rate) ? true : false;
}

void em23_think(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    int result;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;

    DAT_004b1fe4->mThink_old = pEm->mThink;
    pos_location_info_calc(pEm, pPl->mPos, &DAT_004b1fe4->mDist, &DAT_004b1fe4->mDir, &DAT_004b1fe4->mDir2);
    em23_camera_control(pEm);
    if (DAT_004b1fe4->mTimer) DAT_004b1fe4->mTimer--;
    if (DAT_004b1fe4->mBerserk && DAT_004b1fe4->mBerserk_cnt && DAT_004b1fe4->mBerserk_timer) {
        DAT_004b1fe4->mBerserk_timer--;
    }
    if (!pEm->mJump_flag) {
        sceVu0CopyVector(vec, pEm->mPos);
        vec[1] += 30.0f;
        if (Adj_scr_floor_height_check(&DAT_004c8a60, vec, is_pos, is_norm)) {
            float d = pEm->mPos[1] - is_pos[1];
            d = (d < 0.0f) ? -d : d;
            if (!(d <= 30.0f)) {
                DAT_004b1fe4->mAction = 58;
                pEm->mThink = 2562;
                return;
            }
        }
    } else {
        pEm->m4c9 = 0;
    }
    if (DAT_004b1fe4->mWait) return;
    if (!em_sight_check(pEm, (*pEm->mpMtx)[3], pEm->mDir_y, (*pPl->mpMtx)[3], 5000.0f, 512, 1024, 0, 0)) {
        DAT_004b1fe4->mAction = 1;
        pEm->mThink = 256;
        return;
    }
    if (pPl->mHp < 0) {
        DAT_004b1fe4->mAction = 0;
        pEm->mThink = 0;
        return;
    }
    if (!DAT_004b1fe4->mBerserk) {
        if (!DAT_004b1fe4->mTired) {
            if (em23_hp_check(DAT_004b1fe4->mGuard_rate, pEm->mHp_max / 6, pEm->mHp)) {
                DAT_004b1fe4->mAction = 54;
                pEm->mThink = 1538;
                return;
            }
            if (pEm->mHp < pEm->mHp_max / 6 * DAT_004b1fe4->mBerserk_cnt / 2) {
                DAT_004b1fe4->mBerserk = 1;
                if (DAT_004b1fe4->mBerserk_cnt) DAT_004b1fe4->mBerserk_cnt--;
                DAT_004b1fe4->mAction = 56;
                pEm->mThink = 2050;
                return;
            }
        }
    } else if (DAT_004b1fe4->mBerserk_timer == 0) {
        DAT_004b1fe4->mBerserk = 0;
        if (DAT_004b1fe4->mpObj) {
            DAT_004b1fe4->mpObj->mUse = 0;
            remove(&DAT_00547280, DAT_004b1fe4->mpObj);
        }
    } else if (DAT_004b1fe4->mpObj && !DAT_004b1fe4->mpObj->mUse) {
        DAT_004b1fe4->mpObj->mUse = 1;
    }
    if (!DAT_004b1fe4->mBerserk) {
        if (!DAT_004b1fe4->mTired) {
            do {
                if (DAT_004b1fe4->mDist < 220.0f) {
                    DAT_004b1fe4->mAction = DAT_00485630[RAND_STEP() & 0x1f];
                } else if (DAT_004b1fe4->mDist < 450.0f) {
                    DAT_004b1fe4->mAction = DAT_00485650[RAND_STEP() & 0x1f];
                } else {
                    DAT_004b1fe4->mAction = DAT_00485670[RAND_STEP() & 0x1f];
                }
            } while (DAT_004b1fe4->mTimer ? ((DAT_004b1fe4->mAction & 0x20) ? 1 : 0) : 0);
            result = em23_avoid_check(pEm);
            if (result) {
                em23_avoid_think(pEm, result);
                return;
            }
            if (DAT_004b1fe4->mCount >= 720) {
                DAT_004b1fe4->mTired = 1;
                DAT_004b1fe4->mAction = 49;
            }
        } else if (DAT_004b1fe4->mTired_timer < 90) {
            DAT_004b1fe4->mAction = 50;
        } else {
            DAT_004b1fe4->mTired = 0;
            DAT_004b1fe4->mAction = 36;
        }
    } else if (DAT_004b1fe4->mDist < 220.0f) {
        DAT_004b1fe4->mAction = DAT_00485690[RAND_STEP() & 0x1f];
    } else if (DAT_004b1fe4->mDist < 450.0f) {
        DAT_004b1fe4->mAction = DAT_004856b0[RAND_STEP() & 0x1f];
    } else {
        DAT_004b1fe4->mAction = DAT_004856d0[RAND_STEP() & 0x1f];
    }
    switch (DAT_004b1fe4->mAction) {
    case 0: pEm->mThink = 0; break;
    case 16: pEm->mThink = 0x200; break;
    case 17: pEm->mThink = 0x10200; break;
    case 18: pEm->mThink = 0x20200; break;
    case 19: pEm->mThink = 0x30200; break;
    case 24: pEm->mThink = 0x300; break;
    case 25: pEm->mThink = 0x10300; break;
    case 26: pEm->mThink = 0x20300; break;
    case 27: pEm->mThink = 0x30300; break;
    case 32: pEm->mThink = 1; break;
    case 33: pEm->mThink = 0x101; break;
    case 34: pEm->mThink = 0x201; break;
    case 36: pEm->mThink = 0x401; break;
    case 35: pEm->mThink = 0x301; break;
    case 38: pEm->mThink = 0x601; break;
    case 40: pEm->mThink = 0x801; break;
    case 41: pEm->mThink = 0x901; break;
    case 42: pEm->mThink = 0xa01; break;
    case 48: pEm->mThink = 2; break;
    case 51: pEm->mThink = 0x10302; break;
    case 49: pEm->mThink = 0x102; break;
    case 50: pEm->mThink = 0x202; break;
    }
}

#endif
