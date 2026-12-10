// Recovered from pl_common.cpp: Pl_check_burn at 0x169530, 408 bytes.
// Pl_check_burn: twin of Pl_check_burn_run

#ifndef RECOVERED_PL_CHECK_BURN_CPP
#define RECOVERED_PL_CHECK_BURN_CPP

// Pl_check_burn (0x169530): checks while the player stands on fire. When
// no longer burning it falls back to Pl_wait_param_set; a roll input
// switches to routine 8; pushing the stick (in first person camera, away
// from the facing direction) starts the burning run (routine 7).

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

unsigned int Pl_check_burn(classPLAYER * pPl)
{
    if (Pl_burn_ck(pPl)) {
        if (Pl_roll_ck(pPl)) {
            RNO_SET(pPl, 0x800);
            return 1;
        }
        if (Pl_burn_run_ck(pPl)) {
            RNO_SET(pPl, 0x700);
            return 1;
        }
    } else if (Pl_wait_param_set(pPl, 0)) {
        return 1;
    }
    return 0;
}

#endif
