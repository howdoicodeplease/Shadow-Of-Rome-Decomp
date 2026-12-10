// Recovered from c_effect_common.cpp: move at 0x1ed2e0, 192 bytes.
// group3 clean C

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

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
    unsigned int move(unsigned int (*pPckt_func)(EFC_PCKT_HEAD *));
};

extern "C" short close(classEFC_PCKT_SYS *, EFC_PCKT_HEAD *);

unsigned int classEFC_PCKT_SYS::move(unsigned int (*pPckt_func)(EFC_PCKT_HEAD *))
{
    unsigned char *pPckt_top;
    EFC_PCKT_HEAD *pHead;
    short pckt_no;
    unsigned int size;
    unsigned int result;

    pckt_no = mUse_top;
    pPckt_top = mBuff;
    size = mSize;
    result = 0;
    while (pckt_no != -1) {
        pHead = (EFC_PCKT_HEAD *)(pPckt_top + (short)pckt_no * size);
        if (!pPckt_func(pHead))
            pckt_no = close(this, pHead);
        else {
            pckt_no = pHead->mNext;
            result++;
        }
    }
    return result;
}

#endif
