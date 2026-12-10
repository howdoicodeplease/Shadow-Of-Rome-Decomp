// Recovered from om42.cpp: om42_item_wait at 0x2f3590, 316 bytes.
// om42_item_wait

#ifndef RECOVERED_OM42_ITEM_WAIT_CPP
#define RECOVERED_OM42_ITEM_WAIT_CPP

// om42_item_wait at 0x2f3590 (316 bytes, om42.cpp).

class classMODEL_BASE;
class classMODEL;

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    unsigned char mRno1;       // +0x15
    unsigned char mRno2;       // +0x16
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[2];
    unsigned char mFree2;      // +0x1a
    unsigned char mFree3;      // +0x1b
    unsigned char _pad_1c[0x50 - 0x1c];
    unsigned char mModel[0x90 - 0x50]; // +0x50
    float mPos[4];             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir;                // +0xb2
    unsigned char _pad_b4[0x272 - 0xb4];
    short mTimer1;             // +0x272
    unsigned char _pad_274[0x3a2 - 0x274];
    short mDir_base;           // +0x3a2
};

extern float DAT_004232f0[];
inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }

extern "C" void set_parts_all_semi(classMODEL_BASE *, unsigned long, unsigned int);

void om42_item_wait(classOM * pOm)
{
    classMODEL * pMod;

    pMod = (classMODEL *)pOm->mModel;
    pOm->mDir = pOm->mDir_base + 512.0f * SIN(++pOm->mFree2 << 4);
    switch (pOm->mRno3) {
    case 0:
        if (pOm->mFree3) {
            pOm->mRno3 = 1;
            pOm->mTimer1 = 32;
        }
        break;
    case 1:
        if (--pOm->mTimer1 <= 0) {
            pOm->mRno0 = 1;
            pOm->mRno1 = 2;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            set_parts_all_semi((classMODEL_BASE *)pMod, 100, 32);
        } else {
            pOm->mPos[1] += 30.0f;
            set_parts_all_semi((classMODEL_BASE *)pMod, ((unsigned long)(pOm->mTimer1 * 4) << 32) | 100, 32);
        }
        break;
    }
}

#endif
