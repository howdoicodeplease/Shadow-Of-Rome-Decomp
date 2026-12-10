// Recovered from pl_common.cpp: Pl_attack_result_check at 0x15c580, 1780 bytes.
// group3 clean C

#ifndef RECOVERED_PL_ATTACK_RESULT_CHECK_CPP
#define RECOVERED_PL_ATTACK_RESULT_CHECK_CPP

class classHIT {
public:
    int mNum;
};

struct HIT_WORK {
    unsigned char be_flag;
    unsigned char _pad_1[0x70 - 1];
    unsigned long attack_attr;      // +0x70
    unsigned long damage_attr;      // +0x78
    unsigned char _pad_80[0x88 - 0x80];
    class classCHARACTER *pDamage_work; // +0x88
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x397 - 0x384];
    signed char mStatus;            // +0x397
    unsigned char _pad_398[0x4b0 - 0x398];
    classHIT mHit;                  // +0x4b0
    unsigned char _pad_4b4[0x4e8 - 0x4b4];
    unsigned long mWep_attr;        // +0x4e8
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0;            // +0x14
    unsigned char _pad_15[0x20 - 0x15];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition2;      // +0x28
    unsigned char _pad_30[0x90 - 0x30];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    classCHARACTER *mpRide;         // +0x384
    unsigned char _pad_388[0x430 - 0x388];
    classHIT mHit;                  // +0x430
    unsigned char _pad_434[0x448 - 0x434];
    unsigned long mDamage_flag;     // +0x448
};

class classPLAYER : public classCHARACTER {
public:
    unsigned char _pad_450[0x4cc - 0x450];
    signed char mArrow_flag;        // +0x4cc
    unsigned char _pad_4cd[0x51c - 0x4cd];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x63c - 0x524];
    signed char mCom_attack_mode;   // +0x63c
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned short mCom_attack_destroy; // +0x63e
    unsigned char mCom_attack_stop_timer; // +0x640
    unsigned char mCom_attack_slow_timer; // +0x641
    unsigned short mCom_attack_vib_level; // +0x642
    unsigned int mCom_attack_se_pl; // +0x644
    unsigned char _pad_648[0x6c2 - 0x648];
    unsigned char mPad_no;          // +0x6c2
    unsigned char _pad_6c3[0x6cc - 0x6c3];
    unsigned int mAttack_ctrl_flag; // +0x6cc
};

class classVIBRATION;
class classSAVEDATA;
class classWORK_CORE;

extern classVIBRATION DAT_004b1ba4 __attribute__((section(".sdata")));
extern classSAVEDATA DAT_00551c00;

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" int pl_attack_result_check_sub(classPLAYER *, HIT_WORK *);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void status_set(classWEAPON *, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" signed char set_common_vib(classVIBRATION *, unsigned char, unsigned char, signed char);
extern "C" int com_attack_weapon_life_set(classCHARACTER *, classWEAPON *, unsigned long, int, int);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" int Obstruct_check(classCHARACTER *, float *, float *, unsigned int);
extern "C" void com_damage_hold_param_set(classCHARACTER *, classCHARACTER *, int, int);
extern "C" void haziki_se_call(classCHARACTER *, unsigned char);
extern "C" void Com_damage_haziki_efc_set(classCHARACTER *, int);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

