// Recovered from pl_common.cpp: Pl_move_burn_run at 0x164ca0, 300 bytes.
// Pl_move_burn_run

#ifndef RECOVERED_PL_MOVE_BURN_RUN_CPP
#define RECOVERED_PL_MOVE_BURN_RUN_CPP

// Pl_move_burn_run at 0x164ca0 (300 bytes, pl_common.cpp).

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
    unsigned char _pad_17[9];
    unsigned long mCondition;  // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[0xb2 - 0x38];
    short mDir;                // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion; // +0x21c
    unsigned char _pad_220[0x5d8 - 0x220];
    unsigned char mCamera_fps_mode; // +0x5d8
    unsigned char _pad_5d9[0x6bc - 0x5d9];
    short mDir_input;          // +0x6bc
};

extern int DAT_005233a4;

extern "C" int Dir_move(short *, short, short);
extern "C" int Dir_diff_get(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int Pl_move_burn_run(classPLAYER * pPl)
{
    DAT_005233a4 = 1;
    switch (pPl->mRno2) {
    case 0:
        pPl->mpMotion->motion_set(2727, 64);
        pPl->mRno2++;
    case 1:
        if (!pPl->mCamera_fps_mode)
            Dir_move(&pPl->mDir, pPl->mDir_input, 64);
        else
            Dir_move(&pPl->mDir, pPl->mDir_input, ABS(Dir_diff_get(pPl->mDir, pPl->mDir_input) / 64));
        break;
    }
    pPl->mCondition |= 8;
    pPl->mCondition2 |= 0x40;
    return 0;
}

#endif
