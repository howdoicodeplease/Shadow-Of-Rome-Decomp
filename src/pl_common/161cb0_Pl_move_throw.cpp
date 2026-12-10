// Recovered from pl_common.cpp: Pl_move_throw at 0x161cb0, 2760 bytes.
// Pl_move_throw

// Pl_move_throw at 0x161cb0, 2760 bytes (pl_common.cpp).

#ifndef RECOVERED_PL_MOVE_THROW_CPP
#define RECOVERED_PL_MOVE_THROW_CPP

#include "include/vu0.h"

class classCHARACTER;
class classMOTION_SPLINE;
class classOBJ_MODEL;
class classPAD;

class MOTION {
public:
    virtual void f0(void);
    virtual int f1(int);                     // vtable +0x0c
    virtual void set(unsigned int, unsigned int);    // vtable +0x10
};

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;            // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition_old;   // +0x28
    unsigned char _pad_30[0x50 - 0x30];
    unsigned int mModel_attr;       // +0x50
    unsigned char _pad_54[0x90 - 0x54];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    MOTION * mpMotion;              // +0x21c
    unsigned char _pad_220[0x300 - 0x220];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0x448 - 0x304];
    unsigned long mAttribute;       // +0x448
    unsigned char _pad_450[0x4ca - 0x450];
    signed char mCarry_flag;        // +0x4ca
    unsigned char _pad_4cb[1];
    signed char mArrow_flag;        // +0x4cc
    unsigned char _pad_4cd[0x4e0 - 0x4cd];
    unsigned char mWep_motion_id_use;       // +0x4e0
    unsigned char mWep_motion_id_use_old;   // +0x4e1
    unsigned char _pad_4e2[0x4fc - 0x4e2];
    short mGuard_dir_x;             // +0x4fc
    unsigned char _pad_4fe[0x504 - 0x4fe];
    float mSpd_y_throw;             // +0x504
    float mSpd_z_throw;             // +0x508
    short mDir_x_throw;             // +0x50c
    unsigned char _pad_50e[0x518 - 0x50e];
    classOBJ_MODEL * mpThrow;       // +0x518
    classWEAPON * mpWeapon[13];     // +0x51c
    unsigned char _pad_550[0x5d8 - 0x550];
    unsigned char mCamera_fps_mode; // +0x5d8
    unsigned char _pad_5d9[0x621 - 0x5d9];
    signed char mCom_attack_type;   // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0;   // +0x624
    unsigned char _pad_625[0x6c2 - 0x625];
    unsigned char mPad_no;          // +0x6c2
    unsigned char _pad_6c3[0x6cc - 0x6c3];
    unsigned int mAttack_ctrl_flag; // +0x6cc
    short mCrouch_scr_check_flag;   // +0x6d0
    unsigned char _pad_6d2[0x6d8 - 0x6d2];
    classOBJ_MODEL * mpLockon;      // +0x6d8
    unsigned char _pad_6dc[0x72c - 0x6dc];
    classOBJ_MODEL * mpThrow_old;   // +0x72c
    short mThrow_status;            // +0x730
    unsigned char _pad_732[0x770 - 0x732];
    short mThrow_camera_dir_x;      // +0x770
    unsigned char _pad_772[0x7ec - 0x772];
    unsigned int mPad;              // +0x7ec
};

extern signed char DAT_004e6e70;
extern unsigned int DAT_00552230;
extern unsigned char DAT_0055140d;
extern float DAT_005232e0;
extern float DAT_005232ec;
extern float DAT_005232f0;
extern classPAD DAT_004bc400;
extern sceVu0FVECTOR DAT_005232a0;
extern unsigned int DAT_005233a4;

