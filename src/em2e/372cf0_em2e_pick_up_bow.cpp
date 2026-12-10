// Recovered from em2e.cpp: em2e_pick_up_bow at 0x372cf0, 920 bytes.

#ifndef RECOVERED_EM2E_PICK_UP_BOW_CPP
#define RECOVERED_EM2E_PICK_UP_BOW_CPP

// Recovered from em2e.cpp: em2e_pick_up_bow at 0x372cf0, 920 bytes.
// Enemy 2e walks over to a bow lying on the ground and picks it up. It gives
// up when no bow is marked. Step 0 starts the walk motion with a 180-frame
// limit; step 1 keeps walking (a random walk motion each loop), every 10
// frames re-checks that a free bow is still within 4000 units, and once
// within 80 units equips the nearest bow within 90 and starts the pick-up
// attack; otherwise it steers along the route toward the bow. Step 2 waits
// for the pick-up to finish and returns to the normal state.

#include "include/vu0.h"

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x090
    unsigned char _pad_a0[0x2f7];
    signed char mStatus;            // +0x397
    unsigned char _pad_398[0x150];
    unsigned long mFlag;            // +0x4e8
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void frame_add_set(int frame, unsigned int blend);
};

class classWORLD_ROUTE;

struct EM2E_FREE {
    unsigned char _pad_0[0x10];
    classWEAPON *mpWep;             // +0x10
    unsigned char _pad_14[0x1d];
    unsigned char mAct;             // +0x31
    unsigned char _pad_32[2];
    unsigned char mFlag34;          // +0x34
    unsigned char _pad_35[5];
    unsigned char mFlag3a;          // +0x3a
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[2];
    unsigned char mFree2;           // +0x1a
    unsigned char _pad_1b[5];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x168];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x4c7];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern classWORLD_ROUTE DAT_00526f50;
extern unsigned int DAT_004ec270;

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" classWEAPON * em_useful_weapon_search(classEMNPC_EX *, float, int);
extern "C" float Vu0_distance(float *, float *);
extern "C" int weapon_equip_check(classEMNPC_EX *, classWEAPON *);
extern "C" void com_attack_init(classEMNPC_EX *, int, int, int);
extern "C" int route_dst_pos_calc(classWORLD_ROUTE *, float *, int, float *, int, float *);
extern "C" int around_wall_check(classEMNPC_EX *, int, float, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, short, short);
extern "C" int com_attack_move(classEMNPC_EX *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void em2e_pick_up_bow(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    EM2E_FREE * pFree;
    classWEAPON * pWep;
    float dist;
    unsigned short motion;
    int tdir;

    pFree = &pEm->mFree;
    if (pFree->mpWep == 0) {
        pEm->mEmnpc_rno1 = 1;
        return;
    }
    switch (pEm->mRno3) {
    case 0:
        pFree->mAct = 2;
        com_wep_ex_motion_set(pEm, 4, 111);
        pEm->mpMotion->frame_add_set(2577, 64);
        pEm->mTimer0 = 180;
        pEm->mRno3++;
    case 1:
        pWep = pFree->mpWep;
        if (pEm->mpMotion->end_check(0)) {
            com_wep_ex_motion_set(pEm, 4, 111);
            if (RAND() % 3) {
                motion = 16;
            } else {
                motion = 17;
            }
            pEm->mpMotion->frame_add_set(motion | 0xa00, 64);
        }
        if (pEm->mTimer0) {
            if ((short)(pEm->mTimer0) / 10) {
                pWep = em_useful_weapon_search(pEm, 4000.0f, 17);
                if (pWep) {
                    if ((pWep->mFlag & 3) == 2 && pWep->mStatus == 0) {
                        pFree->mpWep = pWep;
                    } else {
                        pEm->mEmnpc_rno1 = 1;
                        return;
                    }
                } else {
                    pEm->mEmnpc_rno1 = 1;
                    return;
                }
            }
            pEm->mTimer0--;
        } else {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        if (pWep == 0) {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        dist = Vu0_distance(pWep->mPos, pEm->mPos);
        if (dist < 80.0f) {
            pFree->mAct = 0;
            pWep = em_useful_weapon_search(pEm, 90.0f, 17);
            if (pWep && weapon_equip_check(pEm, pWep)) {
                pFree->mFlag34 = 0;
                pFree->mFlag3a = 1;
                com_attack_init(pEm, 32, 0, 0);
                pEm->mRno3++;
                pEm->mCondition |= 0x2000000000000;
            } else {
                pEm->mEmnpc_rno1 = 1;
                return;
            }
        }
        route_dst_pos_calc(&DAT_00526f50, pos, -1, pEm->mPos, -1, pWep->mPos);
        if (around_wall_check(pEm, 11, 30.0f, 1) & 1) {
            pEm->mDir_y += 10;
        } else {
            tdir = Dir_get(pEm->mPos[0], pEm->mPos[2], pos[0], pos[2]);
            Dir_move(&pEm->mDir_y, tdir, 60);
        }
        break;
    case 2:
        if (com_attack_move(pEm)) {
            pEm->mpMotion->classMOTION_SPLINE::frame_add_set(0, 0);
            pFree->mpWep = 0;
            pEm->mFree2 &= 0xfd;
            pEm->mEmnpc_rno1 = 1;
        }
        break;
    }
}

#endif
