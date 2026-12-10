// Recovered from em2e.cpp: em2e_step at 0x375340, 304 bytes.
// big10 clean C

// Recovered from em2e.cpp: em2e_step at 0x375340, 304 bytes.
// Enemy 2e side step: picks the step motion from its sub state (3..6),
// then turns toward its target until the motion ends.

#ifndef RECOVERED_EM2E_STEP_CPP
#define RECOVERED_EM2E_STEP_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char mFlag31;          // +0x31
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x266];
    EM2E_FREE mFree;                // +0x9a0
};

extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

void em2e_step(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree;
    unsigned short mot;

    pEm->mCondition |= 0x12;
    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        switch (pEm->mRno2) {
        case 3:
            mot = 5;
            break;
        case 6:
            mot = 7;
            break;
        case 5:
            mot = 8;
            break;
        case 4:
            mot = 6;
            break;
        }
        pFree->mFlag31 = 6;
        pEm->mpMotion->set(mot | 0xa00, 64);
        frame_add_set(pEm->mpMotion, 288, 0);
        pEm->mRno3++;
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mEmnpc_rno1 = 1;
            return;
        }
        break;
    }
    if (pEm->mpTarget) {
        em_com_attack_horming(pEm, pEm->mpTarget, 90);
    }
}

#endif
