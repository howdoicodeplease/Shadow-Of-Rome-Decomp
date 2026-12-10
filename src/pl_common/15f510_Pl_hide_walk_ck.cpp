// Recovered from pl_common.cpp: Pl_hide_walk_ck at 0x15f510, 380 bytes.
// Pl_hide_walk_ck: ABS macro around Dir_value_get

#ifndef RECOVERED_PL_HIDE_WALK_CK_CPP
#define RECOVERED_PL_HIDE_WALK_CK_CPP

// Pl_hide_walk_ck (0x15f510): while hiding against a wall, checks whether
// the player is walking along it. Mode 0 (pushing on the stick) returns 1
// or 2 for the left or right side; mode 1 returns 1 unless the player is
// moving and walking along the wall.

class classPLAYER {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno1;            // +0x17
    unsigned char _pad_18[0xb2 - 0x18];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x6b0 - 0xb4];
    float mInput_level;             // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mHide_dir_y;              // +0x6bc
};

int Dir_value_get(int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int Pl_hide_walk_ck(classPLAYER *pPl, unsigned int mode)
{
    if ((mode == 0 && pPl->mInput_level > 2.0f) || (mode != 0 && pPl->mInput_level > 9.0f)) {
        if (ABS(Dir_value_get(pPl->mDir_y - pPl->mHide_dir_y - 0x400)) < 0x300) {
            if (mode == 0) {
                return 1;
            }
            if (pPl->mRno1) {
                return 0;
            }
        } else if (ABS(Dir_value_get(pPl->mDir_y - pPl->mHide_dir_y + 0x400)) < 0x300) {
            if (mode == 0) {
                return 2;
            }
            if (!pPl->mRno1) {
                return 0;
            }
        }
    }
    return mode != 0;
}

#endif
