// emfa_move_guard at 0x4017c0 (emfa.cpp).
// emfa holds its guard: state 0 picks the guard motion by weapon type (or
// leaves at once), state 1 waits for the target's attack and may counter or
// dodge, state 2 keeps guarding until the timers run out.

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;                // +0x4e8
};

class WEP_ATTACK_PARAM_INIT_TBL {
public:
    unsigned char _pad_0[8];
    unsigned char mType;                // +0x8
    unsigned char _pad_9[0x18 - 9];
    unsigned long mAttr;                // +0x18
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int);
    virtual void motion_set(int, int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;          // +0x30
    unsigned char _pad_38[0x634 - 0x38];
    WEP_ATTACK_PARAM_INIT_TBL *mpCom_attack_param; // +0x634
    int com_wep_ex_motion_calc(int);
    void com_wep_ex_motion_set(int, int);
};

struct EMFA_FREE {
    unsigned char _pad_0[4];
    classWEAPON *mpWep;                 // +0x4
    float mDist;                        // +0x8
    short mDir;                         // +0xc
    unsigned char _pad_e[6];
    short m14;                          // +0x14
    unsigned char m16;                  // +0x16
    unsigned char m17;                  // +0x17
    unsigned char _pad_18[6];
    unsigned char mGuard;               // +0x1e
    unsigned char mAtk_cnt;             // +0x1f
    unsigned char m20;                  // +0x20
    unsigned char _pad_21[2];
    unsigned char mWait_cnt;            // +0x23
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                      // +0x270
    short mTimer1;                      // +0x272
    unsigned char _pad_274[0x4c9 - 0x274];
    signed char mGuard_flag;            // +0x4c9
    unsigned char _pad_4ca[0x514 - 0x4ca];
    classCHARACTER *mpTarget;           // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon[2];           // +0x51c
    unsigned char _pad_524[0x738 - 0x524];
    unsigned char mEmnpc_rno0;          // +0x738
    unsigned char mEmnpc_rno1;          // +0x739
    unsigned char mEmnpc_rno2;          // +0x73a
    unsigned char mEmnpc_rno3;          // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;                    // +0x9a0
    int around_wall_check(int, float, int);
    int com_wep_ex_motion_calc(int);
    void com_wep_ex_motion_set(int, int);
};

extern unsigned int DAT_004ec270;
#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

short Dir_ck(short, short, short);

static unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm)
{
    classWEAPON *pWep_rh = pEm->mpWeapon[0];
    classWEAPON *pWep_lh = pEm->mpWeapon[1];
    unsigned char result;
    if (pWep_rh != 0) {
        if ((pWep_rh->mAttr & (4UL << 48)) != 0)
            result = 3;
        else if ((pWep_rh->mAttr & (8UL << 48)) != 0)
            result = 4;
        else
            result = 2;
    }
    else if (pWep_lh != 0)
        result = 1;
    else
        result = 0;
    return result;
}

static inline void emfa_mode_set(classEMNPC_EX *pEm, int rno0, int rno1)
{
    pEm->mFree.m16 = 0;
    pEm->mEmnpc_rno0 = rno0;
    pEm->mEmnpc_rno1 = rno1;
    pEm->mEmnpc_rno2 = 0;
    pEm->mEmnpc_rno3 = 0;
}

static inline unsigned char emfa_hold_ck(classEMNPC_EX *pEm)
{
    unsigned char result;

    result = 0;
    if (pEm->mpTarget->mCondition2 & 0x100000002UL) {
        result = 1;
    }
    return result;
}

static inline unsigned char emfa_guard_area_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree;
    unsigned char flag;

    pFree = &pEm->mFree;
    flag = 0;
    if (pFree->mDist > 650.0f) {
        flag |= 1;
    }
    if (Dir_ck(pEm->mDir_y, pFree->mDir, 512)) {
        flag |= 2;
    }
    return flag;
}

