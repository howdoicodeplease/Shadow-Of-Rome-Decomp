// Recovered from emf0.cpp: Emf0_move at 0x322b50, 728 bytes.
// Emf0_move: alpha temp, (p != 0) == 0 for sltu

#ifndef RECOVERED_EMF0_MOVE_CPP
#define RECOVERED_EMF0_MOVE_CPP

class classEMNPC_CORE;

class classMODEL_BASE {
public:
    unsigned int mAttr;                     // +0x0
    unsigned char _pad_4[0x130 - 4];
    unsigned char mAlpha;                   // +0x130
    void set_parts_all_semi(unsigned long, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x50];
    classMODEL_BASE mModel;                 // +0x50
};

struct EMF0_FREE {
    void (*mpFunc)(classEMNPC_CORE *);      // +0x0
    short *mpChop;                          // +0x4
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno1;                    // +0x16
    unsigned char _pad_17[0x30 - 0x17];
    unsigned long mCondition2;              // +0x30
    unsigned char _pad_38[0x50 - 0x38];
    classMODEL_BASE mModel;                 // +0x50
    unsigned char _pad_184[0x270 - 0x184];
    short mTimer0;                          // +0x270
    unsigned char _pad_272[0x51c - 0x272];
    classWEAPON *mpWep[13];                 // +0x51c
    unsigned char _pad_550[0x730 - 0x550];
    signed char m730;                       // +0x730
    unsigned char _pad_731[0x778 - 0x731];
    short m778;                             // +0x778
    unsigned char _pad_77a[0x7d8 - 0x77a];
    unsigned int m7d8;                      // +0x7d8
    unsigned char _pad_7dc[0x9a0 - 0x7dc];
    EMF0_FREE mFree;                        // +0x9a0
    void emnpc_quit(void);
};

extern classEMNPC_CORE *DAT_004e7d08;

classWEAPON * emf0_chop_wep_set(classEMNPC_CORE *, int, int, int, int, int, int);

void Emf0_move(classEMNPC_CORE * pEm)
{
    EMF0_FREE * pFree;
    int i;
    classWEAPON * pWep;
    unsigned char alpha;

    pFree = &pEm->mFree;
    pEm->m730 |= 1;
    pEm->mCondition2 |= 0x400000000;
    switch (pEm->mRno1) {
    case 0:
        if (pFree->mpFunc) {
            pFree->mpFunc(pEm);
        }
        break;
    case 1:
        pEm->m730 |= 6;
        if (pFree->mpChop) {
            if (pEm->mFree.mpChop) {
                short *p = pEm->mFree.mpChop;
                emf0_chop_wep_set(pEm, p[0], p[1], p[2], p[3], p[4], p[5]);
            }
            pEm->emnpc_quit();
            break;
        }
        pEm->mRno1++;
    case 2:
        pEm->mCondition2 |= 0x1000000000;
        if (pEm->m778 > 0) {
            pEm->m778--;
        }
        if (pEm->m778 <= 0 && (DAT_004e7d08 != 0) == 0) {
            DAT_004e7d08 = pEm;
            pEm->mCondition2 |= 0x800000000;
            pEm->mRno1 = 10;
        }
        break;
    case 10:
        pEm->mTimer0 = 128;
        pEm->mRno1++;
        pEm->mModel.mAttr |= 8;
    case 11:
        pEm->m730 |= 1;
        pEm->mCondition2 |= 0xc00000000;
        if (!(pEm->m7d8 & 0x80000000)) {
            alpha = pEm->mTimer0;
            pEm->mModel.mAttr |= 0x100000;
            pEm->mModel.mAlpha = alpha;
        } else {
            pEm->mModel.mAttr |= 0x200000;
            pEm->mModel.set_parts_all_semi(((unsigned long)pEm->mTimer0 << 32) | 100, 32);
        }
        for (i = 0; i < 13; i++) {
            pWep = pEm->mpWep[i];
            if (pWep) {
                if (!(pEm->m7d8 & 0x80000000)) {
                    alpha = pEm->mTimer0;
                    pWep->mModel.mAttr |= 0x100000;
                    pWep->mModel.mAlpha = alpha;
                } else {
                    pWep->mModel.mAttr |= 0x200000;
                    pWep->mModel.set_parts_all_semi(((unsigned long)pEm->mTimer0 << 32) | 100, 32);
                }
            }
        }
        if (pEm->mTimer0-- == 0) {
            pEm->mRno1++;
        }
        break;
    case 12:
        pEm->mCondition2 |= 0xc00000000;
        pEm->emnpc_quit();
        break;
    }
}

#endif
