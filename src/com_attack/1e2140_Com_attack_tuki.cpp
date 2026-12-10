// Recovered from com_attack.cpp: Com_attack_tuki at 0x1e2140, 2492 bytes.
// Thrust attack; dead frame stores keep an empty if/else; sndatr 16-aligned for the retail stack layout.

// Recovered from com_attack.cpp: Com_attack_tuki at 0x1e2140, 2492 bytes.
// The thrust attack. State 0 picks the thrust motion from the attack type
// and the right-hand weapon's motion set (and which weapon is held), sets
// the charge timer and the next state. State 1 waits for the motion end.
// State 10 plays the weapon sound and the splash effects when the weapon
// tip enters or leaves water. States 20 and 21 are the ground smash (21
// shakes the pad and puts the maul effect under the tip). States 30 and
// 31 are the follow-up thrust with its combo check.

#ifndef RECOVERED_COM_ATTACK_TUKI_CPP
#define RECOVERED_COM_ATTACK_TUKI_CPP

#include "include/vu0.h"

class classEFFECT;
class classSND_ATR;
struct VIB_WORK;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(unsigned int motion, unsigned int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[0x8d];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[0x40];
    char *me0; // +0xe0
    unsigned char _pad_e4[0x404];
    unsigned long m4e8; // +0x4e8
    unsigned char _pad_4f0[0x60];
    signed char m550; // +0x550
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned long mCondition1; // +0x28
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[88];
    float mPos[4] __attribute__((aligned(16))); // +0x90
    unsigned char _pad_a0[380];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[707];
    unsigned char mWep_motion_id_wep_rh; // +0x4e3
    unsigned char _pad_4e4[48];
    classCHARACTER *m514; // +0x514
    unsigned char _pad_518[4];
    classWEAPON *mpWeapon_rh; // +0x51c
    classWEAPON *mpWeapon_lh; // +0x520
    unsigned char _pad_524[253];
    signed char mCom_attack_type; // +0x621
    short mCom_attack_timer; // +0x622
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[39];
    signed char mCom_attack_combo_count; // +0x64c
    signed char mCom_attack_combo_count_old; // +0x64d
    unsigned char _pad_64e[6];
    short mCom_attack_tame_timer; // +0x654
    unsigned char _pad_656[108];
    unsigned char m6c2; // +0x6c2
    unsigned char _pad_6c3[21];
    classCHARACTER *m6d8; // +0x6d8
};

extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));

