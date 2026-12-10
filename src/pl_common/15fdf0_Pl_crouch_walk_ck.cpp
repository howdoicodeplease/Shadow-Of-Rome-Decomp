// Recovered from pl_common.cpp: Pl_crouch_walk_ck at 0x15fdf0, 424 bytes.
// Pl_crouch_walk_ck: Pl_crouch_ck inlined

#ifndef RECOVERED_PL_CROUCH_WALK_CK_CPP
#define RECOVERED_PL_CROUCH_WALK_CK_CPP

// Pl_crouch_walk_ck (0x15fdf0): while crouching (Pl_crouch_ck inlined),
// checks whether the stick turns the player away from the crouch direction.
// Returns 0 when not pushing the stick or not crouching, 1 in normal
// camera or when the turn is wide, and 2 when the stick points along the
// crouch direction.

class classPLAYER {
public:
    unsigned char _pad_0[0xb2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x448 - 0xb4];
    unsigned long mCondition2;      // +0x448
    unsigned char _pad_450[0x5d8 - 0x450];
    unsigned char mCamera_fps_mode; // +0x5d8
    unsigned char _pad_5d9[0x6b0 - 0x5d9];
    float mInput_level;             // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mHide_dir_y;              // +0x6bc
    unsigned char _pad_6be[0x6d0 - 0x6be];
    short mCrouch_scr_check_flag;   // +0x6d0
    unsigned char _pad_6d2[0x7ec - 0x6d2];
    unsigned int mPad;              // +0x7ec
};

extern unsigned int DAT_00552230;

int Dir_value_get(int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

inline unsigned long Pl_crouch_ck(classPLAYER * pPl)
{
    if (pPl->mCondition2 & 0xc0) {
        if (!(DAT_00552230 & 0x40000)) {
            return 0;
        }
    } else {
        if (!(DAT_00552230 & 0x10000)) {
            return 0;
        }
    }
    if (pPl->mCrouch_scr_check_flag) {
        return pPl->mCrouch_scr_check_flag;
    }
    if (pPl->mPad & 0x800000) {
        return 1;
    }
    return 0;
}

unsigned int Pl_crouch_walk_ck(classPLAYER * pPl)
{
    if (pPl->mInput_level > 2.0f && Pl_crouch_ck(pPl)) {
        if (!pPl->mCamera_fps_mode) {
            return 1;
        }
        if (ABS(Dir_value_get(pPl->mDir_y - pPl->mHide_dir_y + 0x800)) >= 0x400) {
            return 1;
        }
        if (ABS(Dir_value_get(pPl->mDir_y - pPl->mHide_dir_y + 0x800)) <= 0x100) {
            return 2;
        }
    }
    return 0;
}

#endif
