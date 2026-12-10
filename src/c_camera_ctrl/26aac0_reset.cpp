// Recovered from c_camera_ctrl.cpp: reset at 0x26aac0, 1564 bytes.

#ifndef RECOVERED_RESET_CPP
#define RECOVERED_RESET_CPP

// reset at 0x26aac0, 1564 bytes.

#ifndef RECOVERED_CAMERA_CTRL_RESET_CPP
#define RECOVERED_CAMERA_CTRL_RESET_CPP

#include "include/vu0.h"

class classCAMERA {
public:
    sceVu0FVECTOR mPos;             // +0x0
    sceVu0FVECTOR mTgt;             // +0x10
    short mDir_x;                   // +0x20
    short mDir_y;                   // +0x22
    short mDir_z;                   // +0x24
    unsigned char _pad_26[0x12];
    float mDis;                     // +0x38
    float mFov;                     // +0x3c

    void reset(void);
};

struct PL_JNT {
    unsigned char _pad_0[0x34];
    float mPos_y;                   // +0x34
};

class classPLAYER {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x40];
    PL_JNT *mpJnt;                  // +0xe0
    unsigned char _pad_e4[0x2ac];
    sceVu0FVECTOR mCam_pos;         // +0x390
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, void *);
};

class classCAMERA_CTRL {
public:
    unsigned char _pad_0[8];
    classCAMERA *mpCam;             // +0x8
    unsigned char mC;               // +0xc
    unsigned char _pad_d;
    unsigned char mE;               // +0xe
    unsigned char _pad_f[0x41];
    sceVu0FVECTOR m50;              // +0x50
    unsigned char _pad_60[0x30];
    sceVu0FVECTOR m90;              // +0x90
    unsigned char _pad_a0[0x10];
    float mB0;                      // +0xb0
    unsigned char _pad_b4[8];
    float mBC;                      // +0xbc
    float mC0;                      // +0xc0
    float mC4;                      // +0xc4
    unsigned char _pad_c8[4];
    short mCC;                      // +0xcc
    unsigned char _pad_ce[2];
    short mD0;                      // +0xd0
    short mD2;                      // +0xd2
    float mD4;                      // +0xd4
    short mD8;                      // +0xd8
    short mDA;                      // +0xda
    short mDC;                      // +0xdc
    unsigned char _pad_de[2];
    int mE0;                        // +0xe0
    int mE4;                        // +0xe4
    short mE8;                      // +0xe8
    unsigned char _pad_ea[2];
    short mEC;                      // +0xec
    short mEE;                      // +0xee
    short mF0;                      // +0xf0
    short mF2;                      // +0xf2
    short mF4;                      // +0xf4
    short mF6;                      // +0xf6
    short mF8;                      // +0xf8
    short mFA;                      // +0xfa
    unsigned char _pad_fc[0x2c];
    int m128;                       // +0x128
    int m12c;                       // +0x12c
    int m130;                       // +0x130
    float m134;                     // +0x134
    unsigned char _pad_138[8];
    float mAux_rate;                // +0x140
    unsigned char _pad_144[0xc];
    sceVu0FVECTOR m150;             // +0x150
    sceVu0FVECTOR m160;             // +0x160
    unsigned char _pad_170[4];
    int m174;                       // +0x174
    short m178;                     // +0x178
    short m17a;                     // +0x17a
    unsigned char _pad_17c[2];
    unsigned char m17e;             // +0x17e
    unsigned char m17f;             // +0x17f
    unsigned char m180;             // +0x180
    unsigned char m181;             // +0x181
    unsigned char m182;             // +0x182
    unsigned char m183;             // +0x183

    void reset(void);
};

extern classWORK_MAN DAT_004e69e0;
extern sceVu0FVECTOR DAT_004ea110;
extern unsigned short DAT_004be338;
extern unsigned short DAT_004ea100;
extern unsigned short DAT_004ea102;
extern float DAT_004232f0[];

static inline int cam_mode_get(void)
{
    return (DAT_004be338 >> 4) & 0xf;
}

static inline unsigned char cam_mode_check(void)
{
    unsigned char ret = 1;

    if (cam_mode_get() != 0 && cam_mode_get() != 3) {
        ret = 0;
    }
    return ret;
}

static inline unsigned char cam_type_get(void)
{
    int type;

    if (cam_mode_check()) {
        return 0;
    }
    if (cam_mode_get() == 1) {
        type = 1;
    } else {
        type = 2;
    }
    return type;
}