extern "C" float sqrtf(float);
extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int Effect_get_water_height(float *, float *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" classEFFECT *Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
extern "C" unsigned int Set_maul_efc(float *);
extern "C" int Com_attack_combo_ck(classCHARACTER *, int, unsigned int, int, int, int);
extern "C" unsigned int seq_off(classMOTION_SPLINE *, unsigned int, unsigned int);
extern "C" void Com_attack_tame_ck(classCHARACTER *, int, int);
extern "C" void com_attack_param_set(classCHARACTER *);

int Com_attack_tuki(classCHARACTER *pCom)
{
    classCHARACTER *pObj;
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;
    sceVu0FVECTOR pos;
    unsigned long req;
    int frame;
    unsigned char sndatr[4] __attribute__((aligned(16)));
    float water_height;
    sceVu0FVECTOR eff_se_pos;

    pWep_rh = pCom->mpWeapon_rh;
    pWep_lh = pCom->mpWeapon_lh;
    switch (pCom->mCom_attack_rno0) {
    case 0:
        pCom->mCondition |= 0x80000000UL;
        switch (pCom->mCom_attack_type) {
        case 0:
            if (pWep_lh && (pWep_lh->m4e8 & 0x20000000)) {
                com_attack_param_init(pCom, 2, 7);
                com_wep_ex_motion_set(pCom, 1, 0);
                pCom->mpMotion_spline->frame_add_set(2815, 64);
                pCom->mCom_attack_tame_timer = 14;
            } else {
                com_attack_param_init(pCom, 0, 2);
                com_wep_ex_motion_set(pCom, 4, 0);
                pCom->mpMotion_spline->frame_add_set(0xa0a47, 64);
                pCom->mCom_attack_tame_timer = 24;
            }
            break;
        case 1:
            com_attack_param_init(pCom, 1, 7);
            com_wep_ex_motion_set(pCom, 0, 0);
            switch (pCom->mWep_motion_id_wep_rh) {
            case 1:
                switch (pWep_rh->mId) {
                case 2:
                case 213:
                case 43:
                case 160:
                    if (pCom->mCom_attack_combo_count_old) {
                        frame = 6;
                    } else {
                        frame = 6;
                    }
                    pCom->mpMotion_spline->frame_add_set(0x60a5a, 64);
                    pCom->mCom_attack_tame_timer = 8;
                    pCom->mCom_attack_rno0 = 9;
                    pWep_rh->m550 = Effect_get_water_height((float *)(pWep_rh->me0 + 240), &water_height);
                    break;
                case 1:
                case 212:
                    if (pCom->mCom_attack_combo_count_old) {
                        frame = 12;
                    } else {
                        frame = 0;
                    }
                    pCom->mpMotion_spline->frame_add_set((frame << 16) | 0xa66, 64);
                    pCom->mCom_attack_tame_timer = 2;
                    break;
                default:
                    if (pCom->mCom_attack_combo_count_old) {
                        frame = 8;
                    } else {
                        frame = 0;
                    }
                    pCom->mpMotion_spline->frame_add_set((frame << 16) | 0xa5b, 64);
                    pCom->mCom_attack_tame_timer = 1;
                    break;
                }
                break;
            case 2:
                switch (pWep_rh->mId) {
                case 4:
                case 215:
                    pCom->mpMotion_spline->frame_add_set(76, 64);
                    pCom->mCom_attack_tame_timer = 20;
                    break;
                default:
                    pCom->mpMotion_spline->frame_add_set(2613, 64);
                    pCom->mCom_attack_tame_timer = 21;
                    pCom->mCom_attack_rno0 = 19;
                    break;
                }
                break;
            case 3:
                if (pCom->mCondition1 & 0x40000000) {
                    pCom->mpMotion_spline->frame_add_set(0x51435, 2112);
                } else {
                    if (pCom->mGroup == 0) {
                        pObj = pCom->m6d8;
                    } else {
                        pObj = pCom->m514;
                    }
                    if (pObj && !(pObj->mCondition2 & (20UL << 32))) {
                        float dx = pObj->mPos[0] - pCom->mPos[0];
                        float dz = pObj->mPos[2] - pCom->mPos[2];
                        if (sqrtf(dx * dx + dz * dz) < 300.0f) {
                            com_attack_param_init(pCom, 1, 3);
                            pCom->mpMotion_spline->frame_add_set(2636, 64);
                            pCom->mCom_attack_rno0 = 29;
                            goto set_timer;
                        }
                    }
                    pCom->mpMotion_spline->frame_add_set(2613, 64);
                    pCom->mCom_attack_timer = 0;
                    pCom->mCom_attack_rno0 = 30;
                }
            set_timer:
                pCom->mCom_attack_tame_timer = 5;
                break;
            case 8:
                pCom->mpMotion_spline->frame_add_set(2640, 2112);
                pCom->mCom_attack_tame_timer = 1;
                break;
            case 11:
                pCom->mpMotion_spline->frame_add_set(2612, 64);
                pCom->mCom_attack_tame_timer = 10;
                break;
            default:
                return 1;
            }
            break;
        case 2:
            return 1;
        }
        pCom->mCom_attack_rno0++;
        break;
    case 1:
        if (pCom->mpMotion_spline->v1(0)) {
            return 1;
        }
        break;
    case 10:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 48) {
            if (pCom->mGroup == 0) {
                req = 0x10000600;
            } else {
                req = 0x2e000600;
            }
            se_call_setid_com(req, (unsigned int)pWep_rh, pWep_rh->mGroup, pWep_rh->mId, pWep_rh->mPos, 0, 0, 0);
            if (pWep_rh->m550 > 0) {
                sceVu0CopyVector(eff_se_pos, (float *)(pWep_rh->me0 + 240));
                pWep_rh->m550 = Effect_get_water_height(eff_se_pos, &water_height);
                if (water_height <= eff_se_pos[1]) {
                    Set_tbl_efc_pos(12, 0, 0x8000, (float *)(pWep_rh->me0 + 240));
                    Set_tbl_efc_pos(12, 1, 0x8000, (float *)(pWep_rh->me0 + 240));
                }
            } else if (pWep_rh->m550 != -2) {
                Set_tbl_efc_pos(12, 0, 0x8000, (float *)(pWep_rh->me0 + 240));
                Set_tbl_efc_pos(12, 1, 0x8000, (float *)(pWep_rh->me0 + 240));
            }
            pCom->mCom_attack_rno0 = 1;
        }
        if (frame_no_get(pCom->mpMotion_spline, 0) > 40 && pWep_rh->m550 >= 0) {
            sceVu0CopyVector(eff_se_pos, (float *)(pWep_rh->me0 + 240));
            pWep_rh->m550 = Effect_get_water_height(eff_se_pos, &water_height);
            if (pWep_rh->m550 == 1 && water_height > eff_se_pos[1]) {
                eff_se_pos[1] = water_height;
                get_sndatr_id(&DAT_004b1f54, sndatr, eff_se_pos, 2.0f);
                if (sndatr[0] == 6) {
                    se_call((sndatr[0] << 16) | 0x15000800, (unsigned int)pWep_rh, eff_se_pos, 0, 0, 0);
                }
                Set_tbl_efc_pos(12, 2, 0x8000, eff_se_pos);
                Set_tbl_efc_pos(12, 3, 0x8000, eff_se_pos);
                pWep_rh->m550 = -2;
            }
        }
        break;
    case 20:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 60) {
            com_attack_param_init(pCom, 1, 2);
            pCom->mCom_attack_tame_timer = -1;
            pCom->mCom_attack_rno0++;
        }
        break;
    case 21:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 81) {
            if (pWep_rh) {
                if (pCom->mGroup == 0) {
                    set_common_vib(&DAT_004b1ba4, pCom->m6c2, 4, 7);
                    req = 0x10030600;
                } else {
                    req = 0x2e030600;
                }
                se_call_setid_com(req, (unsigned int)pCom, pWep_rh->mGroup, pWep_rh->mId, pCom->mPos, 0, 0, 0);
                sceVu0CopyVector(pos, (float *)(pWep_rh->me0 + 240));
                pos[1] -= 20.0f;
                Set_maul_efc(pos);
            }
            pCom->mCom_attack_rno0 = 1;
        }
        break;
    case 30:
        if (frame_no_get(pCom->mpMotion_spline, 0) > 40) {
            pCom->mCom_attack_rno0 = 1;
            break;
        }
        if (Com_attack_combo_ck(pCom, 0, 0x20000, 25, 40, 1)) {
            com_attack_param_init(pCom, 1, 7);
            pCom->mpMotion_spline->frame_add_set(0x190a35, 2112);
            pCom->mCom_attack_combo_count++;
            pCom->mCom_attack_timer = 8;
            pCom->mCom_attack_rno0++;
        }
        break;
    case 31:
        if (pCom->mCom_attack_timer) {
            if (--pCom->mCom_attack_timer < 4) {
                seq_off(pCom->mpMotion_spline, 0x800000, 0);
            }
        } else if (frame_no_get(pCom->mpMotion_spline, 0) > 39) {
            if (pCom->mGroup == 0) {
                req = 0x10000600;
            } else {
                req = 0x2e000600;
            }
            se_call_setid_com(req, (unsigned int)pWep_rh, pWep_rh->mGroup, pWep_rh->mId, pWep_rh->mPos, 0, 0, 0);
            Set_maul_efc((float *)(pWep_rh->me0 + 240));
            pCom->mCom_attack_rno0 = 1;
        }
        break;
    }
    if (pCom->mCom_attack_tame_timer >= 0) {
        Com_attack_tame_ck(pCom, pCom->mCom_attack_tame_timer, 0);
    }
    com_attack_param_set(pCom);
    return 0;
}

#endif
