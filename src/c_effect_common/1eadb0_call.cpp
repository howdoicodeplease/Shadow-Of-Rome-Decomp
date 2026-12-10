// Recovered from c_effect_common.cpp: call at 0x1eadb0, 388 bytes.
// group3 clean C

#ifndef RECOVERED_CALL_CPP
#define RECOVERED_CALL_CPP

// classEFC_SYS_COMMON::call at 0x1eadb0.

class classEFFECT;

struct EFC_DATA {
    unsigned char _pad_0[2];
    unsigned char mPrio;            // +0x2
};

struct EFC_HEAD {
    int _pad_0[2];
    int mOfs;                       // +0x8
};

struct EFC_INFO {
    unsigned short mId;             // +0x0
    unsigned char _pad_2[2];
    EFC_HEAD *mpHead;               // +0x4
    int _pad_8;
    void *mpData;                   // +0xc
};

class classEFC_WORK {
public:
    union {
        unsigned long mData;        // +0x0
        unsigned char mByte[8];
    };
    classEFC_WORK *mpPrev;          // +0x8
    classEFC_WORK *mpNext;          // +0xc
    unsigned int m10;               // +0x10
    void *mpData;                   // +0x14
    EFC_HEAD *mpHead;               // +0x18
    EFC_DATA *mpCur;                // +0x1c
    unsigned char _pad_20[0x2a - 0x20];
    unsigned char mPrio;            // +0x2a
    unsigned char _pad_2b[0x30 - 0x2b];
    void (*mpMove)(classEFFECT *);  // +0x30
};

class classEFC_SYS_COMMON {
public:
    unsigned char _pad_0[0x60];
    classEFC_WORK *mpTop;           // +0x60
    classEFC_WORK *mpEnd;           // +0x64
    classEFC_WORK *mpFree_top;      // +0x68
    classEFC_WORK *mpFree_end;      // +0x6c
    classEFFECT *call(unsigned long Data);
};

extern unsigned char DAT_004fe300[][16];
extern EFC_INFO DAT_004fe100[];
extern void (*DAT_004fe700[])(classEFFECT *);
extern "C" void ext_00125d58(void *, int, unsigned int);   // memset
void efc_default_move(classEFFECT *);

classEFFECT *classEFC_SYS_COMMON::call(unsigned long Data)
{
    EFC_INFO *pInfo;
    classEFC_WORK *pEw;

    pInfo = &DAT_004fe100[DAT_004fe300[(int)(Data & 0xff)][(int)((Data >> 8) & 0xff)]];
    if (pInfo->mId == 0xffff || pInfo->mId != (unsigned short)Data) {
        return 0;
    }
    pEw = mpFree_top;
    if (pEw == 0) {
        return 0;
    }
    if ((mpFree_top = pEw->mpNext) == 0) {
        mpFree_end = 0;
    } else {
        pEw->mpNext->mpPrev = 0;
    }
    if (mpTop == 0) {
        pEw->mpPrev = 0;
        mpEnd = pEw;
        mpTop = pEw;
    } else {
        pEw->mpPrev = mpEnd;
        mpEnd->mpNext = pEw;
        mpEnd = pEw;
    }
    pEw->mpNext = 0;
    pEw->mData = Data;
    ext_00125d58(&pEw->m10, 0, 176);
    pEw->mpHead = pInfo->mpHead;
    pEw->mpData = pInfo->mpData;
    pEw->mpCur = (EFC_DATA *)((int *)pEw->mpHead + pEw->mpHead->mOfs);
    pEw->mPrio = pEw->mpCur->mPrio;
    if (pEw->mByte[2] < 64) {
        pEw->mpMove = DAT_004fe700[pEw->mByte[2]];
    } else {
        pEw->mpMove = efc_default_move;
    }
    return (classEFFECT *)pEw;
}

#endif
