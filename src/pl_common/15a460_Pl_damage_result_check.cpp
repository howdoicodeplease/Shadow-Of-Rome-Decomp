// Recovered from pl_common.cpp: Pl_damage_result_check at 0x15a460, 8256 bytes.
// group 2

#ifndef RECOVERED_PL_DAMAGE_RESULT_CHECK_CPP
#define RECOVERED_PL_DAMAGE_RESULT_CHECK_CPP

// Pl_damage_result_check at 0x15a460 (pl_common.cpp)

#include "include/recovered_types.h"

class classSAVEDATA;
class VIB_WORK;

class HIT_WORK {
public:
    unsigned char be_flag;
    unsigned char type;
    unsigned char group;
    unsigned char entry_history;
    classOBJ_MODEL *pParent;
    float ((*pMat)[4])[4];
    float (*pPos0)[4];
    float (*pPos1)[4];
    float rad0;
    float rad1;
    signed char hit_num;
    signed char time_div_num;
    signed char reserved0[2];
    float pos0_world[4];
    float pos1_world[4];
    float pos0_old[4];
    float pos1_old[4];
    unsigned int hit_id;
    unsigned short attack_dir;
    unsigned short damage_dir;
    unsigned short damage_point;
    unsigned short damage_result;
    unsigned short momentum_point;
    unsigned short momentum_result;
    unsigned long attack_attr;
    unsigned long damage_attr;
    unsigned char cut_dir;
    unsigned char cut_result;
    short oil_point;
    short oil_result;
    unsigned char hit_stop_time;
    unsigned char hit_stop_result;
    classOBJ_MODEL *pDamage_work;
    short stun_point;
    short stun_result;
    float damage_pos[4];
    classOBJ_MODEL *pPl_damage_work;
    classOBJ_MODEL *pPl_throw_damage_work;
    short honey_point;
    short honey_result;
    signed char reserved[4];
    unsigned long attack_ex_attr;
    unsigned long damage_ex_attr;
};

struct OWNER_WORK {
    unsigned char _pad_0[1];
    unsigned char mGroup;
    unsigned char _pad_2[0x380 - 2];
    OWNER_WORK * m380;
    unsigned char _pad_384[4];
    OWNER_WORK * m388;
};

extern unsigned char DAT_00551c00[];
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004be564;
extern unsigned char DAT_004be2fd;
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));

extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void com_damage_attr_adj(classCHARACTER *, HIT_WORK *);
extern "C" void com_damage_param_get(classCHARACTER *, int);
extern "C" int Attack_result_check(unsigned long, unsigned long, unsigned int);
extern "C" void com_damage_weapon_life_set(classCHARACTER *, unsigned long, int, int);
extern "C" void pl_damage_career_set(classPLAYER *, HIT_WORK *, int);
extern "C" int Dir_get_xy(float *, float *, short *, short *);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void com_damage_life_set(classCHARACTER *, int);
extern "C" void FUN_001b8890(classCHARACTER *, unsigned long, int);
extern "C" void com_damage_stun_set(classCHARACTER *);
extern "C" unsigned int com_damage_id_check(classCHARACTER *, unsigned long, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" unsigned int Set_SOR_blood(classCHARACTER *, classOBJ_MODEL *, unsigned int, float *, unsigned short);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" void Pl_damage_result_check_sub(classPLAYER *, int);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);

#define RNO (*(unsigned int *)&pPl->mRno0)
#define RNO_ADD(n) RNO = pPl->mRno0 + (n)
#define VIB(n) set_common_vib(&DAT_004b1ba4, pPl->mPad_no, 2, n)

static inline int damage_cancel(classPLAYER * pPl, classCHARACTER * pChr)
{
    if (pPl->mLife >= 0 && (seq_get(pPl->mpMotion_spline, 0) & 0x1000000)) {
        pPl->mMuteki_flag = 20;
        hit_stop_init(pPl, 2, 15, 0);
        if (pChr->mGroup == 2) {
            hit_stop_init(pChr, 2, 15, 0);
        }
        return 1;
    }
    return 0;
}

