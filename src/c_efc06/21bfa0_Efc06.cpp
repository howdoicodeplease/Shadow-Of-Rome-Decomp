// Recovered from c_efc06.cpp: Efc06 at 0x21bfa0, 348 bytes.
// flare inline: pRno is an inline local (unsigned char *pRno = pEfc->mRno), not a parameter, so the pointer stays in v1; pTimer is block-scoped inside case 1

#ifndef RECOVERED_EFC06_CPP
#define RECOVERED_EFC06_CPP

// Efc06  0x21bfa0  (348 bytes)
// Effect 06 (torch fire) per-frame program: sub-types 0-2 run their own
// programs; type 3 is a timed flare that waits a random 1-16 frames, burns,
// then counts down its life and ends.

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

class classEFFECT {
public:
    unsigned char _pad_0[3];
    unsigned char mType;            // +0x3
    unsigned char _pad_4[0x10 - 4];
    unsigned short mFlag;           // +0x10
    unsigned char _pad_12[0x23 - 0x12];
    unsigned char mLife;            // +0x23
    unsigned short mCnt;            // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char mRno[4];          // +0x2c
    unsigned char _pad_30[0x90 - 0x30];
    int mTimer;                     // +0x90
};

class classEFC06 : public classEFFECT {
public:
    void efc0600_torch();
    void efc0601_fire_children();
    void efc0602_fire();
};

// the flare program, an inline over the rno byte (retail addresses it
// through one pointer)
static inline void efc0603_flare(classEFFECT *pEfc)
{
    unsigned char *pRno = pEfc->mRno;

    switch (*pRno) {
    case 0:
        *pRno = 1;
    case 1:
        pEfc->mCnt++;
        {
        int *pTimer = &pEfc->mTimer;
        if (--pEfc->mTimer == 0) {
        *pTimer = (RAND_STEP() & 0xf) + 1;
        *pRno = 2;
        }
        }
        break;
    case 2:
        if (--pEfc->mTimer == 0)
        *pRno = 3;
        break;
    case 3:
        if (--pEfc->mLife == 0)
        pEfc->mFlag |= 0x8000;
        break;
    }
}

void Efc06(classEFFECT *pEfc)
{
    switch (pEfc->mType) {
    case 0:
        ((classEFC06 *)pEfc)->efc0600_torch();
        break;
    case 1:
        ((classEFC06 *)pEfc)->efc0601_fire_children();
        break;
    case 2:
        ((classEFC06 *)pEfc)->efc0602_fire();
        break;
    case 3:
        efc0603_flare(pEfc);
        break;
    }
}

#endif
