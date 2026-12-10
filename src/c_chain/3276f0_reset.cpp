// Recovered from c_chain.cpp: reset at 0x3276f0, 428 bytes.
// classCHAIN::reset: outer loop is j

#ifndef RECOVERED_RESET_CPP
#define RECOVERED_RESET_CPP

// Recovered from c_chain.cpp: classCHAIN::reset at 0x3276f0, 428 bytes.
// Clears the chain element work and puts every element of each active
// group back on the model: each element at its joint's position, and the
// last one at the group's tip offset rotated by the previous element's
// joint matrix.

#ifndef RECOVERED_CHAIN_RESET_CPP
#define RECOVERED_CHAIN_RESET_CPP

#include "include/vu0.h"

extern "C" void ext_125d58(void *dst, int c, unsigned int size);

struct CHAIN_ELEMENT {
    unsigned char mNo;              // +0x0
};

struct CHAIN_GROUP_TBL {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[2];
    unsigned char mElem_num;        // +0x3
    float mTip_ofs[3];              // +0x4
    unsigned char _pad_10[0x10];
    CHAIN_ELEMENT *mpElem[1];       // +0x20
};

struct CHAIN_TBL {
    unsigned char _pad_0[4];
    unsigned char mGroup_num;       // +0x4
    unsigned char _pad_5[0xb];
    CHAIN_GROUP_TBL *mpGroup[1];    // +0x10
};

struct CHAIN_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x90];
    sceVu0FMATRIX *mpMtx;           // +0x90
};

class classCHAIN {
public:
    unsigned char _pad_0[8];
    CHAIN_TBL *mpTbl;               // +0x8
    unsigned char _pad_c[0x20];
    int m2c;                        // +0x2c
    unsigned char _pad_30[0x10];
    CHAIN_WORK mWork[64];           // +0x40
    void reset(classMODEL_BASE *pMod);
};

void classCHAIN::reset(classMODEL_BASE *pMod)
{
    int j;
    CHAIN_GROUP_TBL *ptbl;
    int i;
    CHAIN_ELEMENT *pe;

    ext_125d58(mWork, 0, sizeof(mWork));
    for (j = 0; j < mpTbl->mGroup_num; j++) {
        ptbl = mpTbl->mpGroup[j];
        if (ptbl->mFlag & 1) {
            continue;
        }
        for (i = 0; i < ptbl->mElem_num; i++) {
            pe = ptbl->mpElem[i];
            if (i == ptbl->mElem_num - 1) {
                sceVu0FVECTOR dmy = {0.0f, 0.0f, 0.0f, 0.0f};

                dmy[0] = ptbl->mTip_ofs[0];
                dmy[1] = ptbl->mTip_ofs[1];
                dmy[2] = ptbl->mTip_ofs[2];
                sceVu0ApplyMatrix(dmy, pMod->mpMtx[ptbl->mpElem[i - 1]->mNo], dmy);
                sceVu0AddVector(mWork[pe->mNo].mPos, pMod->mpMtx[ptbl->mpElem[i - 1]->mNo][3], dmy);
            } else {
                sceVu0CopyVector(mWork[pe->mNo].mPos, pMod->mpMtx[pe->mNo][3]);
            }
        }
    }
    m2c = 0;
}

#endif

#endif
