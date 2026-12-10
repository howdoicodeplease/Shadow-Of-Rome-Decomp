// Recovered from em42.cpp: em42_damage_result_check at 0x38e680, 1464 bytes.
// em42_damage_result_check

#ifndef RECOVERED_EM42_DAMAGE_RESULT_CHECK_CPP
#define RECOVERED_EM42_DAMAGE_RESULT_CHECK_CPP

// em42_damage_result_check at 0x38e680, 1464 bytes.

#include "include/vu0.h"

class classCHARACTER;
class classEFFECT;
class classHIT;
class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x63c];
    signed char mHaziki_dir_flag;  // +0x63c
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;          // +0x1
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x382 - 3];
    short mLife;                   // +0x382
};

struct HIT_WORK {
    unsigned char _pad_0[0x6a];
    unsigned short mDamage;        // +0x6a
    unsigned char _pad_6c[0x78 - 0x6c];
    unsigned long mAttr;           // +0x78
    unsigned char _pad_80[0x90 - 0x80];
    sceVu0FVECTOR mPos;            // +0x90
};

struct DAMAGE_WORK {
    unsigned char _pad_0[1];
    unsigned char mGroup;          // +0x1
};

struct EM42_FREE {
    unsigned char _pad_0[0x18];
    short wep_life[5];             // +0x18
    unsigned char wep_timer[5];    // +0x22
    unsigned char last_hit_no;     // +0x27
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;                  // +0x001
    unsigned char _pad_2[0x30 - 2];
    unsigned long mCondition2;             // +0x030
    unsigned long mCondition3;             // +0x038
    unsigned char _pad_40[0x382 - 0x40];
    short mLife;                           // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    unsigned char mHit[0x460 - 0x430];     // +0x430
    unsigned long mDamage_attr;            // +0x460
    unsigned char _pad_468[0x474 - 0x468];
    DAMAGE_WORK * mpDamage_work;           // +0x474
    DAMAGE_WORK * mpDamage_parent;         // +0x478
    void * m47c;                           // +0x47c
    unsigned char _pad_480[0x4cd - 0x480];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[5];             // +0x51c
    unsigned char _pad_530[0x66f - 0x530];
    signed char mCom_damage_combo_count;   // +0x66f
    unsigned char _pad_670[0x710 - 0x670];
    unsigned int mCtrl_attr;               // +0x710
    unsigned char _pad_714[0x71e - 0x714];
    unsigned char mDie_flag;               // +0x71e
    unsigned char _pad_71f[1];
    unsigned int mDamage_mask_flag;        // +0x720
    short mNow_damage;                     // +0x724
    unsigned char _pad_726[0x731 - 0x726];
    signed char mDamage_weapon_flag;       // +0x731
    unsigned char _pad_732[1];
    signed char mDamage_blood_type;        // +0x733
    unsigned char _pad_734[0x752 - 0x734];
    unsigned char mDamage_target_group;    // +0x752
    unsigned char _pad_753[0x75d - 0x753];
    signed char mChop_type;                // +0x75d
    unsigned char _pad_75e[0x7c7 - 0x75e];
    signed char mNo_damage_flag;           // +0x7c7
    unsigned char _pad_7c8[0x9a0 - 0x7c8];
    signed char mEmnpc_free[96];           // +0x9a0
};

extern EM42_FREE * DAT_004b1f0c __attribute__((section(".sdata")));
extern unsigned char DAT_004b1780[] __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern "C" unsigned int DAT_004be564;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void damage_param_get(classEMNPC_CORE *, int);
extern "C" unsigned int com_damage_id_check(classEMNPC_CORE *, unsigned long, int);
extern "C" int Emnpc_damage_blood_type_get(int, HIT_WORK *);
extern "C" void Com_damage_haziki_efc_set(classPLAYER *, int);
extern "C" void Com_damage_guard_efc_set(classEMNPC_CORE *, classWEAPON *, float *, unsigned long, int);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" int Emnpc_damage_durability_calc(classEMNPC_CORE *, int);
extern "C" void em42_damage_blood_set(classEMNPC_CORE *, HIT_WORK *, int, short);
extern "C" unsigned long em_sequence_ck(classEMNPC_CORE *, unsigned long);
extern "C" int super_armor_reaction(classEMNPC_CORE *);
extern "C" void damage_start(classEMNPC_CORE *, int, int);
extern "C" void die_count_up(classEMNPC_CORE *);
extern "C" void die_start(classEMNPC_CORE *, int);

