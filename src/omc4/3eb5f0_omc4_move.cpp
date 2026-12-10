// Recovered from omc4.cpp: omc4_move at 0x3eb5f0, 292 bytes.
// small thread: omc4_move (inline classMODEL::alpha_set loads the argument before the flag store)

#ifndef RECOVERED_OMC4_MOVE_CPP
#define RECOVERED_OMC4_MOVE_CPP

// omc4_move  0x3eb5f0  (292 bytes)  from omc4.cpp
// Object c4: grows from nothing to full size, stays for 600 frames, then
// fades out two alpha steps a frame and goes to state 2 when invisible.

class classMODEL_BASE {
public:
    void model_scale(void);
};

class classMODEL : public classMODEL_BASE {
public:
    unsigned int mFlag;           // +0x0
    unsigned char _pad_4[0x130 - 0x4];
    unsigned char mAlpha;         // +0x130
    void alpha_set(unsigned char alpha)
    {
        mFlag |= 0x100000;
        mAlpha = alpha;
    }
};

struct OMC4_FREE {
    unsigned char _pad_0[0x15];
    unsigned char mAlpha;         // +0x15
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel; // +0x50
    unsigned char _pad_[0x260 - 0x50 - sizeof(classMODEL)];
    float mScale[3]; // +0x260
    unsigned char _pad_26c[0x270 - 0x26c];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x780 - 0x272];
    OMC4_FREE mFree; // +0x780
};

void omc4_move(classOM *pOm)
{
    OMC4_FREE *pOf = &pOm->mFree;
    classMODEL *pMod = &pOm->mModel;

    switch (pOm->mRno2) {
    case 0:
        pOm->mScale[0] += 0.1f;
        if (pOm->mScale[0] >= 1.0f) {
            pOm->mScale[0] = 1.0f;
            pOm->mTimer0 = 600;
            pOm->mRno2++;
        }
        pOm->mScale[1] = pOm->mScale[2] = pOm->mScale[0];
        pOm->mModel.model_scale();
        break;
    case 1:
        if (--pOm->mTimer0 == 0)
            pOm->mRno2++;
        break;
    case 2:
        if (pOf->mAlpha < 2) {
            pOm->mRno0 = 2;
            pOm->mRno1 = 0;
            pOm->mRno2 = 0;
            pOm->mRno3 = 0;
            pOf->mAlpha = 0;
        } else {
            pOf->mAlpha -= 2;
        }
        pMod->alpha_set(pOf->mAlpha);
        break;
    }
}

#endif
