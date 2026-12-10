// Recovered from em22.cpp: em22_camera_ctrl at 0x357f90, 696 bytes.
// em22_camera_ctrl

#ifndef RECOVERED_EM22_CAMERA_CTRL_CPP
#define RECOVERED_EM22_CAMERA_CTRL_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCAMERA_CTRL;

struct EM22_CAMERA_PARAM {
    short dir_x;                   // +0x00
    short dir_y;                   // +0x02
    float dist;                    // +0x04
    float pos[3];                  // +0x08
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
};

// Sine table of 4096 steps.
extern float DAT_004232f0[4096];
extern classADJ_SCR_MAN DAT_004c8a60;
extern classCAMERA_CTRL DAT_00523230;

extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int aux_control_move(classCAMERA_CTRL *, float *, short, short, float, unsigned char);

static inline float SIN(int a) { return DAT_004232f0[a & 0xfff]; }
static inline float COS(int a) { return DAT_004232f0[(a + 1024) & 0xfff]; }

unsigned char em22_camera_ctrl(classCHARACTER * pCom, unsigned short cut_no, float rate)
{
    EM22_CAMERA_PARAM camera_param_tbl[6] = {
        {-512, 1280, 280.0f, {0.0f, 70.0f, 60.0f}},
        {80, 3072, 260.0f, {0.0f, 100.0f, 60.0f}},
        {256, -1792, 220.0f, {0.0f, 100.0f, 0.0f}},
        {3768, 512, 400.0f, {0.0f, 100.0f, 0.0f}},
        {80, 0, 260.0f, {0.0f, 100.0f, 0.0f}},
        {80, 336, 350.0f, {0.0f, 150.0f, 230.0f}},
    };
    sceVu0FVECTOR pos;
    sceVu0FVECTOR pos_t;
    sceVu0FMATRIX mat;
    short dir_x;
    short dir_y;
    float dist;
    bool result = false;
    int i;

    for (i = 0; i < 16; i++) {
        if ((cut_no >> i) & 1) {
            dir_x = camera_param_tbl[i].dir_x;
            dir_y = pCom->mDir_y + camera_param_tbl[i].dir_y;
            sceVu0CopyVector(pos_t, pCom->mPos);
            pos[0] = camera_param_tbl[i].pos[0];
            pos[1] = camera_param_tbl[i].pos[1];
            pos[2] = camera_param_tbl[i].pos[2];
            pos[3] = 1.0f;
            Vu0_make_matrix_Y(mat, pCom->mDir_y);
            sceVu0ApplyMatrix(pos, mat, pos);
            Vu0CopyVectorMove(pos_t, pCom->mPos);
            sceVu0AddVector(pos_t, pos_t, pos);
            dist = camera_param_tbl[i].dist;
            pos[0] = pos_t[0] - dist * SIN(dir_y) * COS(dir_x);
            pos[2] = pos_t[2] - dist * COS(dir_y) * COS(dir_x);
            pos[1] = pos_t[1] - dist * SIN(dir_x);
            pos[3] = 1.0f;
            if (!Adj_scr_line_check(&DAT_004c8a60, 3, pos_t, pos, 0, 0)) {
                aux_control_move(&DAT_00523230, pos, dir_x, (dir_y + 2048) & 0xfff, rate, 0);
                i = 16;
                result = true;
            }
        }
    }
    return result;
}

#endif
