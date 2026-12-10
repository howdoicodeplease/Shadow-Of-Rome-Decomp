// Recovered from salvo_check_opt.cpp: Salvo_check4d at 0x3b3bf0, 344 bytes.
// group3 clean C

// Recovered from c_salvo_check.cpp: Salvo_check4d at 0x3b3bf0, 344 bytes.
// Salvo check 4d: remembers the enemy's position on the first pass, then waits
// until the enemy (on the ground or flagged) has dropped 300 units below it.
// Then it opens salvo 7, plus 160 and 161 for the matching enemy states.

#ifndef RECOVERED_SALVO_CHECK4D_CPP
#define RECOVERED_SALVO_CHECK4D_CPP

#include "include/vu0.h"

class classCHARACTER;

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x428];
    signed char mJump_flag;         // +0x4c8
    unsigned char _pad_4c9[0x1aa];
    signed char mAction;            // +0x673
    unsigned char _pad_674[0x154];
    signed char mSalvo_state;       // +0x7c8
};

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[2];
    signed char mRno;               // +0x2
    unsigned char _pad_3[5];
    classEMNPC_CORE *pEm;           // +0x8
    unsigned char _pad_c[4];
    sceVu0FVECTOR mPos;             // +0x10
};

class classSALVO_CHECK {
public:
    SALVO_CHECK_WORK *salvo_check_work_open(int no, classCHARACTER *pChara);
};

#define PNULL ((classEMNPC_CORE *)0)
#define WSET(w, p) if (w) { if (p) { (w)->pEm = (p); } }
extern classSALVO_CHECK DAT_0055fd00;

int Salvo_check4d(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classEMNPC_CORE *pEm;
    SALVO_CHECK_WORK *pNew;

    pEm = pWork->pEm;
    switch (pWork->mRno) {
    case 0:
        sceVu0CopyVector(pWork->mPos, pEm->mPos);
        pWork->mRno++;
    case 1:
        if (pEm->mJump_flag != 0 && !(pEm->mBe_flag & 8)) {
            break;
        }
        if (!(pWork->mPos[1] - pEm->mPos[1] < 300.0f)) {
        pNew = DAT_0055fd00.salvo_check_work_open(7, 0);
        WSET(pNew, PNULL)
        if (pEm->mAction == 8) {
            pNew = DAT_0055fd00.salvo_check_work_open(160, 0);
            WSET(pNew, PNULL)
            if (pEm->mSalvo_state == 1) {
                pNew = DAT_0055fd00.salvo_check_work_open(161, 0);
                WSET(pNew, PNULL)
                pEm->mSalvo_state = 2;
            }
        }
        return 1;
        }
        return 3;
    }
    return 0;
}

#endif
