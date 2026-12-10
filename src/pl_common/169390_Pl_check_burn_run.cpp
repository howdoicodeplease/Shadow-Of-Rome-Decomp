// Recovered from pl_common.cpp: Pl_check_burn_run at 0x169390, 408 bytes.
// Pl_check_burn_run: burn/roll/run inlines

#ifndef RECOVERED_PL_CHECK_BURN_RUN_CPP
#define RECOVERED_PL_CHECK_BURN_RUN_CPP

// Pl_check_burn_run (0x169390): checks while the player runs on fire.
// When no longer burning it falls back to Pl_wait_param_set; a roll input
// switches to routine 8; otherwise it keeps running while the stick is
// pushed (and, in first person camera, turned away from the run
// direction), and drops to the burning walk (routine 6) when not.

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char _pad_15[0x20 - 0x15];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0xb2 - 0x28];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x448 - 0xb4];
    unsigned long mCondition2;      // +0x448
    unsigned char _pad_450[0x5d8 - 0x450];
    unsigned char mCamera_fps_mode; // +0x5d8
    unsigned char _pad_5d9[0x6b0 - 0x5d9];
    float mInput_level;             // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mHide_dir_y;              // +0x6bc
    unsigned char _pad_6be[0x7f4 - 0x6be];
    unsigned int mTrg;              // +0x7f4
};

int Dir_value_get(int);
int Pl_wait_param_set(classPLAYER *, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

inline int Pl_burn_ck(classPLAYER * pPl)
{
    if (!(pPl->mCondition2 & 0xc0)) {
        if (pPl->mCondition & 0x20000000000UL) {
            return 1;
        }
        return 0;
    } else {
        if (pPl->mCondition & 0x400000000000UL) {
            return 1;
        }
        return 0;
    }
}

inline int Pl_roll_ck(classPLAYER * pPl)
{
    return (pPl->mTrg & 0x60000) != 0;
}

inline int Pl_burn_run_ck(classPLAYER * pPl)
{
    if (pPl->mInput_level > 2.0f) {
        if (!pPl->mCamera_fps_mode) {
            return 1;
        }
        if (ABS(Dir_value_get(pPl->mDir_y - pPl->mHide_dir_y + 0x800)) >= 0x400) {
            return 1;
        }
    }
    return 0;
}

unsigned int Pl_check_burn_run(classPLAYER * pPl)
{
    if (Pl_burn_ck(pPl)) {
        if (Pl_roll_ck(pPl)) {
            RNO_SET(pPl, 0x800);
            return 1;
        }
        if (!Pl_burn_run_ck(pPl)) {
            RNO_SET(pPl, 0x600);
            return 1;
        }
    } else if (Pl_wait_param_set(pPl, 0)) {
        return 1;
    }
    return 0;
}

#endif
