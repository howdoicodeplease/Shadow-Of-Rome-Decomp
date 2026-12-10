// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// Unit state: the retail c_camera_ctrl.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// Draft for classCAMERA_CTRL::move_type06 at 0x266800, 1260 bytes.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classSND_ATR;

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;             // +0x0
    unsigned char _pad_10[0x10];
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
    unsigned char _pad_24[0x14];
    float mDist;                    // +0x38
};

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x638];
    classPLAYER * mpLockon;         // +0x6d8
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    CAMERA_WORK * mpCam;            // +0x8
    unsigned char _pad_c[2];
    unsigned char mPad_anarog_lock; // +0xe
    unsigned char _pad_f[0xb5];
    float mC4;                      // +0xc4
    unsigned char _pad_c8[4];
    short mDir_x_old;               // +0xcc
    unsigned char _pad_ce[6];
    float mDir_x_ofs;               // +0xd4
    unsigned char _pad_d8[8];
    unsigned int mPad_key_on;       // +0xe0
    unsigned int mPad_key_trg;      // +0xe4
    short mCenter_cam_timer;        // +0xe8
    short mCenter_cam_dir_y;        // +0xea
    unsigned char _pad_ec[8];
    short mCam_analog_rx;           // +0xf4
    short mCam_analog_ry;           // +0xf6
    unsigned char _pad_f8[0x3c];
    float mHeight;                  // +0x134
    unsigned char _pad_138[8];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR mLook;            // +0x150
    unsigned char _pad_160[0x10];
    short mCam_target_dir_y;        // +0x170
    unsigned char _pad_172[2];
    unsigned int mPl_camera_ctrl_flag; // +0x174
    unsigned char _pad_178[0xb];
    unsigned char mAdmin;           // +0x183

    int move_type06(float * pos, unsigned short dir_x, unsigned short dir_y);
};

extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00551411;
extern unsigned short DAT_004be2e8;
extern float DAT_004232f0[];
extern float DAT_00459380[];
extern float DAT_00459370[];
extern short DAT_004b0d88[] __attribute__((section(".sdata")));
extern short DAT_004b1cbc __attribute__((section(".sdata")));
extern classSND_ATR DAT_004b1f54 __attribute__((section(".sdata")));
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN *Adjline;

extern "C" float sqrtf(float);
extern "C" float FUN_0011f840(float, float);
extern "C" float FUN_0011f828(float);
extern "C" float FUN_0011f410(float);
extern "C" int Dir_diff_get(int, int);
extern "C" int Adj_scr_floor_height_check(classADJ_SCR_MAN *, float *, float *, float *);
extern "C" int get_sndatr_id(classSND_ATR *, void *, float *, float);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
class classWORK_MAN;
extern classWORK_MAN DAT_004e69e0;
extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int hide_check(classCAMERA_CTRL *, float *, unsigned char, unsigned int);

static inline void cam_rate_move(classCAMERA_CTRL * pCc, float rate, float spd)
{
    if (pCc->mAux_rate < rate) {
        pCc->mAux_rate += spd;
        if (pCc->mAux_rate > rate) {
            pCc->mAux_rate = rate;
        }
    } else {
        pCc->mAux_rate -= spd;
        if (pCc->mAux_rate < rate) {
            pCc->mAux_rate = rate;
        }
    }
    if (pCc->mAux_rate > 1.0f) {
        pCc->mAux_rate = 1.0f;
    } else if (pCc->mAux_rate < 0.0f) {
        pCc->mAux_rate = 0.0f;
    }
}

static inline float Sin(short a)
{
    return DAT_004232f0[a & 0xfff];
}

static inline float Cos(short a)
{
    return DAT_004232f0[(a + 0x400) & 0xfff];
}

static inline int dir_x_base(classCAMERA_CTRL * pCc)
{
    return pCc->mAdmin == 1 ? -50 : -140;
}

static inline short dir_chg_lim(short e, short lim)
{
    short r;
    if (e < 2048) {
        r = e / 8;
        if (r > lim) {
            r = lim;
        }
    } else {
        r = -((4096 - e) / 8);
        if (r < -lim) {
            r = -lim;
        }
    }
    return r;
}

static inline float cam_dist_get(classCAMERA_CTRL * pCc, int dir, float up, float down, float now)
{
    float dist;
    short dir_x;
    float base = pCc->mAdmin == 1 ? 540.0f : 560.0f;

    dir_x = dir;
    dir_x &= 0xfff;
    if (dir_x > 2047) {
        dir_x -= 4096;
    }
    if (dir_x > dir_x_base(pCc)) {
        if (dir_x > dir_x_base(pCc) + 340) {
            dir_x = dir_x_base(pCc) + 340;
        }
        dist = base + up * (float)(dir_x_base(pCc) - dir_x) / (float)(dir_x_base(pCc) - 340);
    } else {
        if (dir_x < dir_x_base(pCc) - 640) {
            dir_x = dir_x_base(pCc) - 640;
        }
        dist = base + down * (float)(dir_x_base(pCc) - dir_x) / (float)(dir_x_base(pCc) + 640);
    }
    return dist - now;
}

static inline void cam_pos_set(float *dst, float *src, int dy, short dx, float dist)
{
    dst[0] = src[0] + -1.0f * dist * Sin(dy) * Cos(dx);
    dst[2] = src[2] + -1.0f * dist * Cos(dy) * Cos(dx);
    dst[1] = src[1] + -1.0f * dist * Sin(dx);
    dst[3] = 1.0f;
}

int classCAMERA_CTRL::move_type06(float * pos, unsigned short dir_x, unsigned short dir_y)
{
    classPLAYER * pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    unsigned short dir_y_rev;
    int hit_result;

    dir_y_rev = (mpCam->mDir_y + 2048) & 0xfff;
    dir_y_rev += dir_chg_lim((short)(dir_y - dir_y_rev) & 0xfff, 64);
    mpCam->mDir_y = (dir_y_rev + 2048) & 0xfff;
    mpCam->mDir_x += dir_chg_lim((short)(dir_x - mpCam->mDir_x) & 0xfff, 64);
    mpCam->mDist += 0.1 * cam_dist_get(this, mpCam->mDir_x, -440.0f, -240.0f, mpCam->mDist);
    if (pPl->mCondition & 0x40000000) {
        hit_result = hide_check(this, mLook, 5, 263);
    } else {
        hit_result = hide_check(this, mLook, 4, 263);
    }
    mpCam->mPos[0] = mLook[0] + -1.0f * mpCam->mDist * Sin(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[2] = mLook[2] + -1.0f * mpCam->mDist * Cos(dir_y_rev) * Cos(mpCam->mDir_x);
    mpCam->mPos[1] = mLook[1] + -1.0f * mpCam->mDist * Sin(mpCam->mDir_x);
    mpCam->mPos[3] = 1.0f;
    return hit_result;
}
