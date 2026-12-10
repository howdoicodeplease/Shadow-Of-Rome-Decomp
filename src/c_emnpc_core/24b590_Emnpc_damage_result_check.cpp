// Recovered from c_emnpc_core.cpp: Emnpc_damage_result_check at 0x24b590, 6056 bytes.
// Emnpc_damage_result_check: full C; switch with empty cases + default (dmg_id 21/27 die_flag) disables MWCC fall-through delay-slot filling function-wide

#ifndef RECOVERED_EMNPC_DAMAGE_RESULT_CHECK_CPP
#define RECOVERED_EMNPC_DAMAGE_RESULT_CHECK_CPP

// Emnpc_damage_result_check at 0x24b590 (c_emnpc_core.cpp)

#include "include/recovered_types.h"

class classSAVEDATA;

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

class EM_WEP_DURABILITY_TBL {
public:
    int id;
    unsigned char durability[16];
};

extern unsigned char DAT_00551c00[];
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004be564;
extern signed char DAT_004e7ced;
extern unsigned int DAT_00552234;
extern unsigned int DAT_00552238;

extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void com_damage_attr_adj(classCHARACTER *, HIT_WORK *);
extern "C" void die_start(classEMNPC_CORE *, int);
extern "C" void com_damage_param_get(classCHARACTER *, int);
extern "C" unsigned int com_damage_id_check(classCHARACTER *, unsigned long, int);
extern "C" void damage_start(classEMNPC_CORE *, int, int);
extern "C" int Attack_result_check(unsigned long, unsigned long, unsigned int);
extern "C" void com_damage_weapon_life_set(classCHARACTER *, unsigned long, int, int);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" void com_damage_life_set(classCHARACTER *, unsigned long, int);
extern "C" void com_damage_stun_set(classCHARACTER *);
extern "C" int Emnpc_damage_blood_type_get(int, HIT_WORK *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void Emnpc_damage_blood_set(classEMNPC_CORE *, HIT_WORK *, int);
extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);
extern "C" classEMNPC_CORE * Ckp_get_work(unsigned char, unsigned char, unsigned char);
extern "C" int chop_type_get(classEMNPC_CORE *, HIT_WORK *, int, int, int);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void die_type_check(classEMNPC_CORE *);

typedef int (*DEAD_REACTION_FUNC)(classEMNPC_CORE *, int);
typedef int (*PUSHED_CHECK_FUNC)(classEMNPC_CORE *);

static inline void die_count_up(classEMNPC_CORE * pEm)
{
    if (pEm->mDie_cnt > 0) {
        if (pEm->mCondition2_old & 0x400000000UL) {
            pEm->mDie_recover_flag = 1;
            if (pEm->mDie_cnt < 255)
                pEm->mDie_cnt++;
        }
    } else {
        pEm->mDie_cnt = 1;
    }
}

static inline void live_status_change_A(classEMNPC_CORE * pEm)
{
    die_count_up(pEm);
    switch (pEm->mLive_status) {
    case 0:
    case 48:
        pEm->mKill_char_group = pEm->mAttack_char_group;
        pEm->mCondition2 |= 0x2000000000UL;
        pEm->mLive_status = 20;
        die_type_check(pEm);
        break;
    case 16:
    case 17:
    case 20:
    case 21:
    case 24:
    case 25:
        pEm->mLive_status = 21;
        break;
    case 32:
    case 33:
        pEm->mLive_status = 33;
        break;
    }
}

static inline void damage_param_get(classEMNPC_CORE * pEm, int id)
{
    HIT_WORK * pHit;

    com_damage_param_get(pEm, id);
    pHit = get_hit_work_adr(&pEm->mHit, id);
    pEm->mpPl_damage_work = pHit->pPl_damage_work;
    pEm->mpPl_throw_damage_work = pHit->pPl_throw_damage_work;
}

