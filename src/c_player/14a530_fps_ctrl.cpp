// Recovered from c_player.cpp: fps_ctrl at 0x14a530, 976 bytes.

// 0x14a530, 976 bytes. classPLAYER::fps_ctrl: first-person (throw aim) camera control.
#ifndef RECOVERED_FPS_CTRL_CPP
#define RECOVERED_FPS_CTRL_CPP

#include "include/vu0.h"

class classCHARACTER;
class classOBJ_MODEL;
class classPAD;
class classWEAPON;

class classPLAYER {
public:
    unsigned char _pad_0[32];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[104];
    sceVu0FVECTOR mPos; // +0x90
    unsigned char _pad_a0[18];
    short mb2; // +0xb2
    unsigned char _pad_b4[588];
    float m300; // +0x300
    unsigned char _pad_304[456];
    signed char mArrow_flag; // +0x4cc
    unsigned char _pad_4cd[47];
    short mGuard_dir_x; // +0x4fc
    unsigned char _pad_4fe[14];
    short mDir_x_throw; // +0x50c
    unsigned char _pad_50e[10];
    classOBJ_MODEL *m518; // +0x518
    unsigned char _pad_51c[4];
    classWEAPON *m520; // +0x520
    unsigned char _pad_524[414];
    unsigned char mPad_no; // +0x6c2
    unsigned char _pad_6c3[21];
    classOBJ_MODEL *m6d8; // +0x6d8
    unsigned char _pad_6dc[148];
    short mThrow_camera_dir_x; // +0x770
    unsigned char _pad_772[122];
    unsigned int m7ec; // +0x7ec
    void fps_ctrl(void);
};

extern sceVu0FVECTOR DAT_005232a0 __attribute__((section(".data")));
extern unsigned int DAT_005233a4;
extern float DAT_005232e0;
extern float DAT_005232ec;
extern float DAT_005232f0;
extern signed char DAT_004e6e70;
extern unsigned char DAT_0055140d;
extern int DAT_004bc400 __attribute__((section(".data")));

extern "C" classOBJ_MODEL * weapon_throw_search(classCHARACTER *);
extern "C" int weapon_throw_dir_set(classCHARACTER *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" void analog_cross_get(classPAD *, int, int, short *, short *, short);
extern "C" int Dir_diff_get(int, int);
extern "C" int Dir_move(short *, short, short);

void classPLAYER::fps_ctrl(void)
{
    sceVu0FVECTOR pos_adj; // sp+0x40
    unsigned int cam_flag; // register 16
    short analog_x; // sp+0x5e
    short analog_y; // sp+0x5c
    short dir_diff_x; // register 2
    float project; // floating-register 20

    if (DAT_004e6e70 > 1) {
        m518 = m6d8;
        cam_flag = 0;
        mCondition |= 0x8000000;
    } else {
        cam_flag = 4;
        if (m7ec & 0x10000000) {
            cam_flag |= 0x400;
        } else if (m7ec & 0x20000000) {
            cam_flag |= 0x800;
        }
        m518 = weapon_throw_search((classCHARACTER *)this);
        mCondition |= 0x0800000008000000UL;
    }
    sceVu0CopyVector(pos_adj, mPos);
    if (!(mCondition & 0x80)) {
        pos_adj[1] += 0.95f * m300;
    } else {
        pos_adj[1] += 0.5f * m300;
    }
    sceVu0CopyVector(DAT_005232a0, pos_adj);
    DAT_005233a4 = cam_flag;
    if (!(mCondition & 0x4000000)) {
        if (mArrow_flag > 0 && DAT_004e6e70 > 1) {
            weapon_throw_dir_set((classCHARACTER *)this, m6d8, m520, 32);
        } else {
            {
                float far_z = DAT_005232f0;
                float near_z = DAT_005232ec;
                project = 1.0f - 0.5f * ((near_z - DAT_005232e0) / (near_z - far_z));
            }
            analog_cross_get((classPAD *)&DAT_004bc400, mPad_no, 1, &analog_x, &analog_y, 64);
            if (DAT_0055140d & 1) {
                analog_x = -analog_x;
            }
            if (DAT_0055140d & 2) {
                analog_y = -analog_y;
            }
            short dir = (mThrow_camera_dir_x - (short)(project * analog_y) / 4) & 0xfff;
            mThrow_camera_dir_x = dir;
            if (((dir + 640) & 0xfff) > 1024) {
                if (mThrow_camera_dir_x > 2048) {
                    mThrow_camera_dir_x = 3456;
                } else {
                    mThrow_camera_dir_x = 384;
                }
            }
            mb2 = (mb2 - (short)(project * analog_x) / 3) & 0xfff;
        }
    } else {
        dir_diff_x = (Dir_diff_get(mThrow_camera_dir_x, mGuard_dir_x) < 0
                          ? -Dir_diff_get(mThrow_camera_dir_x, mGuard_dir_x)
                          : Dir_diff_get(mThrow_camera_dir_x, mGuard_dir_x)) / 6;
        if (dir_diff_x > 32) {
            dir_diff_x = 32;
        }
        if (dir_diff_x < 2) {
            dir_diff_x = 2;
        }
        Dir_move(&mThrow_camera_dir_x, mGuard_dir_x, dir_diff_x);
    }
    if (!(mCondition & 0x40000000)) {
        mDir_x_throw = mThrow_camera_dir_x;
    }
}

#endif
