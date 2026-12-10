// Recovered from c_camera_ctrl.cpp: free_move at 0x2677e0, 2984 bytes.

#ifndef RECOVERED_FREE_MOVE_CPP
#define RECOVERED_FREE_MOVE_CPP

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL::free_move at 0x2677e0, 2984 bytes.

#ifndef RECOVERED_C_CAMERA_CTRL_FREE_MOVE_CPP
#define RECOVERED_C_CAMERA_CTRL_FREE_MOVE_CPP

// Free camera update. Picks the control type from the player camera flags,
// the player state and the current action attribute (aux camera), resets
// the control steps when the type changes, eases the field of view, runs
// the move_typeNN routine for the type, then blends the camera position
// toward its target by mRate and hands the result to the camera.
// Both switches use jump tables in .rodata at 0x49fee0 (ctrl type, 28
// entries) and 0x49ff50 (aux type, 7 entries).

#include "include/vu0.h"

class classCAMERA {
public:
    sceVu0FVECTOR mPos;             // +0x00
    sceVu0FVECTOR mTgt;             // +0x10
    unsigned char _pad_20[0x1c];
    float mFov;                     // +0x3c
    void set(unsigned short type);
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mFlag;            // +0x20
    unsigned char _pad_28[0x68];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x4d0];
    void *mp584;                    // +0x584
    unsigned char _pad_588[0x1e8];
    short m770;                     // +0x770
};

class classWORK_MAN {
public:
    classPLAYER * get_pl_work_adr(int mode, float (*pPos)[4]);
};

struct ACT_ATR_PARAM {
    unsigned char mType;            // +0x0
    unsigned char mMode;            // +0x1
    unsigned char _pad_2[2];
    unsigned short mFlag;           // +0x4
    unsigned char _pad_6[4];
    short mDir_x;                   // +0xa
    short mDir_y;                   // +0xc
    unsigned char _pad_e[0x12];
    sceVu0FVECTOR mPos;             // +0x20
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    classCAMERA *mpCamera;          // +0x8
    unsigned char _pad_c[1];
    unsigned char mAux_ex_flag;     // +0xd
    unsigned char _pad_e[1];
    unsigned char mAux_type;        // +0xf
    sceVu0FVECTOR mCam_pos;         // +0x10
    sceVu0FVECTOR mCam_tgt;         // +0x20
    unsigned char _pad_30[0x40];
    sceVu0FVECTOR m70;              // +0x70
    sceVu0FVECTOR m80;              // +0x80
    sceVu0FVECTOR m90;              // +0x90
    sceVu0FVECTOR ma0;              // +0xa0
    float mFov;                     // +0xb0
    unsigned char _pad_b4[8];
    float mFov_min;                 // +0xbc
    float mFov_max;                 // +0xc0
    float mHeight;                  // +0xc4
    float mHeight_tgt;              // +0xc8
    unsigned char _pad_cc[0xc];
    short mPad_delay_start_y;       // +0xd8
    unsigned char _pad_da[2];
    short mPad_delay_timer;         // +0xdc
    unsigned char _pad_de[0x1e];
    short mAux_dir_x;               // +0xfc
    short mAux_dir_y;               // +0xfe
    unsigned char _pad_100[0x1c];
    float mAux_dist;                // +0x11c
    unsigned char _pad_120[0x18];
    float m138;                     // +0x138
    float m13c;                     // +0x13c
    float mRate;                    // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mDir;             // +0x150
    sceVu0FVECTOR mDir_tgt;         // +0x160
    short mCam_target_dir_y;        // +0x170
    unsigned char _pad_172[2];
    unsigned int mPl_camera_ctrl_flag; // +0x174
    unsigned char _pad_178[6];
    signed char mCtrl_rno0;         // +0x17e
    signed char mCtrl_rno1;         // +0x17f
    unsigned char mCtrl_type;       // +0x180
    unsigned char mCtrl_type_old;   // +0x181
    unsigned char mStatus_flg;      // +0x182
    void free_move(void);
    unsigned char get_normal_cam_type(unsigned short mode);
    int move_type06(float *pos, unsigned short dir_x, unsigned short dir_y);
    int move_type0b(classPLAYER *pPl);
    int move_type07(classPLAYER *pPl);
    int move_type01(float *pos, short dir_x, short dir_y, int div);
    int move_type02(float *pos, short dir_x, short dir_y, float dist);
    int move_type03(float *pos, short dir_x, short dir_y, float dist);
    int move_type05(classPLAYER *pPl);
    int move_type15(float *tgt_pos, float dist, float rate);
    int move_type14(classPLAYER *pPl);
    int move_type16(classPLAYER *pPl);
    int move_type20(classPLAYER *pPl);
    int move_type18(float *pos, short dir_y);
    int move_type08(float *pos0, float *pos1, float pos_rate, float dis_rate, short dir_x, short dir_y, unsigned char flag);
    int move_type19(float *cam_pos, float *tgt_pos);
    int move_type1b(classPLAYER *pPl);
    int move_type1d(classPLAYER *pPl);
    int move_type1e(classPLAYER *pPl);
    int move_type1f(classPLAYER *pPl);
    int move_type21(classPLAYER *pPl);
};