static inline int durability_calc(classEMNPC_CORE * pEm, int dmg)
{
    if (pEm->mGroup != 2 && pEm->mGroup != 1)
        return dmg;
    if (pEm->mpDurability_tbl == 0)
        return dmg;
    int wep_type = (int)((pEm->mDamage_ex_attr & 0x0f00000000000000UL) >> 56);
    if (wep_type == 0)
        return dmg;
    dmg = dmg * pEm->mpDurability_tbl->durability[wep_type - 1] / 100;
    return dmg;
}

static inline void stun_point_max_set(classEMNPC_CORE * pEm)
{
    int v = (pEm->mLife * 100) / pEm->mLife_max;
    if (v >= 80) {
        pEm->mStun_point_max = pEm->mStun_point_max_tbl[0];
    } else if (v >= 40) {
        pEm->mStun_point_max = pEm->mStun_point_max_tbl[1];
    } else {
        pEm->mStun_point_max = pEm->mStun_point_max_tbl[2];
    }
}

static inline void total_damage_add(classEMNPC_CORE * pEm, int dmg)
{
    pEm->mTotal_damage += (short)dmg;
    if (pEm->mTotal_damage_timer < 1) {
        pEm->mTotal_damage_timer = pEm->mTotal_damage_init_time;
    }
}