int em42_damage_result_check(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl;
    classWEAPON * pWep;
    HIT_WORK * pHit_wk;
    unsigned long attr;
    short hit_work_no;
    int dmg;
    int dmg_id;
    sceVu0FVECTOR pos;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    dmg_id = -1;
    DAT_004b1f0c = (EM42_FREE *)pEm->mEmnpc_free;
    pEm->mChop_type = dmg_id;
    for (hit_work_no = 4; hit_work_no >= 0; hit_work_no--) {
        pHit_wk = get_hit_work_adr((classHIT *)pEm->mHit, hit_work_no);
        if (pHit_wk == 0) continue;
        attr = pHit_wk->mAttr;
        if (!(attr & 0x8000000000000000UL)) continue;
        damage_param_get(pEm, hit_work_no);
        if (pEm->mpDamage_parent)
            pEm->mDamage_target_group = pEm->mpDamage_parent->mGroup;
        if (pEm->mpDamage_work && pEm->mpDamage_work->mGroup == 4)
            pEm->mDamage_weapon_flag = 1;
        if (pEm->m47c) {
            if (pEm->mDamage_attr & 0x1000000000000UL)
                pEm->mCondition2 |= 0x2000000000000UL;
            else
                pEm->mCondition2 |= 0x4000000000000UL;
        }
        if (pEm->mDamage_attr & 0x200000000000UL)
            pEm->mCondition2 |= 0x4000;
        dmg = pHit_wk->mDamage;
        if (pEm->mpDamage_parent && pEm->mpDamage_parent->mGroup == pEm->mGroup)
            dmg >>= 2;
        attr &= ~0xc0000UL;
        dmg_id = com_damage_id_check(pEm, attr, pEm->mCom_damage_combo_count);
        pEm->mDamage_blood_type = Emnpc_damage_blood_type_get(dmg_id, pHit_wk);
        if (pEm->mDamage_mask_flag & (1 << dmg_id)) continue;
        DAT_004b1f0c->wep_timer[hit_work_no] = 10;
        pEm->mMuteki_flag = 10;
        pWep = pEm->mpWeapon[DAT_004b1780[hit_work_no]];
        if (pWep) {
            if (pPl->mHaziki_dir_flag)
                Com_damage_haziki_efc_set(pPl, pPl->mHaziki_dir_flag);
            if (DAT_004b1f0c->wep_life[hit_work_no] > 0) {
                DAT_004b1f0c->wep_life[hit_work_no] -= (short)dmg;
                pWep->mLife = DAT_004b1f0c->wep_life[hit_work_no];
                if ((DAT_004be564 & 0x100) && dmg > 0) {
                    pWep->mLife = 0;
                    DAT_004b1f0c->wep_life[hit_work_no] = 0;
                }
                pEm->mLife -= (short)(dmg / 10);
                if (pEm->mLife < 0) pEm->mLife = 0;
            }
            sceVu0CopyVector(pos, pHit_wk->mPos);
            Com_damage_guard_efc_set(pEm, pWep, pos, 0x100000000UL, hit_work_no);
            if (DAT_004b1f0c->wep_life[hit_work_no] > 0) {
                if (hit_work_no == 0)
                    se_call_setid_com(0x32e50600, pWep, pWep->mGroup, pWep->mId, pos, 0, 0, 0);
                else
                    se_call_setid_com(0x32e60600, pWep, pWep->mGroup, pWep->mId, pos, 0, 0, 0);
                break;
            }
            if (hit_work_no == 0) {
                se_call_setid_com(0x35e50600, pWep, pWep->mGroup, pWep->mId, pos, 0, 0, 0);
                Set_tbl_efc_pos(38, 0, 0x8000, pos);
            } else {
                se_call_setid_com(0x35e60600, pWep, pWep->mGroup, pWep->mId, pos, 0, 0, 0);
                Set_tbl_efc_pos(37, 0, 0x8000, pos);
                pEm->mCondition2 |= 0x1000000000000UL;
            }
        }
        dmg = Emnpc_damage_durability_calc(pEm, dmg);
        pEm->mNow_damage = dmg;
        DAT_004b1f0c->last_hit_no = hit_work_no;
        if (!(pEm->mCtrl_attr & 0x40000)) {
            pEm->mLife -= (short)dmg;
            if ((DAT_004be564 & 0x100) && dmg > 0)
                pEm->mLife = -1;
        }
        em42_damage_blood_set(pEm, pHit_wk, pEm->mDamage_blood_type, hit_work_no);
        if (pEm->mLife >= 0) {
            pEm->mCondition2 |= 1;
            if ((em_sequence_ck(pEm, 0x1000000) || pEm->mNo_damage_flag) &&
                !(pEm->mCondition3 & 0x1000000000UL) && super_armor_reaction(pEm))
                break;
            if (hit_work_no == 0 && super_armor_reaction(pEm))
                break;
            damage_start(pEm, dmg_id, 0);
        } else {
            if (pEm->mDie_flag == 1) pEm->mDie_flag = 0;
            die_count_up(pEm);
            die_start(pEm, 0);
        }
        return 1;
    }
    return 0;
}

#endif
