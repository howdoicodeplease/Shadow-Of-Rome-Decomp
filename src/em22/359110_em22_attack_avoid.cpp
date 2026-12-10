// Recovered from em22.cpp: em22_attack_avoid at 0x359110, 896 bytes.
// tooling clean C

#ifndef RECOVERED_EM22_ATTACK_AVOID_CPP
#define RECOVERED_EM22_ATTACK_AVOID_CPP

// em22_attack_avoid at 0x359110 (em22.cpp): em22 hops back out of an
// attack (motion 7 or 8 at random), then picks its next mode: pick up a
// weapon when it holds a broken one, otherwise attack or counter.

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int blend);
    unsigned int frame_no_get(unsigned int no);
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

struct WEAPON_INFO {
    unsigned char _pad_0[2];
    unsigned char mNo;              // +0x2
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                    // +0xc
    unsigned char _pad_10[0x16 - 0x10];
    unsigned char m16;              // +0x16
    unsigned char _pad_17[0x19 - 0x17];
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
    unsigned char _pad_272[0x380 - 0x272];
    short m380;                     // +0x380
    short m382;                     // +0x382
    unsigned char _pad_384[0x4c9 - 0x384];
    unsigned char m4c9;             // +0x4c9
    unsigned char _pad_4ca[3];
    signed char m4cd;               // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    WEAPON_INFO *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x739 - 0x520];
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

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

unsigned char em22_attack_avoid(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree = &pEm->mFree;
    unsigned int mot_no;

    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        mot_no = (RAND_STEP() & 1) ? 7 : 8;
        pEm->mpMotion->set(mot_no | 0xa00, 64);
        pEm->mpMotion->frame_add_set(320, 0);
        pEm->m4cd = 15;
        pEm->mRno3++;
    case 1:
        if (pEm->mpMotion->frame_no_get(0) > 40) {
            pEm->m4cd = 1;
            pFree->m16 = 0;
            if (pEm->mpWeapon && pEm->mpWeapon->mNo != 188) {
                em22_mode_set(pEm, 19);
            } else if (pFree->m35) {
                if (RAND_STEP() % 100 < 50) {
                    em22_mode_set(pEm, 17);
                } else {
                    em22_mode_set(pEm, 24);
                }
            } else if (pEm->m382 < pEm->m380 / 2) {
                em22_mode_set(pEm, 26);
            } else {
                em22_mode_set(pEm, 24);
            }
        }
        break;
    }
    pEm->em_com_attack_horming(pEm->mpTarget, 96);
    pEm->mCondition |= 0x20000000;
    return 0;
}

#endif
