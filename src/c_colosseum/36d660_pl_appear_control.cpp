// Recovered from c_colosseum.cpp: pl_appear_control at 0x36d660, 300 bytes.
// pl_appear_control (static timer as sdata extern)

#ifndef RECOVERED_PL_APPEAR_CONTROL_CPP
#define RECOVERED_PL_APPEAR_CONTROL_CPP

// pl_appear_control at 0x36d660 (300 bytes, c_colosseum.cpp).

class classCHARACTER;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

class classPLAYER {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;       // +0x16
    unsigned char _pad_17[0x21c - 0x17];
    classMOTION_SPLINE * mpMotion; // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    signed char mMuteki_flag;  // +0x4cd
};

extern int DAT_004b1ea8 __attribute__((section(".sdata")));

extern "C" int com_wep_ex_motion_calc(classCHARACTER *, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);

int pl_appear_control(classPLAYER * pPl)
{
    switch (pPl->mRno2) {
    case 0:
        com_wep_ex_motion_set((classCHARACTER *)pPl, com_wep_ex_motion_calc((classCHARACTER *)pPl, 1), 0);
        pPl->mpMotion->motion_set(10241, 64);
        pPl->mRno2++;
        DAT_004b1ea8 = 120;
    case 1:
        pPl->mMuteki_flag = 1;
        if (DAT_004b1ea8-- < 0) {
            pPl->mpMotion->motion_set(5120, 64);
            pPl->mRno2++;
            DAT_004b1ea8 = 1800;
        }
        break;
    case 2:
        pPl->mMuteki_flag = 1;
        if (DAT_004b1ea8-- < 0) {
            pPl->mpMotion->motion_set(2608, 64);
            pPl->mRno2++;
        }
        break;
    case 3:
        pPl->mMuteki_flag = 1;
        break;
    }
    return 0;
}

#endif
