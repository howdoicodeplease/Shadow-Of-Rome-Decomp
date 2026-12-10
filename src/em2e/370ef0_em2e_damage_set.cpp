// Recovered from em2e.cpp: em2e_damage_set at 0x370ef0, 2444 bytes.

// Recovered from em2e.cpp: em2e_damage_set at 0x370ef0, 2444 bytes.
// em2e_damage_set

#ifndef RECOVERED_EM2E_DAMAGE_SET_CPP
#define RECOVERED_EM2E_DAMAGE_SET_CPP

// The em2e enemy taking hit dmg_id. It resets the chop type and motion, notes
// whether it is stunned (free flag +0x3a with life left), and sets the down
// timer to 80. In the burning state (free +0x4c) every hit but 6 and 7 plays
// common damage 53, sets die flag 3 and may start a camera shake. Otherwise
// each hit id picks a Human_com_damage_set / com_damage_init reaction; a
// stunned enemy only gets the damage flag and 10 frames of muteki. Hit 13
// handles the hold types 3 to 6. Returns 1 when a reaction was set, after
// counting hits (free +0x40, capped at 4, then the cancel flag).

#include "include/vu0.h"

class classCHARACTER;
class classEMNPC_CORE;
class classCAMERA_CTRL;
class classPLAYER;

struct EM2E_FREE {
    unsigned char _pad_0[0x1a];
    short m1a;               // +0x1a
    unsigned char _pad_1c[0x28 - 0x1c];
    unsigned char m28;       // +0x28
    unsigned char _pad_29[0x31 - 0x29];
    unsigned char m31;       // +0x31
    unsigned char _pad_32;
    unsigned char m33;       // +0x33
    unsigned char _pad_34[2];
    unsigned char m36;       // +0x36
    unsigned char m37;       // +0x37
    unsigned char _pad_38;
    unsigned char m39;       // +0x39
    unsigned char m3a;       // +0x3a
    unsigned char _pad_3b[0x40 - 0x3b];
    unsigned char m40;       // +0x40
    unsigned char _pad_41;
    unsigned char m42;       // +0x42
    unsigned char _pad_43[0x4c - 0x43];
    unsigned char m4c;       // +0x4c
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x1a];
    unsigned char mFree2;                  // +0x01a
    unsigned char _pad_1b[0x30 - 0x1b];
    unsigned long mCondition[2];           // +0x030
    unsigned char _pad_40[0xb2 - 0x40];
    short mAng_y;                          // +0x0b2
    unsigned char _pad_b4[0xe0 - 0xb4];
    float (*mpMtx)[4];                     // +0x0e0
    unsigned char _pad_e4[0x306 - 0xe4];
    short mMomentum;                       // +0x306
    unsigned char _pad_308[0x380 - 0x308];
    short mLife_max;                       // +0x380
    short mLife;                           // +0x382
    unsigned char _pad_384[0x468 - 0x384];
    unsigned short mDamage_dir;            // +0x468
    unsigned char _pad_46a[0x46e - 0x46a];
    unsigned char mCut_result;             // +0x46e
    unsigned char _pad_46f[0x484 - 0x46f];
    classPLAYER * mpHold_parent;           // +0x484
    unsigned char _pad_488[0x48c - 0x488];
    signed char mHold_damage_flag;         // +0x48c
    signed char mHold_damage_type;         // +0x48d
    unsigned char _pad_48e[0x4cd - 0x48e];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x664 - 0x4ce];
    signed char mCom_damage_id;            // +0x664
    signed char mCom_damage_type;          // +0x665
    short mCom_damage_timer;               // +0x666
    unsigned char _pad_668[0x66c - 0x668];
    signed char mCom_damage_signal;        // +0x66c
    unsigned char _pad_66d[0x71c - 0x66d];
    unsigned char mDamage_flag;            // +0x71c
    unsigned char _pad_71d;
    unsigned char mDie_flag;               // +0x71e
    unsigned char _pad_71f[0x738 - 0x71f];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char _pad_73a[0x75a - 0x73a];
    short mDown_timer;                     // +0x75a
    unsigned char _pad_75c[2];
    signed char mChop_type_keep;           // +0x75e
    unsigned char _pad_75f[0x780 - 0x75f];
    signed char mGuard_result_flag;        // +0x780
    unsigned char _pad_781[0x78b - 0x781];
    signed char mDamage_cancel_flag;       // +0x78b
    unsigned char _pad_78c[0x7ce - 0x78c];
    signed char mAttack_char_group;        // +0x7ce
    unsigned char _pad_7cf[0x9a0 - 0x7cf];
    EM2E_FREE mFree;                       // +0x9a0
};

