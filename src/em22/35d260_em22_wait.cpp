// Recovered from em22.cpp: em22_wait at 0x35d260, 892 bytes.
// big10 clean C

#ifndef RECOVERED_EM22_WAIT_CPP
#define RECOVERED_EM22_WAIT_CPP

// em22_wait at 0x35d260: em22 waits facing its target, turns toward it,
// and sometimes moves on when the target is close.

class classEMNPC_CORE;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;  // +0x30
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;               // +0xc
    short mDir;                // +0x10
    unsigned char _pad_12[0x19 - 0x12];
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
    unsigned char _pad_18[0xb2 - 0x18];
    short mDir_y;              // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classOBJ_MODEL * mpTarget; // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM22_FREE mFree;           // +0x9a0
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);
extern "C" int Dir_ck(short, short, short);

unsigned char em22_wait(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;
    short result;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 1;
        pFree->m23 = 0;
        if (RAND_STEP() & 1)
            pFree->m2c = 1;
        result = Dir_ck(pEm->mDir_y, pFree->mDir, 300);
        if (result < 0) {
            pEm->mRno3 = 10;
            pEm->mpMotion_spline->motion_set(2568, 64);
        } else if (result > 0) {
            pEm->mRno3 = 20;
            pEm->mpMotion_spline->motion_set(2567, 64);
        } else {
            if (pFree->mDist > 350.0f) {
                pEm->mpMotion_spline->motion_set(2560, 64);
            } else {
                pEm->mpMotion_spline->motion_set(2608, 80);
            }
            pEm->mRno3 = 1;
        }
        break;
    case 1:
    case 2:
        result = Dir_ck(pEm->mDir_y, pFree->mDir, 300);
        if (result < 0) {
            pFree->m37 = 0;
            pEm->mRno3 = 10;
            pEm->mpMotion_spline->motion_set(2568, 64);
        } else if (result > 0) {
            pFree->m37 = 0;
            pEm->mRno3 = 20;
            pEm->mpMotion_spline->motion_set(2567, 64);
        } else {
            if (pFree->mDist < 400.0f) {
                pEm->mpMotion_spline->motion_set(2608, 80);
            }
            if (pEm->mpTarget && !(pEm->mpTarget->mCondition2 & 8) && pEm->mRno3 == 1
                && pFree->mDist < 300.0f) {
                if (RAND_STEP() % 3) return 1;
                pEm->mRno3++;
            }
            if (pEm->mpMotion_spline->motion_end_check(0)) return 1;
        }
        break;
    case 10:
        em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 60);
        if (pEm->mpMotion_spline->motion_end_check(0)) return 1;
        break;
    case 20:
        em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 60);
        if (pEm->mpMotion_spline->motion_end_check(0)) return 1;
        break;
    }
    return 0;
}

#endif
