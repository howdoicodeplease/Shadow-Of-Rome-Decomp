// Recovered from c_emnpc_core.cpp: Emnpc_attack_result_check at 0x24a630, 3072 bytes.
// fable2 clean C

// Recovered from c_emnpc_core.cpp: Emnpc_attack_result_check at 0x24a630, 3072 bytes.
// Reads the hit works of both weapons and the body after an attack: decides
// hit, repelled (haziki) or weapon break, starts the recoil damage, the hit
// stop and the hit or repel sound. Returns 1 to 3 for a hit by the right
// weapon, left weapon or body, minus 1 or 2 for a recoil, 0 for nothing.

#ifndef RECOVERED_EMNPC_ATTACK_RESULT_CHECK_CPP
#define RECOVERED_EMNPC_ATTACK_RESULT_CHECK_CPP

class classMOTION_SPLINE;

class classHIT {
public:
    int mNum;
};

struct HIT_WORK {
    unsigned char be_flag;
    unsigned char _pad_1[0x70 - 1];
    unsigned long attack_attr;      // +0x70
    unsigned long damage_attr;      // +0x78
    unsigned char _pad_80[0xa0 - 0x80];
    int pPl_damage_work;            // +0xa0
    int pPl_throw_damage_work;      // +0xa4
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x4b0 - 0xa0];
    classHIT mHit;                  // +0x4b0
    unsigned char _pad_4b4[0x4e8 - 0x4b4];
    unsigned long mWep_attr;        // +0x4e8
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x01
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition2;      // +0x28
    unsigned char _pad_30[0x90 - 0x30];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x430 - 0x220];
    classHIT mHit;                  // +0x430
    unsigned char _pad_434[0x47c - 0x434];
    int mpPl_damage_work;           // +0x47c
    int mpPl_throw_damage_work;     // +0x480
    unsigned char _pad_484[0x4cc - 0x484];
    signed char mArrow_flag;        // +0x4cc
    unsigned char _pad_4cd[0x4fe - 0x4cd];
    short m4fe;                     // +0x4fe
    unsigned char _pad_500[0x51c - 0x500];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x63d - 0x524];
    unsigned char mCom_attack_work_no; // +0x63d
    unsigned short mCom_attack_destroy; // +0x63e
    unsigned char mCom_attack_stop_timer; // +0x640
    unsigned char mCom_attack_slow_timer; // +0x641
    unsigned char _pad_642[0x648 - 0x642];
    unsigned int mCom_attack_se;    // +0x648
    unsigned char _pad_64c[0x660 - 0x64c];
    signed char m660;               // +0x660
    unsigned char _pad_661[0x6c0 - 0x661];
    void (*mpAttack_hit_func)(classEMNPC_CORE *); // +0x6c0
    unsigned char _pad_6c4[0x710 - 0x6c4];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x71d - 0x714];
    unsigned char mAttack_result;   // +0x71d
    unsigned char _pad_71e[0x726 - 0x71e];
    short m726;                     // +0x726
    short m728;                     // +0x728
    unsigned char _pad_72a[0x75d - 0x72a];
    signed char m75d;               // +0x75d
    unsigned char _pad_75e[0x783 - 0x75e];
    signed char m783;               // +0x783
    unsigned char _pad_784[0x7c0 - 0x784];
    short m7c0;                     // +0x7c0
};

extern unsigned short DAT_004be2e8;

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" int Attack_result_check(unsigned long, unsigned long, unsigned int);
extern "C" int com_attack_weapon_life_set(classEMNPC_CORE *, classWEAPON *, unsigned long, int, int);
extern "C" void damage_start(classEMNPC_CORE *, int, int);
extern "C" void hit_stop_init(classEMNPC_CORE *, unsigned int, unsigned int, unsigned int);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void status_set(classWEAPON *, int);
extern "C" void com_damage_param_get(classEMNPC_CORE *, int);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Com_damage_haziki_efc_set(classEMNPC_CORE *, int);
extern "C" void haziki_se_call(classEMNPC_CORE *, unsigned char);

