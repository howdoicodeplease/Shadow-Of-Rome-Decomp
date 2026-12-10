// Recovered from c_chain.cpp: init at 0x3280f0, 508 bytes.
// big10 clean C

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// Recovered from c_chain.cpp: classCHAIN::init at 0x3280f0. Takes the
// chain table, relocating its group and element offsets to pointers the
// first time it is seen, resets the state bits and work, and marks every
// group that is not disabled as active.

#ifndef RECOVERED_C_CHAIN_INIT_CPP
#define RECOVERED_C_CHAIN_INIT_CPP

#include "include/vu0.h"

extern "C" void ext_125d58(void *dst, int c, unsigned int size);

struct CHAIN_ELEMENT;

struct CHAIN_GROUP_TBL {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[2];
    unsigned char mElem_num;        // +0x3
    unsigned char _pad_4[0x1c];
    CHAIN_ELEMENT *mpElem[1];       // +0x20
};

struct CHAIN_HEAD {
    unsigned char _pad_0[4];
    unsigned char mGroup_num;       // +0x4
    unsigned char mReloc;           // +0x5
    unsigned char _pad_6[6];
    void *mpData;                   // +0xc
    CHAIN_GROUP_TBL *mpGroup[1];    // +0x10
    void reloc(void)
    {
        unsigned int i;
        unsigned int j;

        if (mReloc) {
            return;
        }
        mpData = (char *)this + (unsigned int)mpData;
        for (i = 0; i < mGroup_num; i++) {
            mpGroup[i] = (CHAIN_GROUP_TBL *)((char *)this + (unsigned int)mpGroup[i]);
            for (j = 0; j < mpGroup[i]->mElem_num; j++) {
                mpGroup[i]->mpElem[j] = (CHAIN_ELEMENT *)((char *)this + (unsigned int)mpGroup[i]->mpElem[j]);
            }
        }
        mReloc = 1;
    }
};

class classCHAIN {
public:
    unsigned char mBit0 : 1;        // +0x0
    unsigned char mBit1 : 1;
    unsigned char mBit2 : 1;
    unsigned char mBit3 : 1;
    unsigned char : 4;
    unsigned int mActive : 24;      // +0x1
    short m4;                       // +0x4
    short m6;                       // +0x6
    CHAIN_HEAD *mpTbl;              // +0x8
    int mc;                         // +0xc
    unsigned char mWork10[0x30];    // +0x10
    void init(CHAIN_HEAD *phdr);
};

void classCHAIN::init(CHAIN_HEAD *phdr)
{
    unsigned int i;

    mpTbl = phdr;
    mpTbl->reloc();
    mBit0 = 0;
    mBit1 = 1;
    mBit2 = 1;
    m4 = 1;
    mBit3 = 0;
    mActive = 0;
    m6 = 100;
    ext_125d58(mWork10, 0, sizeof(mWork10));
    for (i = 0; i < mpTbl->mGroup_num; i++) {
        if (!(mpTbl->mpGroup[i]->mFlag & 2)) {
            mActive |= 1 << i;
        }
    }
    mc = 0;
}

#endif

#endif