extern "C" int Pl_equip_back_status_get(classPLAYER *);
extern "C" int weapon_throw_dir_set(classPLAYER *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" void analog_cross_get(classPAD *, int, int, short *, short *, short);
extern "C" int Dir_diff_get(int, int);
extern "C" int Dir_move(short *, short, short);
extern "C" int com_wep_ex_motion_calc(classPLAYER *, int);
extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void frame_add_set(MOTION *, int, unsigned int);
extern "C" int weapon_throw_spd_set(classPLAYER *, classOBJ_MODEL *, classWEAPON *, float *, float *);
extern "C" unsigned char motion_no_get(MOTION *, unsigned int);
extern "C" unsigned int frame_no_get(MOTION *, unsigned int);
extern "C" int Dir_value_get(int);
extern "C" void com_motion_rate_set(classPLAYER *, float, unsigned int);
extern "C" classOBJ_MODEL * weapon_throw_search(classPLAYER *);
extern "C" int Com_attack_equip_hand(classPLAYER *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

inline int Pl_throw_ck(classPLAYER * pPl)
{
    if (!(DAT_00552230 & 0x20000)) {
        return 0;
    }
    if (pPl->mCamera_fps_mode) {
        return 0;
    }
    if (pPl->mPad & 0x100000) {
        return 1;
    }
    return 0;
}

inline int Pl_crouch_ck(classPLAYER * pPl)
{
    if (pPl->mAttribute & 0xc0) {
        if (!(DAT_00552230 & 0x40000)) {
            return 0;
        }
    } else {
        if (!(DAT_00552230 & 0x10000)) {
            return 0;
        }
    }
    if (pPl->mCrouch_scr_check_flag) {
        return pPl->mCrouch_scr_check_flag;
    }
    if (pPl->mPad & 0x800000) {
        return 1;
    }
    return 0;
}

inline int crouch_turn_check(classPLAYER * pPl)
{
    classWEAPON * pCarry = pPl->mpWeapon[1];
    unsigned int pad = pPl->mPad;

    if (pad & 0x10000) {
        if (!(pPl->mAttribute & 0xc0)) {
            return 1;
        }
        if (!(pad & 0x400000) || (pCarry && (pCarry->mAttr & 0x800000000000UL))) {
            return 1;
        }
        return 2;
    }
    return 0;
}

inline int throw_type_get(classPLAYER * pPl, int type)
{
    classWEAPON * pWep = pPl->mpWeapon[2];

    switch (type) {
    case 1:
        if (pWep && (pWep->mAttr & 2)) {
            return 3;
        }
        if (pPl->mArrow_flag > 1) {
            return 4;
        }
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    }
    return 0;
}

unsigned int Pl_move_throw(classPLAYER * pPl)
{
    unsigned int ret_flag = 0;
    unsigned int cam_flag;
    short analog_x;
    short analog_y;
    short dir_diff_x;
    int type;
    unsigned int motion0;
    unsigned int motion1;
    float project;
    sceVu0FVECTOR pos_adj;

    pPl->mpThrow_old = pPl->mpThrow;
    if (DAT_004e6e70 > 1) {
        cam_flag = 0;
        pPl->mCondition |= 0xc000001;
    } else if (!pPl->mRno3) {
        cam_flag = 4;
        if (pPl->mPad & 0x10000000) {
            cam_flag |= 0x400;
        } else if (pPl->mPad & 0x20000000) {
            cam_flag |= 0x800;
        }
        pPl->mModel_attr |= 0x200;
        pPl->mCondition |= 0x0800000008000001UL;
    } else {
        if (Pl_throw_ck(pPl) && !(pPl->mCondition_old & 0x800000000UL)) {
            pPl->mRno3 = 0;
        }
        cam_flag = 0;
        pPl->mpThrow = pPl->mpLockon;
        pPl->mCondition |= 1;
    }
    switch (pPl->mRno2) {
    case 0:
        if ((pPl->mCondition_old & 0x4000000) && pPl->mpLockon) {
            pPl->mThrow_camera_dir_x = pPl->mGuard_dir_x;
        } else {
            pPl->mDir_x_throw = 0;
            pPl->mThrow_camera_dir_x = 0;
        }
        pPl->mThrow_status = 0;
        pPl->mRno2++;
    case 1:
        if (!pPl->mAttack_ctrl_flag && (type = Pl_equip_back_status_get(pPl))) {
            pPl->mCom_attack_rno0 = 0;
            pPl->mCom_attack_type = throw_type_get(pPl, type);
            pPl->mAttack_ctrl_flag = 0;
            pPl->mRno2++;
            break;
        }
        if ((pPl->mAttack_ctrl_flag & 3) && !(pPl->mAttack_ctrl_flag & 0x200)) {
            break;
        }
        if (pPl->mArrow_flag > 0 && DAT_004e6e70 > 1) {
            weapon_throw_dir_set(pPl, pPl->mpLockon, pPl->mpWeapon[1], 32);
        } else {
            {
                float far_z = DAT_005232f0;
                float near_z = DAT_005232ec;
                project = 1.0f - 0.5f * ((near_z - DAT_005232e0) / (near_z - far_z));
            }
            analog_cross_get(&DAT_004bc400, pPl->mPad_no, 0, &analog_x, &analog_y, 64);
            if (DAT_0055140d & 1) {
                analog_x = -analog_x;
            }
            if (DAT_0055140d & 2) {
                analog_y = -analog_y;
            }
            if ((((pPl->mThrow_camera_dir_x = (pPl->mThrow_camera_dir_x - (short)(project * analog_y) / 4) & 0xfff) + 640) & 0xfff) > 1024) {
                if (pPl->mThrow_camera_dir_x > 2048) {
                    pPl->mThrow_camera_dir_x = 3456;
                } else {
                    pPl->mThrow_camera_dir_x = 384;
                }
            }
            pPl->mDir_y = (pPl->mDir_y - (short)(project * analog_x) / 3) & 0xfff;
        }
        if ((pPl->mCondition_old & 0x4000000) && pPl->mpLockon) {
            dir_diff_x = ABS(Dir_diff_get(pPl->mThrow_camera_dir_x, pPl->mGuard_dir_x)) / 6;
            if (dir_diff_x > 32) {
                dir_diff_x = 32;
            }
            if (dir_diff_x < 2) {
                dir_diff_x = 2;
            }
            Dir_move(&pPl->mThrow_camera_dir_x, pPl->mGuard_dir_x, dir_diff_x);
        }
        if (!(pPl->mCondition_old & 0x40000000)) {
            pPl->mDir_x_throw = pPl->mThrow_camera_dir_x;
        }
        if (!(pPl->mAttack_ctrl_flag & 3)) {
            if (pPl->mArrow_flag < 2) {
                if (pPl->mCarry_flag) {
                    if (!Pl_crouch_ck(pPl)) {
                        motion0 = 195;
                    } else {
                        motion0 = 189;
                        cam_flag |= 0x20;
                        pPl->mCondition |= 0x80;
                    }
                } else {
                    if (!Pl_crouch_ck(pPl)) {
                        motion0 = 48;
                    } else {
                        motion0 = 31;
                        cam_flag |= 0x20;
                        pPl->mCondition |= 0x80;
                    }
                }
                com_wep_ex_motion_set(pPl, com_wep_ex_motion_calc(pPl, 0), 0);
                if (pPl->mWep_motion_id_use_old != pPl->mWep_motion_id_use) {
                    pPl->mpMotion->set(motion0 | 0xa00, 64);
                } else {
                    pPl->mpMotion->set(motion0 | 0xa00, 80);
                }
                frame_add_set(pPl->mpMotion, 0, 0);
            } else {
                if (pPl->mArrow_flag != 3 && pPl->mpMotion->f1(0)) {
                    pPl->mArrow_flag = 3;
                    motion0 = 245;
                } else {
                    weapon_throw_spd_set(pPl, pPl->mpThrow, pPl->mpWeapon[1], &pPl->mSpd_y_throw, &pPl->mSpd_z_throw);
                    motion0 = motion_no_get(pPl->mpMotion, 0);
                }
                switch (motion0) {
                case 238:
                    if (pPl->mDir_x_throw < 2048) {
                        motion1 = 239;
                    } else {
                        motion1 = 240;
                    }
                    break;
                case 248:
                    if (pPl->mDir_x_throw < 2048) {
                        motion1 = 249;
                    } else {
                        motion1 = 250;
                    }
                    break;
                case 245:
                    if (pPl->mDir_x_throw < 2048) {
                        motion1 = 251;
                    } else {
                        motion1 = 252;
                    }
                    break;
                }
                com_wep_ex_motion_set(pPl, com_wep_ex_motion_calc(pPl, 0), 0);
                if (pPl->mWep_motion_id_use_old != pPl->mWep_motion_id_use) {
                    pPl->mpMotion->set(motion0, 64);
                } else {
                    pPl->mpMotion->set(motion0, 80);
                }
                pPl->mpMotion->set(motion1 | (frame_no_get(pPl->mpMotion, 0) << 16), 1026);
                com_motion_rate_set(pPl, ABS(Dir_value_get(pPl->mDir_x_throw)) / 512.0f, 2);
            }
        }
        if (DAT_004e6e70 > 1) {
            pPl->mpThrow = pPl->mpLockon;
        } else if (!(pPl->mCondition_old & 0x40000000)) {
            pPl->mpThrow = weapon_throw_search(pPl);
        }
        break;
    case 2:
        if (Com_attack_equip_hand(pPl)) {
            pPl->mRno2--;
        }
        break;
    }
    sceVu0CopyVector(pos_adj, pPl->mPos);
    if (!(pPl->mCondition & 0x80)) {
        pos_adj[1] += 0.95f * pPl->mHeight;
    } else {
        pos_adj[1] += 0.5f * pPl->mHeight;
    }
    sceVu0CopyVector(DAT_005232a0, pos_adj);
    DAT_005233a4 = cam_flag;
    if (crouch_turn_check(pPl)) {
        pPl->mCondition |= 0x4000000;
    }
    return ret_flag;
}

#endif
