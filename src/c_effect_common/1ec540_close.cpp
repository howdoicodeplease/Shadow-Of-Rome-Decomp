// Recovered from c_effect_common.cpp: close at 0x1ec540, 216 bytes.
// group3 clean C

#ifndef RECOVERED_CLOSE_CPP
#define RECOVERED_CLOSE_CPP

struct EFC_PCKT_HEAD {
    short mPrev;                   // +0x0
    short mNext;                   // +0x2
    short mNo;                     // +0x4
};

class classEFC_PCKT_SYS {
public:
    unsigned char _pad_0[4];
    unsigned short mSize;          // +0x4
    unsigned char _pad_6[2];
    short mUse_top;                // +0x8
    short mUse_end;                // +0xa
    short mFree_top;               // +0xc
    short mFree_end;               // +0xe
    unsigned char mBuff[1];        // +0x10
    short close(EFC_PCKT_HEAD *pHead);
};

#define PCKT(n) ((EFC_PCKT_HEAD *)(pBuff + size * (n)))

short classEFC_PCKT_SYS::close(EFC_PCKT_HEAD *pHead)
{
    unsigned char *pBuff;
    unsigned int size;
    short next_no;

    size = mSize;
    pBuff = mBuff;
    if (pHead->mPrev == -1) {
        if ((mUse_top = pHead->mNext) == -1)
            mUse_end = -1;
        else
            PCKT(pHead->mNext)->mPrev = -1;
    } else {
        if ((PCKT(pHead->mPrev)->mNext = pHead->mNext) == -1)
            mUse_end = pHead->mPrev;
        else
            PCKT(pHead->mNext)->mPrev = pHead->mPrev;
    }
    if (mFree_top == -1) {
        pHead->mPrev = -1;
        mFree_top = mFree_end = pHead->mNo;
    } else {
        pHead->mPrev = mFree_end;
        PCKT(mFree_end)->mNext = pHead->mNo;
        mFree_end = pHead->mNo;
    }
    next_no = pHead->mNext;
    pHead->mNext = -1;
    return next_no;
}

#endif
