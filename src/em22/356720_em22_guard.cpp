// Recovered from em22.cpp: em22_guard at 0x356720, 2128 bytes.
// em22_guard: full C; guard-break type set as switch with empty cases + default (stops delay-slot filling)

#ifndef RECOVERED_EM22_GUARD_CPP
#define RECOVERED_EM22_GUARD_CPP

class classCHARACTER;
class classEMNPC_CORE;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                     // +0x02
};

struct WEP_ATTACK_PARAM_INIT_TBL {
    unsigned char _pad_0[8];
    unsigned char mType;                   // +0x08
    unsigned char _pad_9[0x18 - 9];
    unsigned long mFlag;                   // +0x18
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;              // +0x20
    unsigned char _pad_28[0x90 - 0x28];
    float mPos[4];                         // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                          // +0xb2
    unsigned char _pad_b4[0x634 - 0xb4];
    WEP_ATTACK_PARAM_INIT_TBL * mpWep_param; // +0x634
};

struct EM22_FREE {
    unsigned char _pad_0[4];
    classOBJ_MODEL * mpObj;                // +0x04
    unsigned char _pad_8[4];
    float mDist;                           // +0x0c
    unsigned char _pad_10[0x19 - 0x10];
    unsigned char m19;                     // +0x19
    unsigned char _pad_1a[0x20 - 0x1a];
    unsigned char m20;                     // +0x20
    unsigned char m21;                     // +0x21
    unsigned char _pad_22;
    unsigned char m23;                     // +0x23
    unsigned short m24;                    // +0x24
    unsigned char _pad_26[0x2c - 0x26];
    unsigned char m2c;                     // +0x2c
    unsigned char _pad_2d;
    unsigned char m2e;                     // +0x2e
    unsigned char _pad_2f[0x35 - 0x2f];
    unsigned char m35;                     // +0x35
    unsigned char m36;                     // +0x36
    unsigned char m37;                     // +0x37
    unsigned char m38;                     // +0x38
    unsigned char m39;                     // +0x39
    unsigned char m3a;                     // +0x3a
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
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x248 - 0x220];
    float mSpd_z;                          // +0x248
    unsigned char _pad_24c[12];
    float mRate_z;                         // +0x258
    unsigned char _pad_25c[0x270 - 0x25c];
    short mTimer0;                         // +0x270
    short mTimer1;                         // +0x272
    unsigned char _pad_274[0x4c9 - 0x274];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x739 - 0x524];
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                       // +0x9a0
};

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);
extern "C" float FUN_0011f840(float, float);
extern "C" short Dir_ck(short, short, short);
extern "C" void em22_set_guard_type(classEMNPC_EX *);
extern "C" float sqrtf(float);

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

static inline int guard_break(WEP_ATTACK_PARAM_INIT_TBL * p)
{
    switch (p->mType) {
    case 1: case 4: case 7: case 3: case 6: case 9:
        break;
    default:
        return 0;
    }
    return 1;
}
#define GUARD_BREAK(p) guard_break(p)

