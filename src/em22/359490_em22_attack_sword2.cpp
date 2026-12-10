// Recovered from em22.cpp: em22_attack_sword2 at 0x359490, 1048 bytes.
// fable2 clean C

// Recovered from em22.cpp: em22_attack_sword2 at 0x359490, 1048 bytes.
// Sword combo of em22: first slash, a second one at frame 39, then by random
// either a third slash, the finish or back to battle mode 29. A blocked hit
// wears the sword down and a broken sword starts the recoil damage.

#ifndef RECOVERED_EM22_ATTACK_SWORD2_CPP
#define RECOVERED_EM22_ATTACK_SWORD2_CPP

class classOBJ_MODEL;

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
    unsigned char _pad_0[0x19];
    unsigned char m19;                     // +0x19
    unsigned char m1a;                     // +0x1a
    unsigned char _pad_1b[0x23 - 0x1b];
    unsigned char m23;                     // +0x23
    unsigned char _pad_24[0x2c - 0x24];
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
    unsigned char _pad_28[0xe0 - 0x28];
    float (*mpMat)[4];                     // +0x0e0
    unsigned char _pad_e4[0x21c - 0xe4];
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
    unsigned char _pad_524[0x71d - 0x524];
    unsigned char mAttack_result;          // +0x71d
    unsigned char _pad_71e[0x739 - 0x71e];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                       // +0x9a0
};

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" void life_set(classWEAPON *, int, int);
extern "C" int Dir_base_get(float (*)[4], int);
extern "C" void com_damage_init(classEMNPC_EX *, int, int, int, int, signed char);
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

unsigned char em22_attack_sword2(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    classWEAPON *pWep;

    pWep = pEm->mpWeapon[0];
    pFree = &pEm->mFree;
    if (!pWep) {
        return 1;
    }
    pEm->mCondition |= 0x40000000;
    switch (pEm->mRno3) {
    case 0:
        pFree->m19 = 0;
        pFree->m23 = 1;
        pEm->mCondition |= 0x80000000UL;
        com_wep_ex_motion_set(pEm, 0, 0);
        com_attack_param_init(pEm, 1, 28);
        pEm->mpMotion->set(2670, 64);
        frame_add_set(pEm->mpMotion, 288, 0);
        pEm->mAttack_result = 0;
        pEm->mRno3++;
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion, 0) >= 39) {
            pFree->m19 = 0;
            pFree->m23 = 1;
            pEm->mCondition |= 0x80000000UL;
            com_wep_ex_motion_set(pEm, 0, 0);
            com_attack_param_init(pEm, 1, 29);
            pEm->mpMotion->set(2159, 64);
            frame_add_set(pEm->mpMotion, 288, 0);
            pEm->mAttack_result = 0;
            if ((unsigned char)(RAND_STEP() % 100) < 60) {
                pEm->mRno3++;
            }
            else if ((unsigned char)(RAND_STEP() % 100) < 50) {
                pEm->mRno3 = 10;
            }
            else {
                pEm->mRno3 = 3;
            }
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion, 0) >= 39) {
            pFree->m19 = 0;
            pFree->m23 = 1;
            pEm->mCondition |= 0x80000000UL;
            com_wep_ex_motion_set(pEm, 0, 0);
            com_attack_param_init(pEm, 1, 27);
            pEm->mpMotion->set(0xa0f4a, 64);
            frame_add_set(pEm->mpMotion, 288, 0);
            pEm->mAttack_result = 0;
            pEm->mRno3++;
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    case 10:
        if (frame_no_get(pEm->mpMotion, 0) >= 55) {
            em22_battle_mode_set(pEm, 29);
            return 0;
        }
        break;
    }
    com_attack_param_set(pEm);
    if (pEm->mAttack_result & 0x50) {
        life_set(pWep, 0, -50);
        pEm->mAttack_result &= 0xaf;
        if (pWep->mLife <= 0) {
            com_damage_init(pEm, 15, Dir_base_get(pEm->mpMat, pEm->mDamage_dir) ^ 1, 0, 10, 0);
            pFree->m1a = 0;
            pEm->mGuard_flag = 0;
            pFree->m23 = 0;
            return 0;
        }
    }
    em_com_attack_horming(pEm, pEm->mpTarget, 96);
    return 0;
}

#endif
