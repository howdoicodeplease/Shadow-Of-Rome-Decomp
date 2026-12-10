// Recovered from em22.cpp: em22_fake_attack at 0x357c30, 852 bytes.
// em2e_fake_attack template, switch cases ascending

#ifndef RECOVERED_EM22_FAKE_ATTACK_CPP
#define RECOVERED_EM22_FAKE_ATTACK_CPP

// Recovered from em22.cpp: em22_fake_attack at 0x357c30, 852 bytes.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mType;            // +0x02
};

class classOBJ_MODEL;

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                    // +0x0c
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;              // +0x23
    unsigned char _pad_24[0x37 - 0x24];
    unsigned char m37;              // +0x37
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x380 - 0x220];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4cd - 0x384];
    signed char mTimer;             // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x651 - 0x520];
    unsigned char m651;             // +0x651
    unsigned char _pad_652[0x665 - 0x652];
    signed char mCom_damage_type;   // +0x665
    unsigned char _pad_666[0x9a0 - 0x666];
    EM22_FREE mFree;                // +0x9a0
};

extern "C" void throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

unsigned char em22_fake_attack(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree = &pEm->mFree;

    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 0;
        pFree->m23 = 1;
        if (pEm->mCom_damage_type == 0) {
            if (pFree->mDist < 250.0f) {
                pEm->mCondition |= 0xc0000000;
                if (pEm->mpWeapon && pEm->mpWeapon->mType != 188) {
                    throw_param_set(pEm->mpWeapon, -1, 0);
                }
                com_attack_param_init(pEm, 0, 0);
                pEm->m651 = 1;
                pEm->mpMotion->set(0xa42, 64);
                pEm->mRno3 = 10;
            } else {
                pEm->mCondition2 |= 8;
                pEm->mpMotion->set(0xa7a, 64);
                pEm->mTimer = 50;
                pEm->mRno3 = 30;
            }
        } else {
            if (pFree->mDist < 250.0f) {
                pEm->mpMotion->set(0xa78, 64);
                pEm->mTimer = 50;
                pEm->mRno3 = 30;
            } else if (pEm->mLife < pEm->mLife_max / 2) {
                pEm->mpMotion->set(0xa76, 64);
                pEm->mTimer = 150;
                pEm->mRno3 = 20;
            } else {
                pEm->mpMotion->set(0xa77, 64);
                pEm->mTimer = 50;
                pEm->mRno3 = 30;
            }
            pEm->mCondition2 |= 8;
        }
        break;
    case 10:
        pEm->mCondition |= 0x40000000;
        if (frame_no_get(pEm->mpMotion, 0) > 71) {
            pFree->m19 = 1;
        }
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        com_attack_param_set(pEm);
        break;
    case 20:
        if (pEm->mTimer < 10) {
            pFree->m19 = 1;
            pEm->mRno3 = 40;
        }
        break;
    case 30:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xa7d, 64);
            pFree->m19 = 1;
            pEm->mTimer = 1;
            pEm->mRno3 = 40;
        }
        break;
    case 40:
        pEm->mCondition |= 2;
        pEm->mCondition2 |= 8;
        if (pEm->mpMotion->end_check(0)) {
            pEm->mTimer = 1;
            return 1;
        }
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 64);
    return 0;
}

#endif
