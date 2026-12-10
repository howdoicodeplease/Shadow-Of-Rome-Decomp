// Recovered from em30.cpp: em30_attack_chain at 0x395b30, 1024 bytes.
// locals initialised in their declarations; matrix row 3 zeroed by a chained store, then w = 1

// Recovered from em30.cpp: em30_attack_chain at 0x395b30, 1024 bytes.
// em30 throws its chain weapon. State 0 starts the throw motion and frees
// the chain. State 1 turns towards the target and, at frame 47, launches
// the weapon: speed 40 along the weapon's facing and a gravity of 0.2 per
// frame. State 2 moves the weapon until it hits something or the 30-frame
// flight ends, then starts the pull-back. State 3 waits for the weapon to
// come within 100 of the chain's end and holds the chain again. State 4
// waits for the motion to end.

#ifndef RECOVERED_EM30_ATTACK_CHAIN_CPP
#define RECOVERED_EM30_ATTACK_CHAIN_CPP

#include "include/vu0.h"

class classPLAYER;
class classWORK_MAN;

struct GAME_STATE {
    char pad0[4];
    short mTimer;                   // +0x4
    char pad1[8 - 6];
    unsigned char m8;               // +0x8
    char pad2[0x14 - 9];
    short mTgt_dir;                 // +0x14
    char pad3[0x1c - 0x16];
    signed char mChain;             // +0x1c
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void frame_add_set(int, int);
};

class classCHAIN {
public:
    void set_active(unsigned char, bool);
};

struct WPDF_FREE {
    char pad0[0xdc];
    signed char mChain;             // +0xdc
};

class classWEAPON {
public:
    char pad0[0x50];
    unsigned int mDisp_flag;        // +0x50
    char pad1[0xe0 - 0x54];
    float (*mpMatrix)[4];           // +0xe0
    char pad2[0x22c - 0xe4];
    classCHAIN *mpChain;            // +0x22c
    char pad3[0x240 - 0x230];
    sceVu0FVECTOR mSpd;             // +0x240
    sceVu0FVECTOR mRate;            // +0x250
    char pad5[0x530 - 0x260];
    WPDF_FREE *mpFree;              // +0x530
};

class classEMNPC_CORE {
public:
    char pad0[0xb2];
    short mB2;                      // +0xb2
    char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad2[0x520 - 0x220];
    classWEAPON *mpWeapon;          // +0x520
    char pad3[0x71d - 0x524];
    unsigned char m71d;             // +0x71d
    char pad4[0x73b - 0x71e];
    unsigned char mRno3;            // +0x73b
};

extern GAME_STATE *DAT_004b1f14 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;

extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
extern "C" int seq_get(classMOTION_SPLINE *, int);
extern "C" void Dir_move(short *, short, short);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_init(classEMNPC_CORE *, int, int);
extern "C" void com_attack_param_set(classEMNPC_CORE *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" float Vu0_distance(float *, float *);

void em30_attack_chain(classEMNPC_CORE *pEm)
{
    classPLAYER *pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    classWEAPON *pWep = pEm->mpWeapon;
    WPDF_FREE *pWf = pWep->mpFree;
    float dist;
    sceVu0FVECTOR spd = { 40.0f, 0.0f, 0.0f, 0.0f };
    sceVu0FVECTOR rate = { 0.0f, -0.2f, 0.0f, 0.0f };
    sceVu0FVECTOR vec;
    sceVu0FMATRIX mat;

    switch (pEm->mRno3) {
    case 0:
        pEm->mRno3++;
        pEm->m71d = 0;
        DAT_004b1f14->m8 = 1;
        DAT_004b1f14->mTimer = 30;
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->frame_add_set(2643, 0x40040);
        if (pWep) {
            pWep->mpChain->set_active(0, 0);
        }
        break;
    case 1:
        if (seq_get(pEm->mpMotion, 0) & 0x800000) {
            Dir_move(&pEm->mB2, DAT_004b1f14->mTgt_dir, 64);
        }
        if (frame_no_get(pEm->mpMotion, 0) == 47) {
            pEm->mRno3++;
            if (pWep) {
                DAT_004b1f14->mChain = 1;
                pWf->mChain = 1;
                pWep->mDisp_flag |= 0x40;
                sceVu0CopyMatrix(mat, pWep->mpMatrix);
                mat[3][0] = mat[3][1] = mat[3][2] = 0.0f;
                mat[3][3] = 1.0f;
                sceVu0ApplyMatrix(vec, mat, spd);
                pWep->mSpd[0] = vec[0];
                pWep->mSpd[1] = vec[1];
                pWep->mSpd[2] = vec[2];
                pWep->mRate[0] = rate[0];
                pWep->mRate[1] = rate[1];
                pWep->mRate[2] = rate[2];
                com_attack_param_init(pEm, 2, 0);
            }
        }
        break;
    case 2:
        if (DAT_004b1f14->mTimer) {
            DAT_004b1f14->mTimer--;
        }
        pWep->mSpd[0] += pWep->mRate[0];
        pWep->mSpd[1] += pWep->mRate[1];
        pWep->mSpd[2] += pWep->mRate[2];
        com_attack_param_set(pEm);
        if ((pEm->m71d & 0xa0) || DAT_004b1f14->mTimer == 0) {
            pEm->mRno3++;
            DAT_004b1f14->mChain = -1;
            pWf->mChain = -1;
            pWep->mDisp_flag &= ~0x40;
            pWep->mpChain->set_active(0, 1);
            com_wep_ex_motion_set(pEm, 0, 0);
            pEm->mpMotion->frame_add_set(2644, 0x40000);
        }
        break;
    case 3:
        if (frame_no_get(pEm->mpMotion, 0) == 29) {
            frame_add_set(pEm->mpMotion, 0, 0);
        }
        dist = Vu0_distance(pWep->mpMatrix[0 * 4 + 3], pWep->mpMatrix[11 * 4 + 3]);
        if ((dist < 0.0f ? -dist : dist) < 100.0f) {
            pEm->mRno3++;
            DAT_004b1f14->mChain = 0;
            pWf->mChain = 0;
            pWep->mDisp_flag &= ~0x40;
            pWep->mpChain->set_active(0, 0);
            frame_add_set(pEm->mpMotion, 256, 0);
        }
        break;
    case 4:
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1f14->mChain = 0;
            pWf->mChain = 0;
            DAT_004b1f14->m8 = 0;
        }
        break;
    }
}

#endif