static inline void attack_se_call(classPLAYER *pPl, classWEAPON *pWep, HIT_WORK *pHit)
{
    unsigned int se;
    if ((pHit->damage_attr & 0x0400000000000000UL) && (se = pPl->mCom_attack_se_pl) != 0) {
        if (pWep)
            se_call_setid_com(se, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
        else
            se_call_setid_com(se, (unsigned int)pPl, 4, 47, pPl->mPos, 0, 0, 0);
    }
}

void Pl_attack_result_check(classPLAYER *pPl)
{
    classCHARACTER *pChar;
    classWEAPON *pWep;
    classWEAPON *pWep2;
    HIT_WORK *pHit;
    HIT_WORK *pHit2;
    int count;
    int flag;
    int result;

    result = 0;
    if (pPl->mAttack_ctrl_flag) {
        switch (pPl->mCom_attack_mode) {
        case 0:
            pWep = 0;
            if ((pHit = get_hit_work_adr(&pPl->mHit, pPl->mCom_attack_work_no)) != 0) {
                result = pl_attack_result_check_sub(pPl, pHit);
                flag = ((pPl->mCom_attack_work_no - 1) & 1) << 1;
            }
            break;
        case 1:
            pWep = pPl->mpWeapon[0];
            if (pWep && pWep->mStatus == 2) {
                if ((pHit = get_hit_work_adr(&pWep->mHit, pPl->mCom_attack_work_no)) != 0) {
                    result = pl_attack_result_check_sub(pPl, pHit);
                    flag = 0;
                }
                else if (pPl->mCondition2 & 0x100000000UL) {
                    result = 2;
                    flag = 0;
                }
            }
            break;
        case 2:
            pWep = pPl->mpWeapon[1];
            if (pWep && pWep->mStatus == 2) {
                if ((pHit = get_hit_work_adr(&pWep->mHit, pPl->mCom_attack_work_no)) != 0) {
                    result = pl_attack_result_check_sub(pPl, pHit);
                    flag = 2;
                }
                else if (pPl->mCondition2 & 0x100000000UL) {
                    flag = result = 2;
                }
            }
            break;
        }
    }

    pWep2 = pPl->mpWeapon[1];
    if (pWep2 && pWep2->mStatus == 2 && (pWep2->mWep_attr & 0x200000000000UL) && pPl->mArrow_flag < 0) {
        Set_all_tbl_efc_pos(39, 0x400, pWep2->mPos);
        status_set(pWep2, 9);
        result = 3;
        flag = 2;
    }

    switch (result) {
    case 1:
        attack_se_call(pPl, pWep, pHit);
        if (pHit->damage_attr & 0x0800000000000000UL)
            set_common_vib(&DAT_004b1ba4, pPl->mPad_no, 0, (signed char)pPl->mCom_attack_vib_level);
    case 2:
        if (pWep) {
            if (com_attack_weapon_life_set(pPl, pWep, pHit->damage_attr, pPl->mCom_attack_destroy, result > 0) <= 0) {
                if (!(pPl->mDamage_flag & 0xc0))
                    gain_career(&DAT_00551c00, 11, 1);
                if (!(pWep->mWep_attr & 0x8000000000UL)) {
                    attack_se_call(pPl, pWep, pHit);
                    se_call_setid_com(0xf00050b, (unsigned int)pPl, pPl->mGroup, pPl->mId, pPl->mPos, 0, 0, 0);
                    RNO_SET(pPl, (flag << 24) + 0x3100);
                    pPl->mAttack_ctrl_flag = 0;
                }
            }
            else {
                hit_stop_init(pPl, pPl->mCom_attack_stop_timer, pPl->mCom_attack_slow_timer, 0);
                pChar = pHit->pDamage_work;
                if (!(pPl->mCondition & 0x2000000000UL) && !(pChar->mDamage_flag & 0x20000000000UL)
                    && (pHit->attack_attr & 0x100)) {
                    if (pChar->mGroup == 2) {
                        pHit2 = get_hit_work_adr(&pChar->mHit, 0);
                        if ((pHit2->damage_attr & 0x100) && !Obstruct_check(pPl, pChar->mPos, pPl->mPos, 1))
                            com_damage_hold_param_set(pPl, pChar, 1, 5);
                    }
                    else if (pChar && pChar->mGroup == 4 && pChar->mpRide && pChar->mpRide->mGroup == 2
                        && (get_hit_work_adr(&pChar->mpRide->mHit, 0)->damage_attr & 0x100)
                        && !Obstruct_check(pPl, pChar->mpRide->mPos, pPl->mPos, 1)) {
                        com_damage_hold_param_set(pPl, pChar->mpRide, 1, 5);
                    }
                }
            }
        }
        break;
    case -1:
    case -2:
        set_common_vib(&DAT_004b1ba4, pPl->mPad_no, 3, (signed char)pPl->mCom_attack_vib_level);
        if (pWep) {
            if (pWep->mLife <= 0) {
                if (!(pPl->mDamage_flag & 0xc0))
                    gain_career(&DAT_00551c00, 11, 1);
                se_call_setid_com(0xf00050b, (unsigned int)pPl, pPl->mGroup, pPl->mId, pPl->mPos, 0, 0, 0);
            }
            if (com_attack_weapon_life_set(pPl, pWep, pHit->damage_attr, pPl->mCom_attack_destroy, result > 0) <= 0) {
                if (pWep->mWep_attr & 0x8000000000UL)
                    result = -2;
                else
                    result = -1;
            }
        }
        if (result == -2) {
            switch (pPl->mCom_attack_mode) {
            case 0:
                haziki_se_call(pPl, 47);
                break;
            case 1:
                Com_damage_haziki_efc_set(pPl, 1);
                break;
            case 2:
                Com_damage_haziki_efc_set(pPl, 2);
                break;
            }
            break;
        }
    case 3:
        RNO_SET(pPl, (flag << 24) + 0x3100);
        if (!(pPl->mDamage_flag & 0xc0))
            gain_career(&DAT_00551c00, 11, 1);
        se_call_setid_com(0xf00050b, (unsigned int)pPl, pPl->mGroup, pPl->mId, pPl->mPos, 0, 0, 0);
        pPl->mAttack_ctrl_flag = 0;
        break;
    }

    for (count = 1; count < pPl->mHit.mNum; count++)
        get_hit_work_adr(&pPl->mHit, count)->be_flag = 0;
}

#endif
