// Recovered from em22.cpp: em22_attack_combo_1 at 0x35bc00, 2076 bytes.
// fable2 clean C

// Recovered from em22.cpp: em22_attack_combo_1 at 0x35bc00, 2076 bytes.
// Fist combo 1 of em22: wind-up, a stepping jab that slides by the target
// distance, up to four follow-ups (cut short by random when the hit misses),
// then the next battle mode by route type and distance.

#ifndef RECOVERED_EM22_ATTACK_COMBO_1_CPP
#define RECOVERED_EM22_ATTACK_COMBO_1_CPP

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
    unsigned char _pad_0[0xc];
    float mDist;                           // +0x0c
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
    unsigned char _pad_0[0x11];
    unsigned char m11;                     // +0x011
    unsigned char _pad_12[0x16 - 0x12];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long m30;                     // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x248 - 0x220];
    float mSpd_z;                          // +0x248
    unsigned char _pad_24c[0x468 - 0x24c];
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
    unsigned char m73b;                    // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EM22_FREE mFree;                       // +0x9a0
};

extern float DAT_004232f0[];
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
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

static inline unsigned char em22_combo_next_ck(classEMNPC_EX * pEm)
{
    unsigned char r;

    if (pEm->mpTarget) {
        if ((pEm->mAttack_result & 0x10) && (pEm->mpTarget->m30 & 2)) {
            r = 1;
        }
        else {
            r = 0;
        }
        if (!r) {
            if (RAND_STEP() % 3 == 0) {
                r = 1;
            }
        }
    }
    else {
        r = 1;
    }
    return r;
}

unsigned char em22_attack_combo_1(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;

    pFree = &pEm->mFree;
    pEm->mCondition |= 0x40000000;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 1;
        pFree->m23 = 0;
        pEm->mCondition |= 0x80000000UL;
        com_attack_param_init(pEm, 0, 0);
        pEm->mCom_attack_tame_flag = 1;
        pEm->mpMotion->set(0x1a0fb6, 64);
        se_call(0x3022090b, pEm, pEm->mPos, 0, 0, 0);
        frame_add_set(pEm->mpMotion, 384, 0);
        pFree->m19 = 1;
        pEm->mRno3++;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) > 90) {
            pEm->mCondition |= 0x80000000UL;
            if (pEm->m73a == 0) {
                em22_attack_init_r(pEm, 7);
                pFree->m19 = 0;
                if (pFree->m24 != 0) {
                    pFree->m23 = 3;
                }
                else {
                    pFree->m23 = 1;
                }
                pEm->mpMotion->set(2615, 64);
                pEm->mRno3 = 20;
            }
            else {
                em22_attack_init_r(pEm, 10);
                pEm->mpMotion->set(2613, 64);
                if (pFree->mDist - 96.0f > 0.0f) {
                    pEm->mSpd_z = 3.0f;
                }
                else {
                    pEm->mSpd_z = 0.0f;
                }
                pFree->m19 = 0;
                pEm->mRno3++;
            }
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) <= 19) {
            em22_pos_add(pEm->mPos, pEm->mDir_y, pEm->mSpd_z);
        }
        if (frame_no_get(pEm->mpMotion, 0) > 20) {
            em22_attack_init_l(pEm, 11);
            pEm->mpMotion->set(0x50a34, 64);
            pEm->mRno3++;
        }
        break;
    case 3:
        if (frame_no_get(pEm->mpMotion, 0) > 25) {
            em22_attack_init_r(pEm, 12);
            pEm->mpMotion->set(0x50a37, 64);
            pEm->mAttack_result = 0;
            pEm->mRno3++;
        }
        break;
    case 4:
        if (frame_no_get(pEm->mpMotion, 0) > 27) {
            if (em22_combo_next_ck(pEm)) {
                em22_attack_init_l(pEm, 13);
                pEm->mpMotion->set(0x50a38, 64);
                pEm->mAttack_result &= 0xef;
                pEm->mRno3++;
            }
            else {
                pEm->mRno3 = 20;
            }
        }
        break;
    case 5:
        if (frame_no_get(pEm->mpMotion, 0) > 30) {
            em22_attack_init_r(pEm, 14);
            pEm->mpMotion->set(0x50f39, 64);
            pEm->mAttack_result = 0;
            pEm->mRno3++;
        }
        break;
    case 6:
        if (pEm->mAttack_result & 0x10) {
            pFree->m23 = 0;
            if (pFree->m24 != 0) {
                pFree->m19 = 1;
            }
            pEm->mRno3++;
        }
        if (frame_no_get(pEm->mpMotion, 0) > 90) {
            if (pEm->m11 != 2) {
                pFree->m23 = 0;
                pEm->mRno3++;
            }
            else {
                em22_battle_mode_set(pEm, 10);
            }
            return 0;
        }
        break;
    case 7:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    case 20:
        if (pEm->mpMotion->end_check(0)) {
            if (pEm->mpTarget != 0 && !(pEm->m30 & 8)) {
                switch (pEm->m73b) {
                case 0:
                case 1:
                    if (pFree->mDist < 250.0f) {
                        em22_battle_mode_set(pEm, 17);
                        return 0;
                    }
                    em22_battle_mode_set(pEm, 20);
                    return 0;
                case 2:
                    em22_battle_mode_set(pEm, 20);
                    return 0;
                }
            }
            return 1;
        }
        break;
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 96);
    em22_wep_break_ck(pEm, -5);
    com_attack_param_set(pEm);
    return 0;
}

#endif