#define HIT_ON(attr) (((attr) & 0x8000000000000000UL) && ((attr) & 0x00f0000000000000UL))
#define SEQ_CHK(p, m) (((p)->mCtrl_attr & 1) ? 0 : (seq_get((p)->mpMotion_spline, 0) & (m)))

static inline void damage_param_get(classEMNPC_CORE *pEm, unsigned char id)
{
    HIT_WORK *pHit;

    com_damage_param_get(pEm, id);
    pHit = get_hit_work_adr(&pEm->mHit, id);
    pEm->mpPl_damage_work = pHit->pPl_damage_work;
    pEm->mpPl_throw_damage_work = pHit->pPl_throw_damage_work;
}

int Emnpc_attack_result_check(classEMNPC_CORE *pEm)
{
    signed char hazi;
    HIT_WORK *pHit2;
    classWEAPON *pSe;
    classWEAPON *pWep1;
    HIT_WORK *pHit;
    classWEAPON *pWep0;
    unsigned long attr;
    int result;
    int no_se;
    int hit_se;
    int chk;
    int count;

    hazi = -1;
    pSe = 0;
    result = 0;
    no_se = 0;
    hit_se = 0;
    pEm->mAttack_result &= 0xf0;
    chk = 2;
    if (pEm->mAttack_result & 0xc0) {
        for (count = 1; count < pEm->mHit.mNum; count++) {
            get_hit_work_adr(&pEm->mHit, count)->be_flag = 0;
        }
        get_hit_work_adr(&pEm->mHit, 0)->attack_attr = 0;
        return 0;
    }
    pWep0 = pEm->mpWeapon[0];
    if (pWep0 != 0) {
        pHit = get_hit_work_adr(&pWep0->mHit, pEm->mCom_attack_work_no);
        if (pHit != 0 && pHit->be_flag != 0) {
            attr = pHit->damage_attr;
            if (HIT_ON(attr)) {
                if ((chk = Attack_result_check(pHit->attack_attr, attr, 0)) == 0 && !(pHit->attack_attr & 0x100000000000UL)
                    && ((pHit->attack_attr & 0x400000000UL) || !(attr & 0x0008000000000000UL))) {
                    pEm->mAttack_result |= 0x40;
                    if (!(pEm->mCtrl_attr & 0x1000)) {
                        if (com_attack_weapon_life_set(pEm, pWep0, attr, pEm->mCom_attack_destroy, chk == 2) <= 0) {
                            pEm->m783 = 1;
                            pEm->m7c0 = 0;
                        }
                        pEm->m75d = -1;
                        damage_start(pEm, 7, 1);
                        result = -1;
                        hazi = 1;
                        pSe = pWep0;
                    }
                }
                else {
                    pEm->mAttack_result |= 0x11;
                    hit_stop_init(pEm, pEm->mCom_attack_stop_timer, pEm->mCom_attack_slow_timer, 0);
                    result = 1;
                    pSe = pWep0;
                    if (!(pHit->damage_attr & 0x0400000000000000UL)) {
                        no_se = 1;
                    }
                    if (pHit->damage_attr & 0x0003000000000000UL) {
                        hit_se = 1;
                    }
                }
            }
            else if ((pEm->mCondition2 & 0x200000000UL) && (pEm->mCondition2 & 0x100000000UL)) {
                result = 1;
                chk = -1;
                pSe = pWep0;
            }
        }
    }
    pWep1 = pEm->mpWeapon[1];
    if (pWep1 != 0) {
        pHit2 = get_hit_work_adr(&pWep1->mHit, pEm->mCom_attack_work_no);
        if (pHit2 != 0) {
            if (pHit2->be_flag != 0) {
                attr = pHit2->damage_attr;
                if (HIT_ON(attr)) {
                    if ((chk = Attack_result_check(pHit2->attack_attr, attr, 0)) == 0 && !(pHit2->attack_attr & 0x100000000000UL)
                        && ((pHit2->attack_attr & 0x400000000UL) || !(attr & 0x0008000000000000UL))) {
                        pEm->mAttack_result |= 0x80;
                        if (!(pEm->mCtrl_attr & 0x1000)) {
                            if (com_attack_weapon_life_set(pEm, pWep1, attr, pEm->mCom_attack_destroy, chk == 2) <= 0) {
                                pEm->m783 = 1;
                                pEm->m7c0 = 0;
                            }
                            pEm->m75d = -1;
                            damage_start(pEm, 6, 1);
                            result = -2;
                            hazi = 2;
                            pSe = pWep1;
                        }
                    }
                    else {
                        pEm->mAttack_result |= 0x22;
                        hit_stop_init(pEm, pEm->mCom_attack_stop_timer, pEm->mCom_attack_slow_timer, 0);
                        result = 2;
                        pSe = pWep1;
                        if (!(pHit2->damage_attr & 0x0400000000000000UL)) {
                            no_se = 1;
                        }
                        if (pHit2->damage_attr & 0x0003000000000000UL) {
                            hit_se = 1;
                        }
                    }
                }
                else if ((pEm->mCondition2 & 0x200000000UL) && (pEm->mCondition2 & 0x100000000UL)) {
                    result = 2;
                    chk = -1;
                    pSe = pWep1;
                }
            }
        }
        else if ((pWep1->mWep_attr & 0x200000000000UL) && pEm->mArrow_flag < 0) {
            Set_all_tbl_efc_pos(39, 0x400, pWep1->mPos);
            status_set(pWep1, 9);
            pEm->m783 = 1;
            pEm->m7c0 = 0;
            pEm->m75d = -1;
            damage_start(pEm, 6, 1);
            result = -2;
            hazi = 2;
            pSe = pWep1;
        }
    }
    pHit2 = get_hit_work_adr(&pEm->mHit, pEm->mCom_attack_work_no);
    if (pHit2 != 0 && pHit2->be_flag != 0) {
        attr = pHit2->damage_attr;
        if (HIT_ON(attr)) {
            if ((chk = Attack_result_check(pHit2->attack_attr, attr, 0)) == 0 && !(pHit2->attack_attr & 0x100000000000UL)
                && ((pHit2->attack_attr & 0x400000000UL) || !(attr & 0x0008000000000000UL))) {
                damage_param_get(pEm, pEm->mCom_attack_work_no);
                if (SEQ_CHK(pEm, 0xffffffff80000000UL)) {
                    pEm->m75d = -1;
                    damage_start(pEm, 7, 1);
                    result = -1;
                    hazi = 3;
                }
                else if (SEQ_CHK(pEm, 0x40000000UL)) {
                    pEm->m4fe = pEm->mDir_y;
                    pEm->m75d = -1;
                    damage_start(pEm, 6, 1);
                    result = -2;
                    hazi = 3;
                }
            }
            else {
                if (SEQ_CHK(pEm, 0xffffffff80000000UL)) {
                    pEm->mAttack_result |= 0x11;
                }
                else if (SEQ_CHK(pEm, 0x40000000UL)) {
                    pEm->mAttack_result |= 0x22;
                }
                hit_stop_init(pEm, pEm->mCom_attack_stop_timer, pEm->mCom_attack_slow_timer, 0);
                if (!(pHit2->damage_attr & 0x0400000000000000UL)) {
                    no_se = 1;
                }
                if (pHit2->damage_attr & 0x0003000000000000UL) {
                    hit_se = 1;
                }
                result = 3;
            }
        }
    }
    pHit = get_hit_work_adr(&pEm->mHit, 6);
    if (pHit != 0 && pHit->be_flag != 0) {
        attr = pHit->damage_attr;
        if (HIT_ON(attr)) {
            pEm->m660 = 1;
        }
    }
    if (result > 0) {
        pEm->m726 = 0;
        pEm->m728 = 0;
        if (!(pEm->mCtrl_attr & 0x1000)) {
            if (pWep0 != 0 && result == 1) {
                if (com_attack_weapon_life_set(pEm, pWep0, attr, pEm->mCom_attack_destroy, chk == 2) <= 0) {
                    pEm->m783 = 1;
                    pEm->m7c0 = 0;
                    pEm->m75d = -1;
                    damage_start(pEm, 7, 1);
                    se_call_setid_com(0x0f00090c, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
                }
            }
            if (pWep1 != 0 && result == 2) {
                if (com_attack_weapon_life_set(pEm, pWep1, attr, pEm->mCom_attack_destroy, chk == 2) <= 0) {
                    pEm->m783 = 1;
                    pEm->m7c0 = 0;
                    pEm->m75d = -1;
                    damage_start(pEm, 6, 1);
                    se_call_setid_com(0x0f00090c, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
                }
            }
        }
        if (pEm->mCom_attack_se != 0) {
            switch (chk) {
            case 0:
            case 1:
                switch (result) {
                case 1:
                    Com_damage_haziki_efc_set(pEm, 1);
                    break;
                case 2:
                    Com_damage_haziki_efc_set(pEm, 2);
                    break;
                case 3:
                    haziki_se_call(pEm, 47);
                    break;
                }
                if (hit_se == 0) {
                    break;
                }
            case 2:
                if (no_se == 0) {
                    if (pSe == 0) {
                        switch (pEm->mId) {
                        case 53:
                            if (DAT_004be2e8 != 16) {
                                se_call_setid_com(pEm->mCom_attack_se, (unsigned int)pEm, 4, 191, pEm->mPos, 0, 0, 0);
                            }
                            else {
                                se_call_setid_com(pEm->mCom_attack_se, (unsigned int)pEm, 4, 47, pEm->mPos, 0, 0, 0);
                            }
                            break;
                        case 9:
                            se_call_setid_com(pEm->mCom_attack_se, (unsigned int)pEm, 4, 48, pEm->mPos, 0, 0, 0);
                            break;
                        case 64:
                        case 75:
                            se_call_setid_com(pEm->mCom_attack_se, (unsigned int)pEm, 2, 64, pEm->mPos, 0, 0, 0);
                            break;
                        case 67:
                            se_call_setid_com(pEm->mCom_attack_se, (unsigned int)pEm, 2, 67, pEm->mPos, 0, 0, 0);
                            break;
                        default:
                            se_call_setid_com(pEm->mCom_attack_se, (unsigned int)pEm, 4, 47, pEm->mPos, 0, 0, 0);
                            break;
                        }
                    }
                    else {
                        se_call_setid_com(pEm->mCom_attack_se, (unsigned int)pSe, pSe->mGroup, pSe->mId, pSe->mPos, 0, 0, 0);
                    }
                }
                break;
            }
        }
        if (pEm->mpAttack_hit_func != 0) {
            pEm->mpAttack_hit_func(pEm);
        }
    }
    if (result < 0) {
        if (pEm->mCom_attack_se != 0) {
            switch (chk) {
            case 0:
            case 1:
                switch (hazi) {
                case 1:
                    haziki_se_call(pEm, pWep0->mId);
                    break;
                case 2:
                    haziki_se_call(pEm, pWep1->mId);
                    break;
                case 3:
                    haziki_se_call(pEm, 47);
                    break;
                }
                break;
            }
        }
    }
    if (pEm->mHit.mNum != 0) {
        for (count = 1; count < pEm->mHit.mNum; count++) {
            get_hit_work_adr(&pEm->mHit, count)->be_flag = 0;
        }
    }
    return result;
}

#endif
