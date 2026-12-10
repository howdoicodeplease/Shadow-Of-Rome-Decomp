// Recovered from em22.cpp: em22_move_sword_attack at 0x35cc40, 596 bytes.
// tooling clean C

#ifndef RECOVERED_EM22_MOVE_SWORD_ATTACK_CPP
#define RECOVERED_EM22_MOVE_SWORD_ATTACK_CPP

// em22_move_sword_attack at 0x35cc40 (em22.cpp): em22 walks in for a sword
// attack, homing on the target for up to 300 frames. Between 200 and 250
// away it switches to attack mode 32; closer it plays the closing step and
// then attacks when that motion ends. Returns 1 when it gives up.

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                    // +0xc
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;              // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char _pad_36;
    unsigned char m37;              // +0x37
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
};

class classEMNPC_CORE {
public:
    void em_com_attack_horming(classOBJ_MODEL *pTarget, int speed);
};

class classEMNPC_EX : public classEMNPC_CORE {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer;                   // +0x270
    unsigned char _pad_272[0x4c9 - 0x272];
    unsigned char m4c9;             // +0x4c9
    unsigned char _pad_4ca[3];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char m739;             // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                // +0x9a0
};

static inline void em22_mode_set(classEMNPC_EX *pEm, unsigned char mode)
{
    EM22_FREE *pFree = &pEm->mFree;

    pEm->mRno2 = mode;
    pEm->mRno3 = 0;
    pEm->m739 = 0;
    pEm->m4c9 = 0;
    pEm->mFree.m2c = 0;
    pEm->mFree.m35 = 0;
    if (pEm->m4cd < 0) {
        pEm->m4cd = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

unsigned char em22_move_sword_attack(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree = &pEm->mFree;

    if (!pEm->mpTarget) {
        return 1;
    }
    pEm->mCondition |= 2;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m23 = 1;
        pFree->m19 = 0;
        pEm->mpMotion->set(0x1a0a01, 80);
        pEm->mTimer = 300;
        pEm->mRno3++;
    case 1:
        if (pFree->mDist < 250.0f) {
            if (pFree->mDist > 200.0f) {
                em22_mode_set(pEm, 32);
                return 0;
            }
            pFree->m37 = 0;
            pEm->mpMotion->set(2566, 80);
            pEm->mRno3++;
        } else {
            pEm->mpMotion->set(2562, 80);
        }
        if (pEm->mTimer) {
            pEm->mTimer--;
            break;
        }
        return 1;
    case 2:
        if (pEm->mpMotion->end_check(0)) {
            em22_mode_set(pEm, 32);
            return 0;
        }
        break;
    }
    pEm->em_com_attack_horming(pEm->mpTarget, 90);
    return 0;
}

#endif