static inline void damage_blood(classPLAYER * pPl, HIT_WORK * pHit)
{
    if (pHit->damage_ex_attr & 0xf000000000UL) {
        if (DAT_004be2fd == 1) {
            Set_SOR_blood(pPl, pHit->pDamage_work, 0x601250, 0, 0xffff);
        } else {
            Set_SOR_blood(pPl, pHit->pDamage_work, 0, 0, 0xffff);
        }
        switch (pHit->damage_ex_attr & 0xf000000000UL) {
        case 0x1000000000UL:
            se_call(0x2000400, pPl, &pPl->mModel.mPos_x, 0, 0, 0);
            break;
        case 0x2000000000UL:
            se_call(0x1000400, pPl, &pPl->mModel.mPos_x, 0, 0, 0);
            break;
        case 0x4000000000UL:
            se_call(0x400, pPl, &pPl->mModel.mPos_x, 0, 0, 0);
            break;
        }
    }
}

#define DAMAGE_A(rno, vib)                                  \
    cancel_flag = damage_cancel(pPl, pChr);                 \
    if (!cancel_flag) {                                     \
        if (pPl->mLife >= 0) {                              \
            RNO_ADD(rno);                                   \
        } else {                                            \
            RNO_ADD(0x4400);                                \
        }                                                   \
    }                                                       \
    damage_blood(pPl, pHit);                                \
    pl_damage_career_set(pPl, pHit, 26);                    \
    VIB(vib);                                               \
    break

#define DAMAGE_B(rno, vib)                                  \
    cancel_flag = damage_cancel(pPl, pChr);                 \
    if (!cancel_flag) {                                     \
        RNO_ADD(rno);                                       \
    }                                                       \
    damage_blood(pPl, pHit);                                \
    pl_damage_career_set(pPl, pHit, 26);                    \
    VIB(vib);                                               \
    break

