// Recovered from em22.cpp: em22_plead_life at 0x359a50, 596 bytes.
// em22 plead life: plead motion, timer, switch to battle mode on approach

#ifndef RECOVERED_EM22_PLEAD_LIFE_CPP
#define RECOVERED_EM22_PLEAD_LIFE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classOBJ_MODEL;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    void throw_param_set(int, classOBJ_MODEL *);
};

struct EM22_FREE {
    unsigned char _pad_0[0xc];
    float mDist;                    // +0x0c
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x23 - 0x1a];
    unsigned char m23;              // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char m36;              // +0x36
    unsigned char m37;              // +0x37
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    int mTimer;                     // +0x270
    unsigned char _pad_274[0x4c9 - 0x274];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char m651;             // +0x651
    unsigned char _pad_652[0x739 - 0x652];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                // +0x9a0
    void com_attack_param_init(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *, int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no, int flag = 0)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = flag;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

unsigned char em22_plead_life(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    classWEAPON *pWep;

    pFree = &pEm->mFree;
    if (!pEm->mpTarget)
        return 1;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m23 = 0;
        pFree->m19 = 1;
        pEm->mpMotion->set(0xae7, 64);
        pEm->com_attack_param_init(0, 0);
        pEm->m651 = 1;
        pEm->mRno3++;
        pEm->mTimer = 570;
        pWep = pEm->mpWeapon[0];
        if (pWep && pWep->mId != 188) {
            pWep->throw_param_set(-1, 0);
        }
    case 1:
        if (pEm->mTimer) {
            pEm->mTimer--;
            if (pFree->mDist < 350.0f && pEm->mTimer < 450) {
                pFree->m23 = 1;
                pFree->m19 = 0;
                if (pEm->mpTarget->mCondition & 0x80000000UL) {
                    em22_battle_mode_set(pEm, 26);
                    return 0;
                }
            }
        } else {
            em22_battle_mode_set(pEm, 20);
            return 0;
        }
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(0xae8, 64);
            return 1;
        }
        break;
    }
    pEm->em_com_attack_horming((classOBJ_MODEL *)pEm->mpTarget, 48);
    return 0;
}

#endif
