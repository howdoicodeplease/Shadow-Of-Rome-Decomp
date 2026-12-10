// Recovered from c_event.cpp: ev_camera_d at 0x2a8aa0, 852 bytes.
// small clean C

// classEVENT::ev_camera_d at 0x2a8aa0, 852 bytes.

#ifndef RECOVERED_EV_CAMERA_D_CPP
#define RECOVERED_EV_CAMERA_D_CPP

#include "include/vu0.h"

class classCAMERA {
public:
    sceVu0FVECTOR mPos; // +0x0
    sceVu0FVECTOR mTarget; // +0x10
    unsigned char _pad_20[4];
    short mRoll; // +0x24
    unsigned char _pad_26[0x16];
    float mScr_dist; // +0x3c

    void set(unsigned short);
};

class classEVENT {
public:
    unsigned char _pad_0[0x28f];
    unsigned char mCut_no; // +0x28f
    unsigned char _pad_290[0xc];
    int m29c; // +0x29c
    unsigned char _pad_2a0[0x10];
    unsigned char *mpProc; // +0x2b0
    unsigned char _pad_2b4[0x108];
    int mCamera_frame_cnt; // +0x3bc

    int ev_camera_d(void);
};

extern classCAMERA DAT_004c8b40;
extern "C" float FUN_0011f798(float);

#define READ4(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define READ2(p) ((short)((p)[0] | ((p)[1] << 8)))

int classEVENT::ev_camera_d(void)
{
    float half;

    mCut_no++;
    mpProc++;
    m29c = 0;
    DAT_004c8b40.mPos[0] = READ4(mpProc);
    mpProc += 4;
    DAT_004c8b40.mPos[1] = READ4(mpProc);
    mpProc += 4;
    DAT_004c8b40.mPos[2] = READ4(mpProc);
    mpProc += 4;
    DAT_004c8b40.mPos[3] = 1.0f;
    DAT_004c8b40.mTarget[0] = READ4(mpProc);
    mpProc += 4;
    DAT_004c8b40.mTarget[1] = READ4(mpProc);
    mpProc += 4;
    DAT_004c8b40.mTarget[2] = READ4(mpProc);
    mpProc += 4;
    DAT_004c8b40.mTarget[3] = 1.0f;
    DAT_004c8b40.mRoll = (short)(4096.0f * READ2(mpProc) / 360.0f) & 0xfff;
    mpProc += 2;
    half = 0.5f * (unsigned int)*mpProc++;
    DAT_004c8b40.mScr_dist = 320.0f / FUN_0011f798(3.1415927f * half / 180.0f);
    mCamera_frame_cnt = READ2(mpProc);
    mpProc += 2;
    DAT_004c8b40.set(0);
    return 1;
}

#endif