unsigned char emfa_move_guard(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree;
    classWEAPON *pWep;
    classWEAPON *pWep_rh;
    classCHARACTER *pChr;
    WEP_ATTACK_PARAM_INIT_TBL *pWep_param;
    int mot_no;
    unsigned char result;
    unsigned char rate;

    pFree = &pEm->mFree;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pFree->m17 = 0;
        switch (emfa_wep_type_ck(pEm)) {
        case 0:
            mot_no = 220;
            pEm->com_wep_ex_motion_set(4, 186);
            pFree->mGuard = 1;
            break;
        case 2:
        case 1:
            if (emfa_hold_ck(pEm)) {
                pFree->mGuard = 0;
                pFree->m14 = 0;
                pFree->m20 = 0;
                return 1;
            }
            if (pEm->mpWeapon[1]) {
                mot_no = 252;
                pFree->mGuard = 2;
            } else {
                mot_no = 222;
                pFree->mGuard = 1;
            }
            break;
        case 3:
            if ((pEm->mpTarget->mCondition2 & 0x100000002UL) && RAND() % 100 < 60) {
                if (!emfa_guard_area_ck(pEm)) {
                    if (pFree->mDist > 480.0f) {
                        emfa_mode_set(pEm, 22, 0);
                    } else if (RAND() % 100 < 50) {
                        emfa_mode_set(pEm, 29, 0);
                    } else {
                        pFree->mGuard = 0;
                        pFree->m14 = 20;
                        pFree->m20 = 0;
                        return 1;
                    }
                    return 0;
                }
            }
            mot_no = 220;
            pFree->mGuard = 49;
            break;
        case 4:
            if (pEm->mpTarget->mCondition2 & 0x100000002UL) {
                pFree->m20 = 0;
                pFree->mGuard = 0;
                pFree->m14 = 0;
                return 1;
            }
            mot_no = 220;
            pFree->mGuard = 49;
            break;
        default:
            emfa_mode_set(pEm, 1, 1);
            pFree->m14 = 0;
            pFree->m20 = 0;
            return 1;
        }
        pEm->com_wep_ex_motion_set(pEm->com_wep_ex_motion_calc(0), 0);
        pEm->mpMotion_spline->motion_set(mot_no | 0xa00, 80);
        pEm->mTimer0 = 10;
        pEm->mTimer1 = 12;
        pEm->mEmnpc_rno2++;
        break;
    case 1:
        if (pEm->mTimer1 == 0) {
            pChr = pEm->mpTarget;
            if (!(pChr->mCondition & 0xc08000000UL) && (result = 0, pChr) && (pWep_param = pChr->mpCom_attack_param)) {
                rate = 0;
                if (pWep_param->mAttr & 0x6004000000UL) {
                    rate += 40;
                }
                switch (emfa_wep_type_ck(pEm)) {
                case 0:
                    rate += 100;
                    break;
                case 1:
                    rate = 10;
                    break;
                case 2:
                    rate += 10;
                    break;
                case 3:
                    rate = 20;
                    break;
                case 4:
                    rate = 0;
                    break;
                }
                if (RAND() % 100 < rate) {
                    result = 1;
                }
                if (result) {
                    switch (pWep_param->mType) {
                    case 1:
                    case 4:
                    case 7:
                        break;
                    case 3:
                    case 6:
                    case 9:
                        switch (emfa_wep_type_ck(pEm)) {
                        case 0:
                        case 1:
                            if (!pEm->around_wall_check(14, 200.0f, 16)) {
                                pEm->mGuard_flag = 0;
                                emfa_mode_set(pEm, 4, 0);
                                pFree->m20 = 0;
                                return 0;
                            }
                        case 3:
                            if (RAND() % 100 < 40) {
                                pEm->mGuard_flag = 0;
                                emfa_mode_set(pEm, 39, 0);
                                pFree->m20 = 0;
                                return 0;
                            }
                            break;
                        }
                        break;
                    default:
                        pFree->m14 = 0;
                        pEm->mGuard_flag = 0;
                        pFree->m20 = 0;
                        switch (emfa_wep_type_ck(pEm)) {
                        case 3:
                            emfa_mode_set(pEm, 39, 0);
                            return 0;
                        default:
                            emfa_mode_set(pEm, 4, 2);
                            return 0;
                        }
                    }
                }
            }
            pEm->mEmnpc_rno2++;
        }
    case 2:
        if (pEm->mpTarget) {
            if (pEm->mpTarget->mCondition & 0x80000000UL) {
                pEm->mTimer1 = 8;
            }
            if (pEm->mpTarget->mCondition & 0x40000000UL) {
                pEm->mTimer0 = 10;
            }
            if ((pEm->mpTarget->mCondition & 0x808000000UL) && (pWep = pFree->mpWep)) {
                result = 0;
                if (pEm->mpWeapon[1]) {
                    result = 1;
                }
                if ((pWep_rh = pEm->mpWeapon[0]) && (pWep_rh->mAttr & 3) == 3) {
                    result = 1;
                }
                if (result) {
                    pFree->mpWep = pWep;
                    pEm->mTimer0 = 10;
                } else {
                    pEm->mGuard_flag = 0;
                    emfa_mode_set(pEm, 4, 2);
                    pFree->m20 = 0;
                    return 0;
                }
            }
            if (pFree->mAtk_cnt > 15) {
                pChr = pEm->mpTarget;
                if (!(pChr->mCondition & (4UL << 32))) {
                    result = 0;
                    if (pChr) {
                        result = 1;
                    }
                    if (result) {
                        pWep_param = pChr->mpCom_attack_param;
                    } else {
                        pWep_param = 0;
                    }
                    if (pWep_param) {
                        result = 1;
                    }
                    if (result) {
                        switch (pWep_param->mType) {
                        case 1:
                        case 4:
                        case 7:
                            break;
                        case 3:
                        case 6:
                        case 9:
                            switch (emfa_wep_type_ck(pEm)) {
                            case 0:
                                if (!pEm->around_wall_check(14, 200.0f, 16)) {
                                    emfa_mode_set(pEm, 4, 0);
                                    pFree->m20 = 0;
                                    return 0;
                                }
                                break;
                            }
                            break;
                        default:
                            pFree->m14 = 0;
                            pEm->mGuard_flag = 0;
                            emfa_mode_set(pEm, 4, 2);
                            pFree->m20 = 0;
                            return 0;
                        }
                    }
                }
                if (pFree->mAtk_cnt == 15 && RAND() % 100 < 50 && pEm->mpTarget
                    && (pWep_param = pEm->mpTarget->mpCom_attack_param)) {
                    switch (pWep_param->mType) {
                    case 1:
                    case 4:
                    case 7:
                    case 3:
                    case 6:
                    case 9:
                        pFree->m14 = 0;
                        pEm->mGuard_flag = 0;
                        pFree->m20 = 0;
                        return 1;
                    }
                }
            }
        }
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        } else {
            pEm->mGuard_flag = 0;
            pFree->m20 = 0;
            return 1;
        }
        if (pEm->mTimer1) {
            pEm->mTimer1--;
        } else {
            pEm->mTimer1 = 40;
        }
        if (pFree->mWait_cnt > 40) {
            pEm->mGuard_flag = 0;
            pFree->m20 = 0;
            return 1;
        }
        pEm->mpMotion_spline->end_check(0);
        break;
    }
    pEm->mGuard_flag = pFree->mGuard;
    return 0;
}
