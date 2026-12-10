// Recovered from c_pad.cpp: main at 0x12dd40, 288 bytes.
// DeepSeek rewrite (2026-12-09): named base induction pointer fixes the s0/s2 swap

#ifndef RECOVERED_MAIN_CPP
#define RECOVERED_MAIN_CPP

// Recovered from c_pad.cpp: classPAD::main at 0x12dd40, 288 bytes.
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void *memset(void *, int, unsigned int);

struct PAD_DATA {
    unsigned char _pad_0[0x14];
    unsigned char mStick[4];
    unsigned char _pad_18[0x24 - 0x18];
};
struct PAD_CUSTOM {
    unsigned char _pad_0[0x14];
};
struct PAD_OUT {
    PAD_DATA mData;
    PAD_CUSTOM mCustom;
    int mPort;
};
struct PAD_WORK {
    unsigned char mOpen;
    unsigned char _pad_1[6];
    signed char mSlot;
    unsigned char _pad_8[0xc0 - 8];
    PAD_DATA mData;
    PAD_CUSTOM mCustom;
    unsigned char _pad_f8[0x1fc - 0xf8];
};

class classPAD {
public:
    unsigned char _pad_0[0x500];
    PAD_WORK mWork[5];
    PAD_OUT mOut[16];
    void main();
    void pad_read(PAD_WORK *);
    void pad_vib(PAD_WORK *);
};

void classPAD::main()
{
    int i;
    PAD_OUT *pOut;
    PAD_WORK *pW;
    PAD_WORK *pBase;
    int slot;
    int j;
    for (i = 0; i < 16; i++) {
        pOut = &mOut[i];
        memset(&pOut->mData, 0, 36);
        memset(&pOut->mCustom, 0, 20);
        pOut->mData.mStick[0] = 0x80;
        pOut->mData.mStick[1] = 0x80;
        pOut->mData.mStick[2] = 0x80;
        pOut->mData.mStick[3] = 0x80;
    }
    j = 0;
    pBase = (PAD_WORK *)this;
    for (; j < 5; j++) {
        pW = (PAD_WORK *)((unsigned char *)pBase + 0x500);
        if (pW->mOpen) {
            pad_read(pW);
            pad_vib(pW);
            slot = pW->mSlot;
            if (slot >= 0) {
                memcpy(&mOut[slot].mData, (unsigned char *)pBase + 0x5c0, 36);
                memcpy(&mOut[slot].mCustom, (unsigned char *)pBase + 0x5e4, 20);
                mOut[(int)slot].mPort = j;
            }
        }
        pBase++;
    }
}

#endif