static inline void cam_rate_move(classCAMERA_CTRL * pCc, float rate)
{
    if (pCc->mAux_rate < rate) {
        pCc->mAux_rate += 1.0f;
        if (pCc->mAux_rate > rate) {
            pCc->mAux_rate = rate;
        }
    } else {
        pCc->mAux_rate -= 1.0f;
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

static inline float SinS(short a)
{
    return DAT_004232f0[a & 0xfff];
}

static inline float CosS(short a)
{
    return DAT_004232f0[(a + 0x400) & 0xfff];
}

static inline void cam_pos_set(classCAMERA_CTRL *pCc)
{
    pCc->mpCam->mPos[0] = pCc->m150[0] + -1.0f * pCc->mpCam->mDis * SinS((short)pCc->mpCam->mDir_y) * CosS((short)pCc->mpCam->mDir_x);
    pCc->mpCam->mPos[2] = pCc->m150[2] + -1.0f * pCc->mpCam->mDis * CosS((short)pCc->mpCam->mDir_y) * CosS((short)pCc->mpCam->mDir_x);
    pCc->mpCam->mPos[1] = pCc->m150[1] + -1.0f * pCc->mpCam->mDis * SinS((short)pCc->mpCam->mDir_x);
    pCc->mpCam->mPos[3] = 1.0f;
}

static inline void cam_start(classCAMERA_CTRL *pCc, unsigned char no, unsigned char flag)
{
    pCc->m150[1] = pCc->m150[1] + pCc->mC4;
    sceVu0CopyVector(pCc->m160, pCc->m150);
    sceVu0CopyVector(pCc->mpCam->mTgt, pCc->m150);
    sceVu0CopyVector(pCc->m50, pCc->mpCam->mTgt);
    sceVu0CopyVector(pCc->m90, pCc->m150);
    cam_pos_set(pCc);
    pCc->mAux_rate = 0.0f;
    pCc->mD8 = 0;
    pCc->mDA = 0;
    pCc->mDC = 0;
    pCc->mE4 = 0;
    pCc->mE0 = 0;
    pCc->mE8 = 0;
    pCc->mEC = pCc->mEE = pCc->mE = 0;
    pCc->mF0 = pCc->mF2 = 0;
    pCc->mF4 = pCc->mF6 = 0;
    pCc->mF8 = pCc->mFA = 0;
    pCc->m174 = 0;
    pCc->m180 = pCc->m181 = 0;
    pCc->m17e = 0;
    pCc->m17f = 0;
    pCc->m178 = 0;
    pCc->m17a = 0;
    pCc->m134 = 160.0f;
    pCc->m182 = 0;
}

void classCAMERA_CTRL::reset(void)
{
    classPLAYER * pPl;
    float dis;

    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (pPl) {
        m183 = cam_type_get();
    } else {
        m183 = 0;
    }
    m128 = 0;
    m12c = 0;
    m130 = 0;
    mpCam->reset();
    mC = 0;
    cam_rate_move(this, 1.0f);
    mB0 = DAT_004ea102;
    mpCam->mFov = mB0;
    mBC = DAT_004ea102;
    mC0 = 1200.0f;
    mD4 = (m183 == 1) ? -50 : -140;
    mpCam->mDir_x = mCC = mD4;
    mpCam->mDir_y = (DAT_004ea100 - 2048) & 0xfff;
    mpCam->mDir_z = 0;
    if (m183 == 1) {
        dis = 540.0f;
    } else {
        dis = 560.0f;
    }
    mpCam->mDis = dis;
    mD2 = 0;
    mD0 = 0;
    mC4 = (m183 == 1) ? 50.0f + (DAT_004e69e0.get_pl_work_adr(0, 0)->mpJnt->mPos_y - DAT_004e69e0.get_pl_work_adr(0, 0)->mPos[1])
                      : 50.0f + (DAT_004e69e0.get_pl_work_adr(0, 0)->mpJnt->mPos_y - DAT_004e69e0.get_pl_work_adr(0, 0)->mPos[1]);
    if (pPl) {
        sceVu0CopyVector(m150, pPl->mCam_pos);
    } else {
        sceVu0CopyVector(m150, DAT_004ea110);
    }
    cam_start(this, 0, 0);
    m182 |= 2;
}

#endif

#endif
