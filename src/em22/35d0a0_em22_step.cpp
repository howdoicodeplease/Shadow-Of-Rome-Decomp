// Recovered from em22.cpp: em22_step at 0x35d0a0, 436 bytes.
// group2: em22_step (em2e_step twin)

// em22_step at 0x35d0a0, 436 bytes.

#ifndef RECOVERED_EM22_STEP_CPP
#define RECOVERED_EM22_STEP_CPP

class classOBJ_MODEL;
class classEMNPC_CORE;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                        // +0x0c
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char m19;                  // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;                  // +0x23
    unsigned char _pad_24[0x37 - 0x24];
    unsigned char m37;                  // +0x37
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    unsigned char m4cd;                 // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL *mpTarget;           // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM22_FREE mFree;                    // +0x9a0
};

extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);

unsigned char em22_step(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    unsigned short motion;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 0;
        pFree->m23 = 1;
        switch (pEm->mRno2) {
        case 4:
            motion = 5;
            break;
        case 5:
            motion = 6;
            break;
        case 6:
            motion = 7;
            break;
        case 7:
            motion = 8;
            break;
        }
        pEm->mpMotion_spline->set(motion | 0xa00, 64);
        if (pEm->mRno2 == 4)
            pEm->mRno3++;
        else
            pEm->mRno3 = 10;
        frame_add_set(pEm->mpMotion_spline, 288, 0);
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion_spline, 0) > 40) {
            if (pFree->mDist < 250.0f)
                return 1;
            pEm->mRno3 = 10;
        }
        break;
    case 10:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->m4cd = 1;
            return 1;
        }
        break;
    }
    pEm->mCondition |= 0x12;
    em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 64);
    return 0;
}

#endif