static inline int super_armor_reaction(classEMNPC_CORE * pEm)
{
    classCHARACTER * pChr;
    HIT_WORK * pHit_wk;

    pHit_wk = get_hit_work_adr(&pEm->mHit, 0);
    if (!pHit_wk)
        return 0;
    pChr = (classCHARACTER *)pEm->mpDamage_parent;
    if (pChr) {
        switch (pChr->mGroup) {
        case 0:
            hit_stop_init(pChr, 2, 15, 0);
            hit_stop_init(pEm, 2, 15, 0);
        case 1:
        case 2:
            pEm->mMuteki_flag = 20;
            Emnpc_damage_blood_set(pEm, pHit_wk, 1);
            return 1;
        case 8:
            if (pEm->mDamage_ex_attr & 2)
                se_call(0x1490b00, pEm, &pEm->mModel.mPos_x, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}

static inline int damage_die_check(classEMNPC_CORE * pEm, HIT_WORK * pHit_wk, int dmg)
{
    int blood = pEm->mDamage_blood_type;
    if (pHit_wk->damage_attr & 0x100000000UL)
        blood = 0;
    Emnpc_damage_blood_set(pEm, pHit_wk, blood);
    pEm->mCom_damage_last_hold_type = -1;
    if (pEm->mLife < 0 && pEm->mJump_flag != 1 && !(pEm->mCondition2_old & 0xc)) {
        die_start(pEm, 0);
        return 1;
    }
    if (pHit_wk->damage_attr & 1) {
        total_damage_add(pEm, dmg);
        pEm->mMuteki_flag = 10;
        return 0;
    }
    return 0;
}

#define BEE_CHECK(flag, bit, n)                                             \
    if (flag & bit) {                                                       \
        classEMNPC_CORE * pEm_bee = Ckp_get_work(1, 1, n);                  \
        if (pEm_bee == pEm && !(pEm->mSecall_check & 0x200)) {              \
            se_call(0xb010a0a, pEm, &pEm->mModel.mPos_x, 0, 0, 0);          \
            pEm->mSecall_check |= 0x200;                                    \
            flag &= ~bit;                                                   \
        }                                                                   \
    }

int Emnpc_damage_result_check(classEMNPC_CORE * pEm)
{
    HIT_WORK * pHit_wk;
    unsigned long attr;
    unsigned long ex_attr;
    int dmg;
    int dmg_id;
    classCHARACTER * pChr;
    classWEAPON * pWep_dmg;
    classCHARACTER * pChr2;
    classCTRL * pCtrl_oil;

    pEm->mDamage_blood_type = -1;
    pHit_wk = get_hit_work_adr(&pEm->mHit, 0);
    if (!pHit_wk)
        return 0;
    com_damage_attr_adj(pEm, pHit_wk);
    attr = pHit_wk->damage_attr;
    ex_attr = pHit_wk->damage_ex_attr;

    if (pEm->mKill_req_flag || (!pEm->mJump_flag && pEm->mLive_status == 48)) {
        pEm->mLife = -1;
        pEm->mKill_req_flag = 0;
        if (pEm->mDie_flag == 1)
            pEm->mDie_flag = 0;
        die_count_up(pEm);
        die_start(pEm, 0);
        return 1;
    }

    if (pEm->mLife < 0 && (attr & 0x8000000000000000UL)) {
        pEm->mChop_type = -1;
        damage_param_get(pEm, 0);
        if (pEm->mpDamage_parent)
            pEm->mDamage_target_group = ((classCHARACTER *)pEm->mpDamage_parent)->mGroup;
        pEm->mCom_damage_signal = 0;
        dmg_id = com_damage_id_check(pEm, attr, 0);
        switch (dmg_id) {
        case 21:
        case 27:
            return 0;
        }
        if (pEm->mDie_check_flag && pEm->mpDead_reaction_set_func_adr) {
            if (((DEAD_REACTION_FUNC)pEm->mpDead_reaction_set_func_adr)(pEm, dmg_id)) {
                pEm->mRno1 = 2;
                pEm->mRno2 = 0;
                pEm->mRno3 = 0;
                pEm->mDamage_flag = 1;
                pEm->mDamage_id = dmg_id;
                pEm->mTalk_mask_flag = 1;
                pEm->mLive_status = 33;
                return 1;
            }
            return 0;
        }
    }

    if ((pEm->mParts_group_rest_flag & 0x1f) != 31) {
        if (++pEm->mChop_reduce_life_timer > 10)
            pEm->mChop_reduce_life_timer = 0;
        if (pEm->mLife > 0 && !pEm->mDie_cnt && !pEm->mJump_flag && !(pEm->mCondition2_old & 0x4fe))
            pEm->mLife -= (short)(pEm->mChop_reduce_life_timer / 10);
    }

    if (pEm->mHold_damage_flag) {
        if (!pEm->mMuteki_flag && !((pEm->mCondition2 | pEm->mCondition2_old) & 0x80)) {
            pEm->mAttack_hit_flag &= 0x3f;
            pEm->mChop_type = -1;
            pEm->mpDamage_work = 0;
            pEm->mpDamage_parent = 0;
            pEm->mpPl_damage_work = 0;
            pEm->mpPl_throw_damage_work = 0;
            pEm->mDamage_attr = 0;
            pEm->mDamage_ex_attr = 0;
            damage_start(pEm, 13, 0);
            return 1;
        }
        pEm->mHold_damage_flag = 0;
    }

    if (attr & 0x8000000000000000UL) {
        pEm->mChop_type = -1;
        pWep_dmg = 0;
        damage_param_get(pEm, 0);
        if (pEm->mpDamage_parent)
            pEm->mDamage_target_group = ((classCHARACTER *)pEm->mpDamage_parent)->mGroup;
        if (pEm->mpDamage_work && ((classCHARACTER *)pEm->mpDamage_work)->mGroup == 4) {
            pEm->mDamage_weapon_flag = 1;
            pWep_dmg = (classWEAPON *)pEm->mpDamage_work;
        }
        if (pEm->mDamage_ex_attr & 0x200000000000UL)
            pEm->mCondition2 |= 0x4000;

        pEm->mAttack_char_group = -1;
        if (pEm->mpPl_damage_work || pEm->mpPl_throw_damage_work) {
            pEm->mAttack_char_group = 0;
        } else {
            pChr = (classCHARACTER *)pEm->mpDamage_parent;
            if (!pChr && pWep_dmg)
                pChr = (classCHARACTER *)pWep_dmg->mpParent_throw;
            if (pChr) {
                switch (pChr->mGroup) {
                case 0:
                case 1:
                case 2:
                    pEm->mAttack_char_group = pChr->mChar_group;
                    break;
                case 8:
                    if (pChr->mId == 2)
                        pEm->mAttack_char_group = 0;
                    break;
                case 4:
                    if (pWep_dmg) {
                        pChr2 = (classCHARACTER *)pWep_dmg->mpParent_throw;
                        if (pChr2) {
                            if (pChr2->mGroup == 8 && pChr2->mId == 2)
                                pEm->mAttack_char_group = 0;
                            else
                                pEm->mAttack_char_group = pChr2->mChar_group;
                        }
                    }
                    break;
                }
            }
            if (pEm->mAttack_char_group == -1) {
                if (pEm->mDamage_ex_attr & 0x40000000000UL)
                    pEm->mAttack_char_group = 0;
                else if (pEm->mDamage_ex_attr & 0x80000000000UL)
                    pEm->mAttack_char_group = 2;
                else if (pEm->mDamage_ex_attr & 0x100000000000UL)
                    pEm->mAttack_char_group = 1;
            }
        }

        pEm->mCom_damage_signal = 0;
        pEm->mGuard_result_flag = ((pEm->mGuard_flag & 0xf) << 4) | Attack_result_check(attr, pHit_wk->attack_attr, 1);
        if (pEm->mGuard_flag && (pEm->mGuard_result_flag & 0xf) < 2 && (attr & 0xfc00000000UL) && !(DAT_004be564 & 0x400)) {
            if (!(pEm->mCtrl_attr & 0x2000))
                com_damage_weapon_life_set(pEm, attr, pHit_wk->damage_result, 1);
            pEm->mGuard_dir_y = (get_hit_work_adr(&pEm->mHit, 0)->damage_dir + 2048) & 0xfff;
            damage_start(pEm, 8, 0);
            if (pEm->mpPl_damage_work)
                gain_career((classSAVEDATA *)DAT_00551c00, 30, 1);
            return 1;
        }

        if ((attr & 0x200000) && !pEm->mOil_flag && !pEm->mBurn_flag && (pCtrl_oil = (classCTRL *)pEm->mpDamage_work)) {
            if (pCtrl_oil->mGroup == 12) {
                if (pCtrl_oil->mpParent && pCtrl_oil->mpParent->mGroup == 0)
                    gain_career((classSAVEDATA *)DAT_00551c00, 37, 1);
            } else if (pCtrl_oil->mGroup == 4) {
                if (((classWEAPON *)pCtrl_oil)->mpParent_throw && ((classWEAPON *)pCtrl_oil)->mpParent_throw->mGroup == 0)
                    gain_career((classSAVEDATA *)DAT_00551c00, 37, 1);
            }
        }

        pEm->mAttack_hit_flag &= 0x3f;
        if ((attr & 0x40000) || pEm->mStun_point >= pEm->mStun_point_max) {
            pEm->mTotal_damage = 0;
            pEm->mTotal_damage_timer = 0;
        }
        if (pEm->mDamage_attr & 0x40000000000UL)
            pEm->mCondition2 |= 0x8000;

        dmg = pHit_wk->damage_result;
        if (!(pEm->mCtrl_attr & 0x4000) && !DAT_004e7ced && pEm->mpDamage_parent
            && ((classCHARACTER *)pEm->mpDamage_parent)->mGroup == pEm->mGroup)
            dmg >>= 2;
        if ((pEm->mCtrl_attr & 0x80000) && !pEm->mpTarget)
            dmg *= 10;
        dmg = durability_calc(pEm, dmg);
        pEm->mNow_damage = dmg;

        if (!(pEm->mCtrl_attr & 0x40000) || ((pEm->mMap_color == 2 || pEm->mMap_color == 8) && (DAT_004be564 & 0x100))) {
            com_damage_weapon_life_set(pEm, attr, dmg, 0);
            com_damage_life_set(pEm, attr, dmg);
            stun_point_max_set(pEm);
            com_damage_stun_set(pEm);
        }
        if (!(pEm->mCondition2_old & 0x400000000UL) && (pEm->mCtrl_attr2 & 1) && pEm->mLife < 0 && pEm->mAttack_char_group)
            pEm->mLife = 0;

        dmg_id = com_damage_id_check(pEm, attr, pEm->mCom_damage_combo_count);
        pEm->mDamage_blood_type = Emnpc_damage_blood_type_get(dmg_id, pHit_wk);

        {
            unsigned long armor = (pEm->mCtrl_attr & 1) ? 0 : (seq_get(pEm->mpMotion_spline, 0) & 0x1000000UL);
            if ((armor || pEm->mNo_damage_flag) && !(pEm->mCondition2_old & 0x1000000000UL)
                && (pEm->mLife >= 0 || (pEm->mLife < 0 && pEm->mDie_cnt)) && dmg_id != 27) {
                if (super_armor_reaction(pEm)) {
                    if (pEm->mLife < 0)
                        pEm->mLife = -1;
                    return 0;
                }
            }
        }

        if (pEm->mDamage_mask_flag & (1 << dmg_id))
            return 0;
        switch (dmg_id) {
        case 21:
        case 27:
            break;
        default:
            pEm->mDie_flag = 1;
            break;
        }

        if ((ex_attr & 4) && !(pEm->mCondition2 & 0x100000000UL)) {
            BEE_CHECK(DAT_00552234, 0x80000000, 2)
            BEE_CHECK(DAT_00552238, 1, 1)
            BEE_CHECK(DAT_00552238, 2, 0)
        }

        if (pEm->mCtrl_attr & 0x100000) {
            if (pEm->mLife < 0 && pEm->mDie_cnt) {
                if (attr & 0x40080000000UL)
                    pEm->mChop_type = chop_type_get(pEm, pHit_wk, 0, 1, 1);
            } else if (!(pEm->mCondition_old & 0x1000000000000000UL) && !(pEm->mCondition2_old & 0x20) && pEm->mLife >= 0) {
                if (attr & 0x40000000000UL)
                    pEm->mChop_type = chop_type_get(pEm, pHit_wk, 1, 0, 0);
            } else if (!(pEm->mCondition2_old & 8)) {
                if (attr & 0x40000000000UL) {
                    pEm->mChop_type = chop_type_get(pEm, pHit_wk, 0, 0, 0);
                    if (pHit_wk->damage_attr & 0x70000000)
                        pEm->mLife = -1;
                } else {
                    pEm->mChop_type = chop_type_get(pEm, pHit_wk, 1, 0, 0);
                }
            }
            if (dmg_id == 25 && (pEm->mCtrl_attr2 & 2)) {
                pEm->mChop_type = 5;
                pEm->mLife = -1;
            }
            if ((DAT_004ea16c & 1) && pEm->mChop_type != -1)
                pEm->mLife = -1;
        }

        if (pEm->mLife < 0 && pEm->mJump_flag != 1) {
            pEm->mLife = -1;
            switch (pEm->mChop_type) {
            case 1:
            case 2:
                if ((DAT_004ea16c & 1) && !(pEm->mCtrl_attr & 0x10000))
                    break;
            case 0:
            case 3:
            case 4:
            case 5:
                pEm->mDie_flag = 2;
                break;
            }
            if (((pEm->mCtrl_attr & 0x10000) && !pEm->mJump_flag && dmg_id != 5) || pEm->mDie_flag == 2) {
                if (pEm->mDie_flag != 3) {
                    if (pEm->mDie_flag == 1)
                        pEm->mDie_flag = 0;
                    if (pEm->mDie_flag != 2)
                        Emnpc_damage_blood_set(pEm, pHit_wk, pEm->mDamage_blood_type);
                    pEm->mCom_damage_last_hold_type = -1;
                    die_count_up(pEm);
                    die_start(pEm, 0);
                    return 1;
                }
            }
        }

        pEm->mCom_damage_sitatuki_flag = 0;
        switch (dmg_id) {
        case 0:
            total_damage_add(pEm, dmg);
            pEm->mWeapon_break_flag = 0;
            pEm->mCom_damage_combo_count++;
            pEm->mCounter_check_count++;
            break;
        case 1:
            total_damage_add(pEm, dmg);
            pEm->mWeapon_break_flag = 0;
            pEm->mCom_damage_combo_count++;
            pEm->mCounter_check_count++;
            break;
        case 2:
            pEm->mCom_damage_combo_count = 0;
            pEm->mWeapon_break_flag = 0;
            break;
        case 3:
            pEm->mCom_damage_combo_count = 0;
            pEm->mWeapon_break_flag = 0;
            break;
        case 4:
            pEm->mCom_damage_combo_count = 0;
            pEm->mWeapon_break_flag = 0;
            break;
        case 5:
            pEm->mCom_damage_sitatuki_flag = 1;
            pEm->mCom_damage_combo_count = 0;
            pEm->mWeapon_break_flag = 0;
            break;
        case 8:
            pEm->mCom_damage_combo_count = 0;
            break;
        case 10:
            if (pEm->mCondition2_old & 8)
                return 0;
            pEm->mWeapon_break_flag = 0;
            break;
        case 11:
            if (pEm->mCondition2_old & 8)
                return 0;
            pEm->mWeapon_break_flag = 0;
            break;
        case 12:
            if (pEm->mCondition2_old & 8)
                return 0;
            pEm->mWeapon_break_flag = 0;
            break;
        case 15:
            pEm->mWeapon_break_flag = 0;
            pEm->mCom_damage_combo_count = 0;
            break;
        case 16:
            pEm->mWeapon_break_flag = 0;
            pEm->mCom_damage_combo_count++;
            pEm->mCounter_check_count++;
            break;
        case 17:
            pEm->mWeapon_break_flag = 0;
            if (pEm->mCondition_old & 0x1a)
                break;
            return damage_die_check(pEm, pHit_wk, dmg);
        case 18:
            pEm->mWeapon_break_flag = 0;
            pEm->mCom_damage_combo_count++;
            pEm->mCounter_check_count++;
            break;
        case 19:
            pEm->mWeapon_break_flag = 0;
            pEm->mCom_damage_combo_count++;
            pEm->mCounter_check_count++;
            break;
        case 20:
            pEm->mWeapon_break_flag = 0;
            pEm->mCom_damage_combo_count++;
            pEm->mCounter_check_count++;
            if (!pEm->mJump_flag)
                break;
            pEm->mDie_flag = 3;
            if (!(pEm->mCtrl_attr & 0x200)) {
                if (pEm->mpWeapon[0])
                    throw_param_set(pEm->mpWeapon[0], 3, 0);
                if (pEm->mpWeapon[1])
                    throw_param_set(pEm->mpWeapon[1], 4, 0);
            }
            return damage_die_check(pEm, pHit_wk, dmg);
        case 22:
            pEm->mWeapon_break_flag = 0;
            break;
        case 21:
            pEm->mCondition |= 0x200000000000UL;
        default:
            if (pEm->mLife < 0 && pEm->mJump_flag == 2 && (pEm->mCondition_old & 0x20000000000UL)) {
                dmg_id = 2;
                pEm->mCom_damage_combo_count = 0;
                pEm->mWeapon_break_flag = 0;
                break;
            }
            return damage_die_check(pEm, pHit_wk, dmg);
        }

        if (pEm->mLife < 0)
            live_status_change_A(pEm);
        damage_start(pEm, dmg_id, 0);
        Emnpc_damage_blood_set(pEm, pHit_wk, pEm->mDamage_blood_type);
        return 1;
    }

    if ((pEm->mCtrl_attr & 0x8000000) && !pEm->mPushed_damage_cancel_flag) {
        if (pEm->mpPushed_check_func_adr) {
            switch (((PUSHED_CHECK_FUNC)pEm->mpPushed_check_func_adr)(pEm)) {
            case 1:
                pEm->mChop_type = -1;
                damage_start(pEm, 26, 0);
                return 1;
            case 2:
                pEm->mPushed_damage_timer++;
                break;
            default:
                pEm->mPushed_damage_timer = 0;
                break;
            }
        }
    } else {
        pEm->mPushed_damage_timer = 0;
    }
    return 0;
}

#endif
