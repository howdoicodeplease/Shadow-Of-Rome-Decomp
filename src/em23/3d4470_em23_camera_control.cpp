// Recovered from em23.cpp: em23_camera_control at 0x3d4470, 556 bytes.
// em23_camera_control

#ifndef RECOVERED_EM23_CAMERA_CONTROL_CPP
#define RECOVERED_EM23_CAMERA_CONTROL_CPP

// Recovered from em23.cpp: em23_camera_control at 0x3d4470, 556 bytes.
// The camera for enemy 23's special scene. It first claims the camera
// mode. While the shared scene flag is on it starts the auxiliary camera
// and then each frame places it 50 up and 200 back from the player's
// joint 10, looking along the line from the enemy to that joint and kept
// in front of any scenery. When the player's condition bit 27 is set the
// scene ends. While the flag is off it ends the auxiliary camera once.

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classCAMERA_CTRL;
class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0xe0 - 0x28];
    float (*mpMtx)[4][4];          // +0xe0
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0xe0];
    float (*mpMtx)[4][4];          // +0xe0
};

struct EM23_SHARE {
    unsigned char _pad_0[0x2d];
    unsigned char mCamera_flag;    // +0x2d
    unsigned char mCamera_rno;     // +0x2e
};

extern EM23_SHARE * DAT_004b1fe4 __attribute__((section(".sdata")));
extern int DAT_004e69e0;
extern int DAT_00523230;
extern int DAT_004c8a60;
extern unsigned int DAT_005233a4;
extern unsigned char DAT_0052323f;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int aux_control_start(classCAMERA_CTRL *, float, unsigned char);
extern "C" int Dir_get_xy(float *, float *, short *, short *);
extern "C" void Vu0_make_matrix_XY(void *, short, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int aux_control_move(classCAMERA_CTRL *, float *, short, short, float, unsigned char);
extern "C" int aux_control_end(classCAMERA_CTRL *);

void em23_camera_control(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR vec;
    short dir_x;
    short dir_y;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    sceVu0FVECTOR ofs = {0.0f, 50.0f, 200.0f, 0.0f};
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_norm;
    sceVu0FMATRIX mat;

    if (!(DAT_005233a4 & 0x4000)) {
        DAT_005233a4 |= 0x4000;
        DAT_0052323f = 5;
    }
    if (DAT_004b1fe4->mCamera_flag) {
        switch (DAT_004b1fe4->mCamera_rno) {
        case 0:
            if (!aux_control_start((classCAMERA_CTRL *)&DAT_00523230, 0.1f, 0)) {
                return;
            }
            DAT_004b1fe4->mCamera_rno++;
        case 1:
            sceVu0CopyVector(pos, pPl->mpMtx[10][3]);
            Dir_get_xy(pos, pEm->mpMtx[0][3], &dir_x, &dir_y);
            dir_y = (dir_y + 2048) & 0xfff;
            Vu0_make_matrix_XY(mat, dir_x, dir_y);
            sceVu0ApplyMatrix(vec, mat, ofs);
            sceVu0AddVector(vec, pos, vec);
            if (Adj_scr_line_check((classADJ_SCR_MAN *)&DAT_004c8a60, 3, vec, pos, is_pos, is_norm) & 3) {
                sceVu0CopyVector(vec, is_pos);
            }
            aux_control_move((classCAMERA_CTRL *)&DAT_00523230, vec, dir_x, dir_y, 0.1f, 0);
            break;
        }
        if (pPl->mCondition & 0x8000000) {
            DAT_004b1fe4->mCamera_flag = 0;
            aux_control_end((classCAMERA_CTRL *)&DAT_00523230);
        }
    } else {
        switch (DAT_004b1fe4->mCamera_rno) {
        case 0:
            if (aux_control_end((classCAMERA_CTRL *)&DAT_00523230)) {
                DAT_004b1fe4->mCamera_rno++;
            }
        case 1:
            break;
        }
    }
}

#endif
