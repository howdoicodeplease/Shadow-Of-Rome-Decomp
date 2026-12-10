// Recovered from ctrl38.cpp: ctrl38_move at 0x3f7500, 324 bytes.
// small thread: ctrl38_move

#ifndef RECOVERED_CTRL38_MOVE_CPP
#define RECOVERED_CTRL38_MOVE_CPP

// ctrl38_move  0x3f7500  (324 bytes)  from ctrl38.cpp
// On its first frame, a type 0/1 controller registers its box as screen
// collision, suspends the route area inside it, and pushes characters out.

#include "include/vu0.h"

class classWORK_CORE;
struct ADJ_SCR_PRIM_HANDLE;

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pWork, ADJ_SCR_PRIM_HANDLE *pHandle, float *pos,
                                 int rot_y, float *rad0, float *rad1, int a, int b);
};

class classWORLD_ROUTE {
public:
    int area_rect_suspend_set(int a, int b, float *pos, int rot_y, float *rad0, float *rad1);
};

class classCTRL {
public:
    unsigned char _pad_0[4];
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[0x15 - 5];
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x3a4 - 0x16];
    void *mpFree;                   // +0x3a4
};

extern sceVu0FVECTOR DAT_00494430[2];
extern sceVu0FVECTOR DAT_00494450[2];
extern short DAT_004b1a70[2] __attribute__((section(".sdata")));
extern classADJ_SCR_MAN DAT_004c8a60;
extern classWORLD_ROUTE DAT_00526f50;

int Cube_exclude_char_check(float *pos, int rot_y, float *rad0, float *rad1, int flag);

void ctrl38_move(classCTRL *pCtrl)
{
    unsigned char kind;
    ADJ_SCR_PRIM_HANDLE *pScr_atr_handle;
    sceVu0FVECTOR rad0;
    sceVu0FVECTOR rad1;

    kind = pCtrl->mKind;
    switch (pCtrl->mRno1) {
    case 0:
        pCtrl->mRno1++;
        if (kind < 2) {
            pScr_atr_handle = (ADJ_SCR_PRIM_HANDLE *)pCtrl->mpFree;
            rad0[0] = -DAT_00494450[kind][0];
            rad0[1] = -DAT_00494450[kind][1];
            rad0[2] = -DAT_00494450[kind][2];
            rad0[3] = 1.0f;
            rad1[0] = DAT_00494450[kind][0];
            rad1[1] = DAT_00494450[kind][1];
            rad1[2] = DAT_00494450[kind][2];
            rad1[3] = 1.0f;
            DAT_004c8a60.add_cube_model(0, pScr_atr_handle, DAT_00494430[kind], DAT_004b1a70[kind], rad0, rad1, 0, 0);
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_00494430[kind], DAT_004b1a70[kind], rad0, rad1);
            Cube_exclude_char_check(DAT_00494430[kind], DAT_004b1a70[kind], rad0, rad1, 4);
        }
        break;
    case 1:
        break;
    }
}

#endif
