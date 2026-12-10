// Recovered from em22.cpp: em22_attack_combo_3 at 0x35b620, 1492 bytes.
// fable2 clean C

// Recovered from em22.cpp: em22_attack_combo_3 at 0x35b620, 1492 bytes.
// Fist combo 3 of em22: opening swing by route type, a stepping punch that
// slides forward, follow-ups by frame, then back to battle mode 20 or 3.

#ifndef RECOVERED_EM22_ATTACK_COMBO_3_CPP
#define RECOVERED_EM22_ATTACK_COMBO_3_CPP

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x30];
    unsigned long m30;                     // +0x30
};

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x382];
    short mLife;                           // +0x382
};

struct EM22_FREE {
    unsigned char _pad_0[0x10];
    short m10;                             // +0x10
    unsigned char _pad_12[0x19 - 0x12];
    unsigned char m19;                     // +0x19
    unsigned char m1a;                     // +0x1a
    unsigned char _pad_1b[0x23 - 0x1b];
    unsigned char m23;                     // +0x23
    unsigned short m24;                    // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char m2c;                     // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;                     // +0x35
    unsigned char m36;                     // +0x36
    unsigned char m37;                     // +0x37
    unsigned char m38;                     // +0x38
    unsigned char m39;                     // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x468 - 0x220];
    unsigned short mDamage_dir;            // +0x468
    unsigned char _pad_46a[0x4c9 - 0x46a];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x651 - 0x524];
    unsigned char mCom_attack_tame_flag;   // +0x651
    unsigned char _pad_652[0x71d - 0x652];
    unsigned char mAttack_result;          // +0x71d
    unsigned char _pad_71e[0x739 - 0x71e];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char m73a;                    // +0x73a
    unsigned char _pad_73b[0x9a0 - 0x73b];
    EM22_FREE mFree;                       // +0x9a0
};

extern float DAT_004232f0[];
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" int Dir_ck(short, short, short);
extern "C" void em22_wep_break_ck(classEMNPC_EX *, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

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

static inline float SinF(int a) { return DAT_004232f0[a & 0xfff]; }
static inline float CosF(int a) { return DAT_004232f0[(a + 0x400) & 0xfff]; }

static inline void em22_pos_add(float *pos, int dir, float spd)
{
    pos[0] += spd * SinF(dir);
    pos[2] += spd * CosF(dir);
}

static inline void em22_attack_init_r(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = &pEm->mFree;

    com_attack_param_init(pEm, (pFree->m24 & 0x10) ? 1 : 0, no);
    pEm->mCom_attack_tame_flag = 1;
}

static inline void em22_attack_init_l(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = &pEm->mFree;

    com_attack_param_init(pEm, (pFree->m24 & 0x1000) ? 2 : 0, no);
    pEm->mCom_attack_tame_flag = 1;
}

static inline unsigned char em22_target_stand_ck(classEMNPC_EX * pEm)
{
    unsigned char r = 0;

    if (pEm->m73a == 2 && pEm->mpTarget != 0 && !(pEm->mpTarget->m30 & 8)) {
        r = 1;
    }
    return r;
}

unsigned char em22_attack_combo_3(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;

    pFree = &pEm->mFree;
    pEm->mCondition |= 0x40000000;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        switch (pEm->m73a) {
        case 0:
            pFree->m19 = 0;
            pFree->m23 = 3;
            pEm->mCondition |= 0x80000000UL;
            em22_attack_init_l(pEm, 6);
            pEm->mpMotion->set(2623, 0);
            pEm->mRno3 = 10;
            break;
        case 1:
        case 2:
            pFree->m19 = 0;
            if (pFree->m24 != 0) {
                pFree->m23 = 3;
            }
            else {
                pFree->m23 = 1;
            }
            pEm->mCondition |= 0x80000000UL;
            em22_attack_init_r(pEm, 18);
            pEm->mpMotion->set(2619, 64);
            pEm->mAttack_result = 0;
            pEm->mRno3 = 2;
            break;
        }
        break;
    case 2:
        pEm->mCondition |= 0x80000000UL;
        em22_attack_init_r(pEm, 18);
        pEm->mpMotion->set(2619, 64);
        pEm->mAttack_result = 0;
        pEm->mRno3++;
        break;
    case 3:
        if (!(seq_get(pEm->mpMotion, 0) & 0x800000)) {
            em22_pos_add(pEm->mPos, pEm->mDir_y, 6.5f);
        }
        if (pEm->mAttack_result & 0x10) {
            pEm->mRno3++;
            pEm->mAttack_result = 0;
            return 0;
        }
        if (frame_no_get(pEm->mpMotion, 0) == 33) {
            se_call(0x1422090a, pEm, pEm->mPos, 0, 0, 0);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 80) {
            if (Dir_ck(pEm->mDir_y, pFree->m10, 512)) {
                return 1;
            }
            em22_attack_init_l(pEm, 19);
            pEm->mpMotion->set(2623, 64);
            pEm->mAttack_result = 0;
            pEm->mRno3 = 5;
        }
        break;
    case 4:
        if (frame_no_get(pEm->mpMotion, 0) > 55) {
            em22_attack_init_l(pEm, 19);
            pEm->mpMotion->set(0x320a3f, 64);
            pEm->mAttack_result = 0;
            pEm->mRno3++;
        }
        break;
    case 5:
        if (frame_no_get(pEm->mpMotion, 0) > 75) {
            em22_attack_init_r(pEm, 20);
            pEm->mpMotion->set(0xb0335, 64);
            pEm->mRno3++;
        }
        break;
    case 6:
        if (pFree->m23 != 0 && frame_no_get(pEm->mpMotion, 0) > 40) {
            pFree->m23 = 0;
            if (pFree->m24 != 0) {
                pFree->m19 = 1;
            }
        }
        if (pEm->mpMotion->end_check(0)) {
            if (em22_target_stand_ck(pEm)) {
                em22_battle_mode_set(pEm, 20);
                return 0;
            }
            return 1;
        }
        break;
    case 10:
        if (pEm->mpMotion->end_check(0)) {
            em22_battle_mode_set(pEm, 3);
            return 0;
        }
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 128);
    em22_wep_break_ck(pEm, -5);
    com_attack_param_set(pEm);
    return 0;
}

#endif
