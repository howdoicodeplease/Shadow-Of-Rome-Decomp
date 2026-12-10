// Recovered from em22.cpp: em22_run at 0x35d5e0, 332 bytes.
// em22_run

#ifndef RECOVERED_EM22_RUN_CPP
#define RECOVERED_EM22_RUN_CPP

// em22_run at 0x35d5e0 (332 bytes, em22.cpp).

class classEMNPC_CORE;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;               // +0xc
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char m19;         // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;         // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char m2c;         // +0x2c
    unsigned char _pad_2d[0x37 - 0x2d];
    unsigned char m37;         // +0x37
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[23];
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;  // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;             // +0x270
    unsigned char _pad_272[0x514 - 0x272];
    classOBJ_MODEL * mpTarget; // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM22_FREE mFree;           // +0x9a0
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);

unsigned char em22_run(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pFree->m23 = 0;
        pFree->m37 = 0;
        pFree->m19 = 1;
        if (RAND_STEP() & 1)
            pFree->m2c = 1;
        pEm->mCondition |= 2;
        pEm->mpMotion_spline->motion_set(2562, 64);
        pEm->mTimer0 = 120;
        pEm->mRno3++;
        break;
    case 1:
        if (pEm->mTimer0) {
            pEm->mTimer0--;
            pEm->mpMotion_spline->motion_end_check(0);
            if (pFree->mDist < 250.0f)
                return 1;
        } else {
            return 1;
        }
        break;
    }
    pEm->mCondition |= 0xa;
    em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 96);
    return 0;
}

#endif
