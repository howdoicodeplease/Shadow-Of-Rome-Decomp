// Recovered from c_efc05.cpp: efc0511_blood_pool_circle at 0x196240, 260 bytes.
// big10 clean C

#ifndef RECOVERED_EFC0511_BLOOD_POOL_CIRCLE_CPP
#define RECOVERED_EFC0511_BLOOD_POOL_CIRCLE_CPP

class classEFFECT {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;         // +0x10
    unsigned char _pad_12[0x11];
    unsigned char mA;               // +0x23
    unsigned short mAng;            // +0x24
    unsigned char _pad_26[6];
    unsigned char mRno0;            // +0x2c
    unsigned char _pad_2d[0x63];
    int mTimer;                     // +0x90
    unsigned char _pad_94[4];
    unsigned int mSpd;              // +0x98
    unsigned int mAcc;              // +0x9c
};

class classEFC05 : public classEFFECT {
public:
    void efc0511_blood_pool_circle(void);
};

class classSCR_BLOOD {
public:
    void entry(classEFFECT *pEfc, unsigned char type);
};

extern classSCR_BLOOD DAT_0055f960;

void classEFC05::efc0511_blood_pool_circle(void)
{
    switch (mRno0) {
    case 0:
        if (mAcc < mSpd) {
            mAng += (unsigned short)(mSpd >> 16);
            mSpd -= mAcc;
        } else {
            mTimer = (unsigned int)mA >> 1;
            mRno0 = 2;
            DAT_0055f960.entry(this, 1);
        }
        break;
    case 1:
        if (mSpd) {
            mRno0 = 2;
        }
        break;
    case 2:
        if (--mTimer == 0) {
            mRno0 = 3;
        }
        mA = mTimer << 1;
        break;
    case 3:
        mStatus |= 0x8000;
        break;
    }
}

#endif
