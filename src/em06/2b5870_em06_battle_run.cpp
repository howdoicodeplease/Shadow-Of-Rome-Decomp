// Recovered from em06.cpp: em06_battle_run at 0x2b5870, 920 bytes.
// em06_battle_run

#ifndef RECOVERED_EM06_BATTLE_RUN_CPP
#define RECOVERED_EM06_BATTLE_RUN_CPP

#include "include/vu0.h"

struct CTRL_OM {
    unsigned char _pad_0[0x3a4];
    struct { unsigned char _pad_0[0x2c]; signed char m2c; } *m3a4;
};

struct EM06_FREE {
    CTRL_OM *m0;
    unsigned char _pad_4[6];
    short m0a;
    float m0c;
    float m10;
    unsigned char _pad_14[2];
    short m16;
    unsigned char _pad_18[0x23 - 0x18];
    unsigned char m23;
};

struct CTRL_WORK {
    unsigned char _pad_0[0x630];
    unsigned char m630;
    unsigned char m631;
    unsigned char m632;
    unsigned char m633;
    unsigned char _pad_634[0x698 - 0x634];
    signed char m698;
};

struct WEP {
    unsigned char _pad_0[2];
    unsigned char mId;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;   // +0x20
    unsigned long mCondition1;  // +0x28
    unsigned char _pad_30[0x90 - 0x30];
    float mPos[4];
    unsigned char _pad_a0[0x270 - 0xa0];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x514 - 0x272];
    struct { unsigned char _pad_0[0x90]; float mPos[4]; } *m514;
    unsigned char _pad_518[4];
    WEP *mpWeapon; // +0x51c
    unsigned char _pad_520[0x738 - 0x520];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    unsigned char _pad_73c[0x9a0 - 0x73c];
    CTRL_OM *m9a0;
    unsigned char _pad_9a4[0xa00 - 0x9a4];
    CTRL_WORK *mpCtrl;
};

#define RNO2(p) ((p)->mEmnpc_rno2)
#define CTRL(p) ((p)->mpCtrl)

extern unsigned char DAT_004b1d7c __attribute__((section(".sdata")));
extern unsigned int DAT_00552548;
extern int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

extern "C" float sqrtf(float);

#define CTRL_SET(p, n) { CTRL_WORK * pCtrl = (p)->mpCtrl; \
    pCtrl->m630 = n; pCtrl->m631 = 0; pCtrl->m632 = 0; pCtrl->m633 = 0; pCtrl->m698 = 0; }

void em06_battle_run(classEMNPC_EX * pEm)
{
    EM06_FREE * pFree;
    float dist;

    pFree = (EM06_FREE *)((char *)pEm + 0x9a0);
    if (pEm->m514) {
        dist = sqrtf((pEm->m514->mPos[0] - pEm->mPos[0]) * (pEm->m514->mPos[0] - pEm->mPos[0]) +
                     (pEm->m514->mPos[2] - pEm->mPos[2]) * (pEm->m514->mPos[2] - pEm->mPos[2]));
    } else {
        dist = 0.0f;
    }
    switch (RNO2(pEm)) {
    case 0:
        if (pFree->m0a > 10) {
            pFree->m0a = 0;
            RNO2(pEm) = 4;
        } else {
            CTRL_SET(pEm, 0);
            pEm->mTimer0 = 30;
            RNO2(pEm) = 1;
        }
    case 1:
        if (--pEm->mTimer0 <= 0) {
            if (!(dist <= 200.0f)) {
                switch (RAND_STEP() & 7) {
                case 0: case 3: case 5: case 6:
                    pEm->mTimer0 = 30;
                    break;
                case 1: case 4: case 7:
                    RNO2(pEm) = 2;
                    break;
                case 2:
                    RNO2(pEm) = 4;
                    break;
                }
            } else {
                switch (RAND_STEP() & 7) {
                case 0: case 3: case 4: case 6:
                    pEm->mTimer0 = 30;
                    break;
                case 1: case 5: case 7:
                    RNO2(pEm) = 2;
                    break;
                case 2:
                    RNO2(pEm) = 4;
                    break;
                }
            }
        }
        break;
    case 2:
        CTRL_SET(pEm, 16);
        RNO2(pEm) = 3;
    case 3:
        if (CTRL(pEm)->m698) {
            RNO2(pEm) = 0;
        }
        break;
    case 4:
        CTRL_SET(pEm, 6);
        pEm->mTimer0 = 60;
        RNO2(pEm) = 5;
        break;
    case 5:
        if (--pEm->mTimer0 <= 0) {
            if (RAND_STEP() & 1) {
                RNO2(pEm) = 2;
            } else {
                RNO2(pEm) = 0;
            }
        }
        break;
    case 6:
        CTRL_SET(pEm, 5);
        pFree->m16 = 2;
        pFree->m0c = -1.0f;
        pFree->m10 = 10.0f;
        RNO2(pEm) = 7;
        break;
    case 7:
        if (CTRL(pEm)->m698) {
            RNO2(pEm) = 0;
        }
        break;
    }
    if (DAT_00552548 & 2) {
        *(int *)&pEm->mEmnpc_rno0 = pEm->mEmnpc_rno0 + 0x500;
        return;
    }
    if (!(pEm->mCondition & 0x40000000) && !(pEm->mCondition1 & 0x40000000)) {
        if (!pEm->m9a0->m3a4->m2c) {
            *(int *)&pEm->mEmnpc_rno0 = pEm->mEmnpc_rno0 + 0x100;
        }
        return;
    }
}

#endif
