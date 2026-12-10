// Recovered from c_camera_ctrl.cpp: get_des at 0x268ff0, 440 bytes.

// Recovered from c_camera_ctrl.cpp: classCAMERA_CTRL_DATA::get_des at 0x268ff0, 440 bytes.
// Computes a camera target point for an edge path, by the target mode that
// type selects: 0 interpolates between edge points e_no and e_no + 1 by t,
// 1 takes the first edge point, and 2 follows the player at chase_ofs above
// their tracked joint height.
//
// The manifest names this function without C++ mangling, and the registers
// show one more argument (a2, unused) than DWARF records, so it is written
// as a C function with the object pointer explicit.

#ifndef RECOVERED_GET_DES_CPP
#define RECOVERED_GET_DES_CPP

#include "include/vu0.h"

struct CAMERA_AT_EDGE {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mPos;             // +0x30
};

struct PL_JNT_INFO {
    unsigned char _pad_0[0x34];
    float mHeight;                  // +0x34
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x30];
    PL_JNT_INFO *mpJnt_info;        // +0xd0
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int mode, float (*pPos)[4]);
};

class classCAMERA_CTRL_DATA;

extern unsigned char DAT_0045935b[];
extern classWORK_MAN DAT_004e69e0;

float Vu0_distance(float *v0, float *v1);

extern "C" void get_des(classCAMERA_CTRL_DATA *pData, CAMERA_AT_EDGE *pEdge, int unused, int e_no,
                        float t, float *pDes, int type, int chase_ofs)
{
    sceVu0FVECTOR pl_pos;
    classPLAYER *pPl;

    switch (DAT_0045935b[type]) {
    case 0:
        if (Vu0_distance(pEdge[e_no + 1].mPos, pEdge[e_no].mPos) == 0.0f) {
            sceVu0CopyVector(pDes, pEdge[e_no].mPos);
        } else {
            sceVu0InterVector(pDes, pEdge[e_no + 1].mPos, pEdge[e_no].mPos, t);
        }
        pDes[3] = 1.0f;
        break;
    case 1:
        sceVu0CopyVector(pDes, pEdge[0].mPos);
        break;
    case 2:
        pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
        if (pPl != 0) {
            sceVu0CopyVector(pl_pos, pPl->mPos);
        } else {
            pl_pos[0] = 0.0f;
            pl_pos[1] = 0.0f;
            pl_pos[3] = 1.0f;
            pl_pos[2] = 0.0f;
        }
        pDes[0] = pl_pos[0];
        pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
        pDes[1] = (float)chase_ofs + (pl_pos[1] + pPl->mpJnt_info->mHeight);
        pDes[2] = pl_pos[2];
        pDes[3] = 1.0f;
        break;
    }
}

#endif
