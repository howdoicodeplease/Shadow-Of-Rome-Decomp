// Recovered from emf3.cpp: emf3_pick_up_wep at 0x3bc510, 700 bytes.
// big10 clean C

#ifndef RECOVERED_EMF3_PICK_UP_WEP_CPP
#define RECOVERED_EMF3_PICK_UP_WEP_CPP

// Recovered from emf3.cpp: emf3_pick_up_wep at 0x3bc510.
#ifndef RECOVERED_emf3_pick_up_wep_CPP
#define RECOVERED_emf3_pick_up_wep_CPP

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
    virtual void set(unsigned int no, unsigned int attr);
};

struct EMF3_FREE {
    classWEAPON *mpWep;             // +0x00
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x17c];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x50];
    union {
        int mTimer;                 // +0x270
        short mTimer0;              // +0x270
    };
    unsigned char _pad_274[0x4cd - 0x274];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x739 - 0x4ce];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EMF3_FREE mFree;                // +0x9a0
};

extern "C" classWEAPON *em_useful_weapon_search(classEMNPC_EX *, float, int);
extern "C" float Vu0_distance(float *, float *);
extern "C" int weapon_equip_check(classEMNPC_EX *, classWEAPON *);
extern "C" void com_attack_init(classEMNPC_EX *, int, int, int);
extern "C" int com_attack_move(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classWEAPON *, int);

void emf3_pick_up_wep(classEMNPC_EX *pEm)
{
    EMF3_FREE *pFree;
    classWEAPON *pWep;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pEm->mCondition |= 8;
        pEm->mpMotion->set(2562, 64);
        pEm->mTimer = 240;
        pEm->mRno3++;
        break;
    case 1:
        pEm->mCondition |= 8;
        pEm->mpMotion->end_check(0);
        pWep = pFree->mpWep;
        if (pEm->mTimer0) {
            if ((short)pEm->mTimer0 % 10 == 0) {
                pWep = em_useful_weapon_search(pEm, 800.0f, 17);
                if (pWep) {
                    if ((pWep->mFlag & 3) == 1 && pWep->mStatus == 0) {
                        pFree->mpWep = pWep;
                    } else {
                        pWep = 0;
                    }
                }
            }
            pEm->mTimer0--;
        } else {
            pEm->mEmnpc_rno1 = 1;
            break;
        }
        if (pWep == 0) {
            pEm->mEmnpc_rno1 = 1;
            break;
        }
        if (pWep->mStatus) {
            pEm->mEmnpc_rno1 = 1;
            break;
        }
        if (Vu0_distance(pEm->mPos, pWep->mPos) < 80.0f) {
            pWep = em_useful_weapon_search(pEm, 80.0f, 17);
            if (pWep && weapon_equip_check(pEm, pWep)) {
                pEm->mCondition |= 0x2000000000000;
                com_attack_init(pEm, 32, 0, 0);
                pEm->mMuteki_flag = 5;
                pEm->mRno3++;
            }
        }
        em_com_attack_horming(pEm, pFree->mpWep, 64);
        break;
    case 2:
        if (com_attack_move(pEm)) {
            pEm->mpMotion->set(2608, 64);
            pFree->mpWep = 0;
            pEm->mTimer0 = 30;
            pEm->mRno3++;
        }
        break;
    case 3:
        pEm->mCondition |= 1;
        if (pEm->mTimer0) {
            pEm->mTimer0--;
            if (pEm->mpMotion->end_check(0)) {
                pEm->mEmnpc_rno1 = 1;
            }
        } else {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        break;
    }
}

#endif

#endif