unsigned char em22_guard(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree = &pEm->mFree;
    classWEAPON * pWep = pEm->mpWeapon[0];
    WEP_ATTACK_PARAM_INIT_TBL * pWep_param = 0;
    unsigned int mot_no;
    unsigned char rate;
    classOBJ_MODEL * pObj;

    if (pEm->mpTarget) {
        pWep_param = pEm->mpTarget->mpWep_param;
    }
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pEm->mRno3++;
        pFree->m19 = 0;
        pFree->m23 = 0;
        pEm->mSpd_z = 0.0f;
        pEm->mRate_z = 0.0f;
        pEm->mTimer0 = 40;
        pEm->mTimer1 = 5;
        if (pWep && pWep->mId != 188) {
            com_wep_ex_motion_set((classCHARACTER *)pEm, 0, 0);
            mot_no = 220;
            pFree->m20 = 1;
        } else if (pFree->m24) {
            com_wep_ex_motion_set((classCHARACTER *)pEm, 4, 112);
            mot_no = 222;
            if (pFree->m21 > (RAND_STEP() & 1)) {
                pFree->m36 = 1;
            }
            if (pFree->m36) {
                pFree->m20 = 50;
            } else {
                pFree->m20 = 2;
            }
        } else {
            mot_no = 222;
            pFree->m20 = 1;
        }
        pEm->mpMotion->set(mot_no | 0xa00, 64);
        break;
    case 1:
        if (pEm->mTimer1 == 0) {
            if (!(pEm->mpTarget->mCondition & 0xc00000000UL)) {
                unsigned char th;
                rate = RAND_STEP() % 100;
                if (pEm->mpWeapon[0]) {
                    if (pEm->mpWeapon[0]->mId == 188) {
                        th = 35;
                    } else if (pWep_param && (pWep_param->mFlag & 0x4004000000UL)) {
                        th = 80;
                    } else {
                        th = 60;
                    }
                } else if (pEm->mpWeapon[1]) {
                    th = 35;
                } else {
                    th = 60;
                }
                if (rate < th && pWep_param) {
                    switch (pWep_param->mType) {
                    case 1: case 4: case 7: case 3: case 6: case 9:
                        break;
                    default:
                        em22_battle_mode_set(pEm, 29, 1);
                        return 0;
                    }
                }
            }
            pEm->mRno3++;
        }
    case 2:
        if (pEm->mpTarget) {
            em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 128);
            if (pEm->mpTarget->mCondition & 0x40000000) {
                pEm->mTimer0 = 5;
            }
            if (pEm->mpTarget->mCondition & 0x800000000UL) {
                pEm->mTimer0 = 30;
            }
            pObj = pFree->mpObj;
            if (pObj) {
                bool ck = false;
                if (pEm->mpWeapon[0] && pEm->mpWeapon[0]->mId != 188) {
                    ck = true;
                } else if (!pEm->mpWeapon[1]) {
                    ck = true;
                }
                if (ck) {
                    float dz = pEm->mPos[2] - pObj->mPos[2];
                    float dx = pEm->mPos[0] - pObj->mPos[0];
                    if (sqrtf(dx * dx + dz * dz) < 300.0f) {
                        em22_battle_mode_set(pEm, 10);
                        return 0;
                    }
                }
            }
            if (pEm->mTimer1 == 0) {
                if (Dir_ck(pEm->mpTarget->mDir_y,
                           (int)(651.8986f * FUN_0011f840(pEm->mPos[0] - pEm->mpTarget->mPos[0],
                                                          pEm->mPos[2] - pEm->mpTarget->mPos[2])),
                           512)) {
                    pEm->mGuard_flag = 0;
                    return 1;
                }
            }
            if (pFree->m2e > 20 && pWep_param) {
                switch (pWep_param->mType) {
                case 1: case 4: case 7: case 3: case 6: case 9:
                    if (pEm->mpWeapon[0] && pEm->mpWeapon[0]->mId != 188) {
                        em22_battle_mode_set(pEm, 11);
                    } else if (pFree->mDist < 160.0f) {
                        em22_battle_mode_set(pEm, 29);
                    } else {
                        em22_battle_mode_set(pEm, 5);
                    }
                    return 0;
                default:
                    if (!(pEm->mpTarget->mCondition & 0x400000000UL)) {
                        em22_battle_mode_set(pEm, 29);
                        return 0;
                    }
                }
            }
        }
        if (pEm->mTimer1) {
            pEm->mTimer1--;
        } else {
            pEm->mTimer1 = 5;
        }
        if (pEm->mTimer0) {
            if (pEm->mpMotion->end_check(0)) {
                pEm->mpMotion->set(2782, 64);
            }
            pEm->mTimer0--;
        } else {
            pFree->m36 = 0;
            pEm->mGuard_flag = 0;
            pFree->m21 = 0;
            return 1;
        }
        if (pFree->m3a > 50) {
            pFree->m36 = 0;
            pEm->mGuard_flag = 0;
            pFree->m21 = 0;
            return 1;
        }
        break;
    }
    em22_set_guard_type(pEm);
    pEm->mCondition |= 0x20000000;
    return 0;
}

#endif
