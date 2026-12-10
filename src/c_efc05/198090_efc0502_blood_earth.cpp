// Recovered from c_efc05.cpp: efc0502_blood_earth at 0x198090, 228 bytes.
// big10 clean C

// Recovered from c_efc05.cpp: classEFC05::efc0502_blood_earth at 0x198090.
// Blood pool on the ground: waits out its timer, enters the screen blood
// effect, waits for the trigger flag, then fades its alpha out by mTimer per
// frame and finally marks itself for deletion.

#ifndef RECOVERED_EFC0502_BLOOD_EARTH_CPP
#define RECOVERED_EFC0502_BLOOD_EARTH_CPP

class classEFFECT;

class classSCR_BLOOD {
public:
    void entry(classEFFECT *pEfc, unsigned char type);
};

class classEFC05 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x20 - 0x12];
    unsigned char mCol[4];          // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mStep;            // +0x2c
    unsigned char _pad_2d[0x90 - 0x2d];
    unsigned int mTimer;            // +0x90
    unsigned int mWait;             // +0x94
    unsigned int mTrigger;          // +0x98

    void efc0502_blood_earth(void);
};

extern classSCR_BLOOD DAT_0055f960;

void classEFC05::efc0502_blood_earth(void)
{
    switch (mStep) {
    case 0:
        mStep = 1;
    case 1:
        if (mWait-- != 0) {
            mStep = 3;
            DAT_0055f960.entry((classEFFECT *)this, 0);
        }
        break;
    case 2:
        if (mTrigger != 0) {
            mStep = 3;
        }
        break;
    case 3:
        if (mTimer < mCol[3]) {
            mCol[3] -= (unsigned char)mTimer;
        } else {
            mStep = 4;
        }
        break;
    case 4:
        mStatus |= 0x8000;
        break;
    }
}

#endif
