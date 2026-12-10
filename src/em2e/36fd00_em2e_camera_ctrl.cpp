// Recovered from em2e.cpp: em2e_camera_ctrl at 0x36fd00, 680 bytes.
// Fable clean C

#ifndef RECOVERED_EM2E_CAMERA_CTRL_CPP
#define RECOVERED_EM2E_CAMERA_CTRL_CPP

// Recovered from em2e.cpp: em2e_camera_ctrl at 0x36fd00, 680 bytes.
// Places the auxiliary camera for enemy 2e's cut scene. Each set bit of
// cut_no picks a camera setting (angles, distance and a look-at offset turned
// by the character's direction). The first setting whose camera position has
// a clear line to the look-at point is used: the camera moves there at the
// given rate and the function returns 1. Returns 0 when none is clear.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCAMERA_CTRL;

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;                   // +0xb2
};

struct EM2E_CAMERA_PARAM {
    short dir_x;
    short dir_y;
    float dist;
    float ofs[3];
};

extern float DAT_004232f0[4096];
extern classADJ_SCR_MAN DAT_004c8a60;
extern classCAMERA_CTRL DAT_00523230;

void Vu0_make_matrix_Y(float (*m)[4], short dir);
extern "C" void sceVu0ApplyMatrix(float *v0, float (*m)[4], float *v1);
extern "C" void sceVu0AddVector(float *v0, float *v1, float *v2);
int Adj_scr_line_check(classADJ_SCR_MAN *pMan, unsigned int mask, float *pos0, float *pos1, void *is_pos, void *is_norm);
extern "C" int aux_control_move(classCAMERA_CTRL *pCam, float *pos, short dir_x, short dir_y, float rate, unsigned char flag);

#define SIN(a) DAT_004232f0[(a) & 0xfff]
#define COS(a) DAT_004232f0[((a) + 1024) & 0xfff]

static inline float SINs(int a) { return DAT_004232f0[a & 0xfff]; }
static inline float COSs(int a) { return DAT_004232f0[(a + 1024) & 0xfff]; }
unsigned char em2e_camera_ctrl(classCHARACTER *pCom, unsigned short cut_no, float rate)
{
    EM2E_CAMERA_PARAM camera_param_tbl[2] = {
        {32, 1792, 300.0f, {0.0f, 100.0f, 0.0f}},
        {-112, 1872, 350.0f, {0.0f, 100.0f, 0.0f}},
    };
    sceVu0FVECTOR cam;
    sceVu0FVECTOR pos;
    sceVu0FMATRIX mat;
    short dir_x;
    short dir_y;
    unsigned char ret;
    float dist;
    int i;

    ret = 0;
    for (i = 0; i < 16; i++) {
        if ((cut_no >> i) & 1) {
            dir_x = camera_param_tbl[i].dir_x;
            dir_y = pCom->mDir_y + camera_param_tbl[i].dir_y;
            Vu0CopyVector(pos, pCom->mPos);
            cam[0] = camera_param_tbl[i].ofs[0];
            cam[1] = camera_param_tbl[i].ofs[1];
            cam[2] = camera_param_tbl[i].ofs[2];
            cam[3] = 1.0f;
            Vu0_make_matrix_Y(mat, pCom->mDir_y);
            sceVu0ApplyMatrix(cam, mat, cam);
            Vu0CopyVectorMove(pos, pCom->mPos);
            sceVu0AddVector(pos, pos, cam);
            dist = camera_param_tbl[i].dist;
            cam[0] = pos[0] - dist * SINs(dir_y) * COSs(dir_x);
            cam[2] = pos[2] - dist * COSs(dir_y) * COSs(dir_x);
            cam[1] = pos[1] - dist * SINs(dir_x);
            cam[3] = 1.0f;
            if (!Adj_scr_line_check(&DAT_004c8a60, 3, pos, cam, 0, 0)) {
                aux_control_move(&DAT_00523230, cam, dir_x, (dir_y + 2048) & 0xfff, rate, 0);
                i = 16;
                ret = 1;
            }
        }
    }
    return ret;
}

#endif
