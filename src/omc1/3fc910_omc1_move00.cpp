#ifndef RECOVERED_OMC1_MOVE00_CPP
#define RECOVERED_OMC1_MOVE00_CPP

// Recovered from omc1.cpp: omc1_move00 at 0x3fc910, 152 bytes.
// If mFree0 is clear, nothing happens.  State 0 advances mRno3 and draws a
// character from the 32-bit LCG/XOR at 0x4ec270:
//     r = ((x << 1) + (x >> 31) + 1) ^ 0x873ca9e5;
//     x = r;
//     mTimer0 = (r & 0x1f) + 0x30;
// The local r is required: reading DAT_004ec270 again after the store makes
// MWCC reload the global instead of forwarding v1.  `<< 1` (not `* 2`) gives
// retail's sll-then-srl order.  State 1 decrements mTimer0 and, when the old
// value was already 0, sets mRno2 = 1 and returns mRno3 to 0.

extern unsigned int DAT_004ec270;

class classOM {
public:
    unsigned char pad0[0x16];
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;
    unsigned char pad1[0x270 - 0x19];
    short mTimer0;
};

void omc1_move00(classOM *pOm)
{
    if (pOm->mFree0 == 0)
        return;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        unsigned int r = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5;
        DAT_004ec270 = r;
        pOm->mTimer0 = (r & 0x1f) + 0x30;
        break;
    case 1:
        if (pOm->mTimer0-- > 0)
            break;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
        break;
    }
}

#endif