extern classWORK_MAN DAT_004e69e0 __attribute__((section(".data")));
extern unsigned short DAT_004be2e8;
extern ACT_ATR_PARAM *DAT_004e8084;

#define CHASE(v, tgt) \
    if ((v) < (tgt)) { \
        (v) += 1.0f; \
        if ((v) > (tgt)) (v) = (tgt); \
    } else { \
        (v) -= 1.0f; \
        if ((v) < (tgt)) (v) = (tgt); \
    } \
    if ((v) > 1.0f) (v) = 1.0f; \
    else if ((v) < 0.0f) (v) = 0.0f;

void classCAMERA_CTRL::free_move(void)
{
    classPLAYER * pPl;
    ACT_ATR_PARAM * pAhp;
    unsigned char ctrl_type;
    unsigned char ctrl_type_def;
    int hit_result;
    float prj_d;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    ctrl_type_def = get_normal_cam_type(DAT_004be2e8);
    if (pPl == 0) return;
    if (mPl_camera_ctrl_flag & 0x10) {
        if ((mDir_tgt[0] - mDir[0]) * (mDir_tgt[0] - mDir[0]) + (mDir_tgt[1] - mDir[1]) * (mDir_tgt[1] - mDir[1]) + (mDir_tgt[2] - mDir[2]) * (mDir_tgt[2] - mDir[2]) < 150.0f) {
            sceVu0CopyVector(mDir, mDir_tgt);
            prj_d = mHeight_tgt - mHeight;
            prj_d = (prj_d < 0.0f) ? -prj_d : prj_d;
            if (prj_d < 150.0f) mHeight = mHeight_tgt;
        }
    }
    if (mStatus_flg & 8) {
        if (mStatus_flg & 0x10) mStatus_flg &= ~0x10;
        else mStatus_flg &= ~4;
    }
    pAhp = DAT_004e8084;
    if (mStatus_flg & 4) {
        ctrl_type = 1;
    } else if (mPl_camera_ctrl_flag & 0x8000) {
        mPl_camera_ctrl_flag &= ~0x8000;
        ctrl_type = 15;
        sceVu0CopyVector(m90, pPl->mPos);
        m90[1] += mHeight;
        sceVu0CopyVector(ma0, m80);
    } else if ((mPl_camera_ctrl_flag & 4) && ctrl_type_def != 5) {
        if (pAhp != 0 && pAhp->mType == 1 && pAhp->mMode == 1 && pPl->mp584 != 0) {
            ctrl_type = 2;
            sceVu0CopyVector(m90, pAhp->mPos);
            mAux_dir_x = pAhp->mDir_x;
            mAux_dir_y = pAhp->mDir_y;
            mAux_dist = 400.0f;
        } else {
            ctrl_type = 3;
        }
    } else if (get_normal_cam_type(DAT_004be2e8) == 7) {
        ctrl_type = 7;
    } else if (mPl_camera_ctrl_flag & 0x40) {
        ctrl_type = 12;
        sceVu0CopyVector(m90, pPl->mPos);
        m90[1] += mHeight;
        mAux_dist = -20.0f;
        mAux_dir_x = 0;
        mAux_dir_y = pPl->mDir_y;
    } else if (mPl_camera_ctrl_flag & 0x4000) {
        mPl_camera_ctrl_flag &= ~0x4000;
        switch (mAux_type) {
        case 0: ctrl_type = 19; break;
        case 1: ctrl_type = 21; break;
        case 2: ctrl_type = 22; break;
        case 3: ctrl_type = 23; break;
        case 4: ctrl_type = 24; break;
        case 5: ctrl_type = 25; break;
        case 6: ctrl_type = 26; break;
        default: ctrl_type = 6; break;
        }
    } else if (pPl != 0 && (pPl->mFlag & 0x20000)) {
        ctrl_type = 13;
    } else if (mPl_camera_ctrl_flag & 0x2000) {
        ctrl_type = 10;
    } else if (pPl != 0 && (pPl->mFlag & 0x4000000000000)) {
        ctrl_type = 27;
    } else if (pPl != 0 && (pPl->mFlag & 0x10000000000000)) {
        ctrl_type = 14;
    } else {
        if (pAhp != 0) {
            switch (pAhp->mType) {
            case 4:
                switch (pAhp->mMode) {
                case 0:
                    ctrl_type = ctrl_type_def;
                    break;
                case 1:
                    CHASE(mRate, 0.9f);
                    ctrl_type = 1;
                    sceVu0CopyVector(m90, pAhp->mPos);
                    mAux_dir_x = pAhp->mDir_x;
                    mAux_dir_y = pAhp->mDir_y;
                    break;
                case 2:
                    CHASE(mRate, 0.0f);
                    ctrl_type = 1;
                    sceVu0CopyVector(m90, pAhp->mPos);
                    mAux_dir_x = pAhp->mDir_x;
                    mAux_dir_y = pAhp->mDir_y;
                    break;
                case 3:
                    move_type06(mDir, pAhp->mDir_x, (pAhp->mDir_y + 0x800) & 0xfff);
                    break;
                }
                goto set_type;
            case 2:
                if (pAhp->mFlag & 4) {
                    if (pAhp->mFlag & 8) {
                        move_type06(mDir, pAhp->mDir_x, (pAhp->mDir_y + 0x800) & 0xfff);
                    } else {
                        CHASE(mRate, 0.5f);
                        ctrl_type = 1;
                        sceVu0CopyVector(m90, pAhp->mPos);
                        mAux_dir_x = pAhp->mDir_x;
                        mAux_dir_y = pAhp->mDir_y;
                    }
                    goto set_type;
                }
                break;
            }
        }
        if (mPl_camera_ctrl_flag & 0x80) {
            if (mPl_camera_ctrl_flag & 0x300) ctrl_type = 9;
            else ctrl_type = 8;
        } else if (pPl->mFlag & 0x4020) {
            ctrl_type = 11;
        } else {
            ctrl_type = ctrl_type_def;
        }
    }
set_type:
    mCtrl_type_old = mCtrl_type;
    mCtrl_type = ctrl_type;
    if (mCtrl_type != mCtrl_type_old) {
        mCtrl_rno0 = 0;
        mCtrl_rno1 = 0;
    }
    prj_d = 0.05f * (mFov_max - mFov);
    if (prj_d < 10.0f) prj_d = 10.0f;
    if (mPl_camera_ctrl_flag & 0x400) {
        if (mPl_camera_ctrl_flag & 0x800) {
            mFov = mFov_min;
        } else {
            mFov += prj_d;
            if (mFov > mFov_max) mFov = mFov_max;
        }
    } else if (mPl_camera_ctrl_flag & 0x800) {
        mFov -= prj_d;
        if (mFov < mFov_min) mFov = mFov_min;
    }
    mpCamera->mFov = mFov;
    if (mPad_delay_timer == 0) mPad_delay_start_y = mCam_target_dir_y;
    switch (mCtrl_type) {
    case 7: move_type0b(pPl); break;
    case 6: move_type07(pPl); break;
    case 1: move_type01(m90, mAux_dir_x, mAux_dir_y, 1); break;
    case 2: move_type02(m90, mAux_dir_x, mAux_dir_y, mAux_dist); goto cam_set;
    case 3:
        sceVu0CopyVector(m90, m70);
        move_type03(m90, pPl->m770, -mCam_target_dir_y, 30.0f);
        break;
    case 5: move_type05(pPl); break;
    case 8: move_type15(pPl->mPos, 250.0f, 0.1f); break;
    case 9: move_type15(pPl->mPos, 150.0f, 0.1f); break;
    case 11: move_type15(pPl->mPos, 300.0f, 1.0f); break;
    case 12: move_type14(pPl); goto cam_set;
    case 10: move_type16(pPl); break;
    case 13: move_type20(pPl); break;
    case 14: move_type18(pPl->mPos, pPl->mDir_y); break;
    case 19: move_type08(m90, m80, m13c, m138, mAux_dir_x, mAux_dir_y, mAux_ex_flag); break;
    case 15: move_type19(m90, ma0); break;
    case 21: move_type1b(pPl); break;
    case 23: move_type1d(pPl); break;
    case 22: move_type07(pPl); break;
    case 25: move_type07(pPl); break;
    case 24: move_type1e(pPl); break;
    case 26: move_type1f(pPl); break;
    case 27: move_type21(pPl); break;
    }
    sceVu0CopyVector(mCam_pos, mpCamera->mPos);
    if (mStatus_flg & 2) {
        mStatus_flg &= ~2;
    } else {
        sceVu0SubVector(mCam_pos, mCam_pos, mCam_tgt);
        sceVu0ScaleVector(mCam_pos, mCam_pos, mRate);
        sceVu0AddVector(mCam_pos, mCam_pos, mCam_tgt);
    }
    sceVu0CopyVector(mpCamera->mPos, mCam_pos);
    sceVu0CopyVector(mpCamera->mTgt, mDir);
cam_set:
    mpCamera->set(1);
}

#endif

#endif
