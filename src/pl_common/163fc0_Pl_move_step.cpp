// Recovered from pl_common.cpp: Pl_move_step at 0x163fc0, 728 bytes.
// big10 clean C

#ifndef RECOVERED_PL_MOVE_STEP_CPP
#define RECOVERED_PL_MOVE_STEP_CPP

// Pl_move_step  0x163fc0  (728 bytes)
// from pl_common.cpp.  Step of the player: starts the two step motions
// blended by the angle between the facing and the stick, then steers the
// step until the motion ends.

class classMOTION_SPLINE;
class classCHARACTER;

class classMOTION_BASE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);   // vtable +0xc
    virtual void set(unsigned int, unsigned int);    // vtable +0x10
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    union {
        unsigned int mRno;
        unsigned char mRno0;
        unsigned char mRno_b[4];    // [2] = mRno2 (+0x16)
    };
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0xb0 - 0x28];
    short mDir_x;                  // +0xb0
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    void * mpMtx;                  // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_BASE * mpMotion;   // +0x21c
    unsigned char _pad_220[0x4ca - 0x220];
    signed char mCarry_flag;       // +0x4ca
    unsigned char _pad_4cb[0x6b8 - 0x4cb];
    float mStick_rad;              // +0x6b8
    short mStick_dir;              // +0x6bc
    unsigned char _pad_6be[0x778 - 0x6be];
    int m778;                      // +0x778
    unsigned char _pad_77c[0x7b4 - 0x77c];
    short m7b4;                    // +0x7b4
    short m7b6;                    // +0x7b6
};

extern unsigned int DAT_005233a4;

extern "C" void Pl_move_step_dir_adjust_move(classPLAYER *);
extern "C" int com_wep_ex_motion_calc(classPLAYER *, int);
extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" void com_motion_rate_set(classPLAYER *, float, unsigned int);

#define RNO2(p) ((p)->mRno_b[2])

unsigned int Pl_move_step(classPLAYER * pPl)
{
    unsigned int ret_flag = 0;
    unsigned int d0;
    unsigned int motion0;
    unsigned int motion1;
    float rate0;

    DAT_005233a4 = 1;
    switch (RNO2(pPl)) {
    case 0:
        d0 = ((pPl->mDir_y - pPl->mStick_dir) & 0xfff) >> 10;
        pPl->m7b6 = (short)(int)(651.8986f * pPl->mStick_rad) & 0xfff;
        switch (d0) {
        case 0:
            motion0 = 5;
            motion1 = 8;
            rate0 = (float)((pPl->mDir_y - pPl->mStick_dir) & 0xfff) / 1024.0f;
            break;
        case 1:
            motion0 = 6;
            motion1 = 8;
            rate0 = (float)(2048 - ((pPl->mDir_y - pPl->mStick_dir) & 0xfff)) / 1024.0f;
            break;
        case 2:
            motion0 = 6;
            motion1 = 7;
            rate0 = (float)(((pPl->mDir_y - pPl->mStick_dir) & 0xfff) - 2048) / 1024.0f;
            break;
        case 3:
            motion0 = 5;
            motion1 = 7;
            rate0 = (float)(4096 - ((pPl->mDir_y - pPl->mStick_dir) & 0xfff)) / 1024.0f;
            break;
        }
        pPl->m778 = 0;
        com_wep_ex_motion_set(pPl, com_wep_ex_motion_calc(pPl, 1), 0);
        pPl->mpMotion->set(motion0 | 0x500, 64);
        pPl->mpMotion->set(motion1 | 0x500, 1026);
        com_motion_rate_set(pPl, rate0, 2);
        RNO2(pPl)++;
    case 1:
        RNO2(pPl)++;
    case 2:
        Pl_move_step_dir_adjust_move(pPl);
        pPl->mpMotion->end_check(2);
        if (pPl->mpMotion->end_check(0)) {
            pPl->mRno = pPl->mRno0 + 0x1d00;
            ret_flag = 1;
            pPl->m7b4 = 1;
        }
        break;
    }
    pPl->mCondition |= 0x4002010;
    return ret_flag;
}

#endif