void Pl_damage_result_check(classPLAYER * pPl)
{
    HIT_WORK * pHit;
    classCHARACTER * pChr;
    classCHARACTER * pHold_char;
    classWEAPON * pWep_rh;
    classWEAPON * pWep_lh;
    unsigned long attr0;
    unsigned long attr1;
    int result;
    int guard_flag;
    int cancel_flag;
    int dir0;
    int dir1;
    int dir2;

    pHold_char = (classCHARACTER *)pPl->mpHold;
    pWep_rh = pPl->mpWeapon[0];
    pWep_lh = pPl->mpWeapon[1];
    if (pPl->mLife >= 0 && !(DAT_004ea16c & 0x100) && !(DAT_004be564 & 0x800)) {
        pHit = get_hit_work_adr(&pPl->mHit, 0);
        com_damage_attr_adj(pPl, pHit);
        attr1 = pHit->attack_attr;
        attr0 = pHit->damage_attr;
        result = pHit->damage_result;
        switch (pPl->mId) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
            if (!(attr0 & 0x8000000000000000UL)) {
                break;
            }
            com_damage_param_get(pPl, 0);
            pChr = (classCHARACTER *)pPl->mpDamage_parent;
            cancel_flag = 0;
            if (pPl->mGuard_flag && (attr0 & 0xfc00000000UL) && (guard_flag = Attack_result_check(attr0, attr1, 1)) < 2) {
                com_damage_weapon_life_set(pPl, attr0, result, 1);
                if (pChr->mGroup == 2) {
                    pPl->mpLockon = pChr;
                }
                pl_damage_career_set(pPl, pHit, 29);
                if (pPl->mpLockon) {
                    Dir_get_xy(&pPl->mModel.mPos_x, &pPl->mpLockon->mModel.mPos_x, &pPl->mGuard_dir_x, &pPl->mGuard_dir_y);
                } else {
                    pPl->mGuard_dir_x = 0;
                    pPl->mGuard_dir_y = (get_hit_work_adr(&pPl->mHit, 0)->damage_dir + 2048) & 0xfff;
                }
                switch (pPl->mGuard_flag & 0xf) {
                case 1:
                    if (pWep_rh == 0 || pWep_rh->mLife >= 0) {
                        RNO_ADD((((pPl->mGuard_flag & 0xf) << 4 | guard_flag) << 24) + 0x3000);
                    } else {
                        RNO = (((pPl->mGuard_flag & 0xf) - 1) << 24) + 0x3100 + pPl->mRno0;
                        if (!(pPl->mAttribute & 0xc0)) {
                            gain_career((classSAVEDATA *)DAT_00551c00, 11, 1);
                        }
                        se_call_setid_com(0xf00050b, pPl, pPl->mGroup, pPl->mId, &pPl->mModel.mPos_x, 0, 0, 0);
                    }
                    break;
                case 2:
                    if (pWep_lh == 0 || pWep_lh->mLife >= 0) {
                        RNO_ADD((((pPl->mGuard_flag & 0xf) << 4 | guard_flag) << 24) + 0x3000);
                    } else {
                        RNO = (((pPl->mGuard_flag & 0xf) - 1) << 24) + 0x3100 + pPl->mRno0;
                        if (!(pPl->mAttribute & 0xc0)) {
                            gain_career((classSAVEDATA *)DAT_00551c00, 11, 1);
                        }
                        se_call_setid_com(0xf00050b, pPl, pPl->mGroup, pPl->mId, &pPl->mModel.mPos_x, 0, 0, 0);
                    }
                    break;
                case 3:
                    com_damage_life_set(pHold_char, result);
                    RNO_ADD((((pPl->mGuard_flag & 0xf) << 4 | guard_flag) << 24) + 0x3000);
                    break;
                }
            } else {
                if (!(pPl->mAttribute & 0xc0) && (attr0 & 0x200000) && !pPl->mOil_flag && !pPl->mBurn_flag) {
                    if (pChr->mGroup == 12) {
                        if (((OWNER_WORK *)pChr)->m380 && ((OWNER_WORK *)pChr)->m380->mGroup == 2) {
                            gain_career((classSAVEDATA *)DAT_00551c00, 36, 1);
                        }
                    } else if (pChr->mGroup == 4) {
                        if (((OWNER_WORK *)pChr)->m388 && ((OWNER_WORK *)pChr)->m388->mGroup == 2) {
                            gain_career((classSAVEDATA *)DAT_00551c00, 36, 1);
                        }
                    }
                }
                com_damage_weapon_life_set(pPl, attr0, result, 0);
                FUN_001b8890(pPl, attr0, result);
                com_damage_stun_set(pPl);
                switch (com_damage_id_check(pPl, attr0, pPl->mCom_damage_combo_count)) {
                case 0:
                    DAMAGE_A(0x3400, 1);
                case 1:
                    DAMAGE_A(0x3500, 3);
                case 2:
                    DAMAGE_B(0x3600, 5);
                case 3:
                    DAMAGE_B(0x3700, 5);
                case 4:
                    DAMAGE_B(0x3800, 5);
                case 5:
                    DAMAGE_B(0x3a00, 7);
                case 15:
                    DAMAGE_B(0x3900, 7);
                case 16:
                    cancel_flag = damage_cancel(pPl, pChr);
                    if (!cancel_flag) {
                        if (pPl->mLife >= 0) {
                            RNO_ADD(0x3e00);
                        } else {
                            RNO_ADD(0x4400);
                        }
                    }
                    VIB(1);
                    break;
                case 17:
                    cancel_flag = damage_cancel(pPl, pChr);
                    if (!cancel_flag) {
                        if (pPl->mAttribute & 0xc0) {
                            RNO_ADD(0x3f00);
                        } else {
                            return;
                        }
                    }
                    break;
                case 18:
                    cancel_flag = damage_cancel(pPl, pChr);
                    if (!cancel_flag) {
                        if (pPl->mLife >= 0) {
                            RNO_ADD(0x4100);
                        } else {
                            RNO_ADD(0x1004400);
                        }
                    }
                    VIB(1);
                    break;
                case 19:
                    cancel_flag = damage_cancel(pPl, pChr);
                    if (!cancel_flag) {
                        if (pPl->mLife >= 0) {
                            RNO_ADD(0x4200);
                        } else {
                            RNO_ADD(0x1004400);
                        }
                    }
                    VIB(1);
                    break;
                case 10:
                    cancel_flag = damage_cancel(pPl, pChr);
                    if (!cancel_flag) {
                        RNO_ADD(0x1004100);
                    }
                    VIB(1);
                    break;
                case 20:
                    if (pPl->mLife >= 0) {
                        RNO_ADD(0x4000);
                    } else {
                        RNO_ADD(0x1004400);
                    }
                    gain_career((classSAVEDATA *)DAT_00551c00, 34, 1);
                    VIB(1);
                    break;
                case 23:
                    DAMAGE_B(0x3b00, 3);
                case 24:
                    cancel_flag = damage_cancel(pPl, pChr);
                    if (!cancel_flag) {
                        if (pPl->mLife >= 0) {
                            RNO_ADD(0x1003c00);
                        } else {
                            RNO_ADD(0x4400);
                        }
                    }
                    damage_blood(pPl, pHit);
                    pl_damage_career_set(pPl, pHit, 26);
                    VIB(3);
                    break;
                case 14:
                    if (pPl->mLife >= 0) {
                        cancel_flag = 1;
                        pPl->mMuteki_flag = 5;
                    } else {
                        RNO_ADD(0x1004400);
                    }
                    Set_SOR_blood(pPl, pHit->pDamage_work, 24, 0, 0xffff);
                    VIB(1);
                    break;
                case 21:
                    VIB(1);
                    pPl->mCondition |= 0x200000000000UL;
                default:
                    if (pPl->mLife >= 0) {
                        cancel_flag = 1;
                    } else if (!(pPl->mCondition2_old & 8)) {
                        RNO_ADD(0x1004400);
                    } else {
                        RNO_ADD(0x2004400);
                    }
                    break;
                }
            }
            Pl_damage_result_check_sub(pPl, cancel_flag);
            break;
        case 3:
        case 10:
            if (pPl->mMuteki_flag) {
                break;
            }
            if (result > 450) {
                result = 450;
            }
            if ((((classCHARACTER *)pPl->mpParent)->mCondition2 & 8) && !(pPl->mCondition2_old & 4)) {
                RNO_ADD(0x3600);
            } else if ((((classCHARACTER *)pPl->mpParent)->mCondition2 & 2) && !(pPl->mCondition2_old & 0x4fe)) {
                RNO_ADD(0x3400);
            } else if (attr0 & 0x8000000000000000UL) {
                com_damage_param_get(pPl, 0);
                pChr = (classCHARACTER *)pPl->mpDamage_parent;
                if (pPl->mGuard_flag && Attack_result_check(attr0, attr1, 1) < 2 && (attr0 & 0xfc00000000UL)) {
                    com_damage_weapon_life_set(pPl, attr0, result, 1);
                    pPl->mpTarget = pChr;
                    pl_damage_career_set(pPl, pHit, 29);
                    if (pWep_rh->mLife >= 0) {
                        RNO_ADD(0x3000);
                    } else {
                        RNO_ADD(0x3100);
                        if (!(pPl->mAttribute & 0xc0)) {
                            gain_career((classSAVEDATA *)DAT_00551c00, 11, 1);
                        }
                        se_call_setid_com(0xf00050b, pPl, pPl->mGroup, pPl->mId, &pPl->mModel.mPos_x, 0, 0, 0);
                        pPl->mAttack_ctrl_flag = 0;
                    }
                } else {
                    com_damage_weapon_life_set(pPl, attr0, result, 0);
                    FUN_001b8890(pPl, attr0, result);
                    com_damage_stun_set(pPl);
                    dir0 = Dir_diff_get(pPl->mModel.mDir_y, Dir_get(pPl->mModel.mPos_x, pPl->mModel.mPos_z, pHit->pDamage_work->mModel.mPos_x, pHit->pDamage_work->mModel.mPos_z));
                    switch (com_damage_id_check(pPl, attr0, pPl->mCom_damage_combo_count)) {
                    case 21:
                        if (pPl->mLife >= 0) {
                            RNO_ADD(0x2003400);
                        } else {
                            RNO = ((0 < dir0) << 24) + 0x4400 + pPl->mRno0;
                        }
                        VIB(1);
                        break;
                    default:
                        if (pPl->mLife >= 0) {
                            if (pPl->mpTarget) {
                                dir1 = Dir_diff_get(pPl->mModel.mDir_y, Dir_get(pPl->mModel.mPos_x, pPl->mModel.mPos_z, pPl->mpTarget->mModel.mPos_x, pPl->mpTarget->mModel.mPos_z));
                                if (dir1 < 0) {
                                    RNO = ((dir0 < 0) << 24) + 0x3500 + pPl->mRno0;
                                } else {
                                    RNO = (((dir0 < 0) + 2) << 24) + 0x3500 + pPl->mRno0;
                                }
                            } else {
                                RNO_ADD(0x1003400);
                            }
                        } else {
                            RNO = ((0 < dir0) << 24) + 0x4400 + pPl->mRno0;
                        }
                        damage_blood(pPl, pHit);
                        pl_damage_career_set(pPl, pHit, 26);
                        VIB(1);
                        break;
                    }
                }
                pPl->mAttack_ctrl_flag = 0;
            } else if (pPl->mScr_adj_flag && pPl->mRno1 != 52 && pPl->mSpd_z > 15.0f) {
                RNO_ADD(0x3400);
            }
            break;
        }
    } else if (pPl->mLife < 0) {
        if (!(pPl->mCondition2_old & 0x14000004feUL)) {
            if (!(pPl->mCondition2_old & 8)) {
                RNO_ADD(0x1004400);
            } else {
                RNO_ADD(0x2004400);
            }
            pPl->mAttack_ctrl_flag = 0;
        }
    }
    pPl->mGuard_flag = 0;
}

#endif