extern int DAT_00523230 __attribute__((section(".data")));
extern unsigned int DAT_004ec270;

extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" int cam_aux_control_start(classCAMERA_CTRL *, float, unsigned char);
extern "C" void total_damage_reset(classEMNPC_CORE *);
extern "C" int Dir_base_get(void *, int);
extern "C" int Dir_face_get(int, int);
extern "C" void com_damage_init(classCHARACTER *, int, int, int, int, signed char);
extern "C" int com_damage_stun_time_get(classCHARACTER *, int);
extern "C" int aux_control_start(classPLAYER *, classEMNPC_EX *, void *, unsigned int, int);
extern "C" void Com_attack_aux_control(void);
extern "C" void Pl_backhold_param_set(classPLAYER *);
extern "C" void hold_damage_parent_set(classEMNPC_CORE *, classPLAYER *, int);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

int em2e_damage_set(classEMNPC_EX * pEm, int dmg_id)
{
    EM2E_FREE * pFree = &pEm->mFree;
    sceVu0FVECTOR pos;
    unsigned char stun = 0;
    classPLAYER * pPl;

    pEm->mChop_type_keep = -1;
    pEm->mFree2 &= ~1;
    com_wep_ex_motion_set((classCHARACTER *)pEm, 0, 0);
    if (pFree->m3a && pEm->mLife > 0) {
        stun = 1;
    }
    if (pEm->mAttack_char_group == 2) {
        pFree->m42 = 1;
    } else {
        pFree->m42 = 0;
    }
    sceVu0CopyVector(pos, pEm->mpMtx[3]);
    pEm->mDown_timer = 80;
    pFree->m28 = 2;
    pFree->m33 = 0;
    pFree->m31 = 0;
    if (pFree->m4c) {
        pEm->mMomentum = 450;
        pEm->mCut_result = 5;
        switch (dmg_id) {
        case 6: case 7:
            return 0;
        }
        pFree->m1a = 600;
        if (dmg_id != 128) {
            pFree->m4c = 0;
        }
        pFree->m3a = 0;
        pEm->mCom_damage_signal = 1;
        Human_com_damage_set(pEm, 53, pEm->mCut_result % 3, pEm->mDown_timer, -1, 0);
        pEm->mDie_flag = 3;
        if (!pFree->m39 && !pEm->mAttack_char_group) {
            if (cam_aux_control_start((classCAMERA_CTRL *)&DAT_00523230, 1.0f, 0) == 1) {
                pFree->m37 = 1;
                pFree->m36 = 30;
            }
        }
    } else {
        switch (dmg_id) {
        case 0:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            total_damage_reset((classEMNPC_CORE *)pEm);
            Human_com_damage_set(pEm, 0, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
            break;
        case 1:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            total_damage_reset((classEMNPC_CORE *)pEm);
            Human_com_damage_set(pEm, 1, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
            break;
        case 2:
        case 25:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            pEm->mDie_flag = 3;
            if (RAND() & 3) {
                pEm->mCom_damage_signal = 1;
            }
            com_damage_init((classCHARACTER *)pEm, 52, Dir_face_get(pEm->mAng_y + 2048, pEm->mDamage_dir), pEm->mDown_timer, 10, 1);
            break;
        case 3:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            pEm->mDie_flag = 3;
            com_damage_init((classCHARACTER *)pEm, 53, pEm->mCut_result % 3, pEm->mDown_timer, -1, 1);
            break;
        case 4:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            pEm->mDie_flag = 3;
            Human_com_damage_set(pEm, 55, 0, pEm->mDown_timer, -1, 0);
            break;
        case 5:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            pEm->mDie_flag = 3;
            pEm->mCom_damage_signal = 1;
            if (pEm->mCom_damage_id == 56) {
                pEm->mCom_damage_timer -= 30;
            }
            com_damage_init((classCHARACTER *)pEm, 56, pEm->mCom_damage_type, pEm->mCom_damage_timer, 10, 1);
            break;
        case 15:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            if (RAND() % 3) {
                pEm->mCom_damage_signal = 1;
            }
            pEm->mDie_flag = 3;
            if (pEm->mCondition[1] & 8) {
                com_damage_init((classCHARACTER *)pEm, 54, pEm->mCom_damage_type ? 0 : 1, pEm->mDown_timer, 10, 1);
            } else {
                com_damage_init((classCHARACTER *)pEm, 54, 1, pEm->mDown_timer, 10, 1);
            }
            break;
        case 16:
            pFree->m3a = 0;
            Human_com_damage_set(pEm, 11, 0, com_damage_stun_time_get((classCHARACTER *)pEm, 0), 10, 0);
            break;
        case 18:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            Human_com_damage_set(pEm, 13, 0, 0, 10, 0);
            break;
        case 19:
            return 0;
        case 20:
            *(int *)&pEm->mEmnpc_rno0 = 0x105;
            pFree->m3a = 0;
            Human_com_damage_set(pEm, 12, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
            break;
        case 8:
            pFree->m33 = 1;
            pFree->m3a = 0;
            Human_com_damage_set(pEm, 16, pEm->mGuard_result_flag, 0, 10, 0);
            break;
        case 9:
            pFree->m3a = 0;
            Human_com_damage_set(pEm, 0, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
            break;
        case 6:
        case 7:
            pFree->m3a = 0;
            Human_com_damage_set(pEm, 15, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 0);
            break;
        case 10:
            if (stun) {
                pEm->mDamage_flag = 1;
                pEm->mMuteki_flag = 10;
                return 0;
            }
            Human_com_damage_set(pEm, 13, 1, 0, 10, 0);
            break;
        case 17:
        case 11:
        case 12:
            return 0;
        case 13:
            pFree->m3a = 0;
            pPl = pEm->mpHold_parent;
            switch (pEm->mHold_damage_type) {
            case 3:
                if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 3, 0) < 0) {
                    pEm->mHold_damage_flag = 0;
                    return 0;
                }
                Human_com_damage_set(pEm, 21, pEm->mCom_damage_type, 0, 0, 0);
                break;
            case 4:
                Pl_backhold_param_set(pPl);
                com_damage_init((classCHARACTER *)pEm, 22, pEm->mCom_damage_type, 0, 0, 1);
                pEm->mDie_flag = 3;
                hold_damage_parent_set((classEMNPC_CORE *)pEm, pPl, -1);
                break;
            case 5:
                pEm->mHold_damage_flag = 0;
                pEm->mCom_damage_signal = 1;
                com_damage_init((classCHARACTER *)pEm, 2, Dir_base_get(pEm->mpMtx, pEm->mDamage_dir) ^ 1, 0, 10, 1);
                break;
            case 6:
                if (pEm->mLife < pEm->mLife_max / 5) {
                    if (aux_control_start(pPl, pEm, (void *)Com_attack_aux_control, 6, 0) < 0) {
                        pEm->mHold_damage_flag = 0;
                        return 0;
                    }
                    com_damage_init((classCHARACTER *)pEm, 24, pEm->mCom_damage_type, 0, 0, 0);
                    pEm->mDie_flag = 1;
                } else {
                    pEm->mHold_damage_flag = 0;
                    return 0;
                }
                break;
            default:
                pEm->mHold_damage_flag = 0;
                return 0;
            }
            break;
        case 128:
            if ((pEm->mCondition[0] & 8) || (pEm->mCondition[1] & 8)) {
                pEm->mDie_flag = 3;
            }
            pFree->m3a = 0;
            break;
        }
    }
    if (pFree->m40 < 4) {
        pFree->m40++;
    } else {
        pEm->mDamage_cancel_flag = 1;
    }
    pEm->mEmnpc_rno1 = 1;
    return 1;
}

#endif
