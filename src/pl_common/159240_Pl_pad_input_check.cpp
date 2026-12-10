// Recovered from pl_common.cpp: Pl_pad_input_check at 0x159240, 208 bytes.
// Pl_pad_input_check matched (group2)

#ifndef RECOVERED_PL_PAD_INPUT_CHECK_CPP
#define RECOVERED_PL_PAD_INPUT_CHECK_CPP

// Pl_pad_input_check at 0x159240 (pl_common.cpp).

class classPLAYER {
public:
    unsigned char _pad_0[0x6b0];
    float mStick_len;              // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mStick_dir;              // +0x6bc
    short mStick_dir_old;          // +0x6be
    unsigned char _pad_6c0[0x7d0 - 0x6c0];
    unsigned int mPad_trg;         // +0x7d0
};

extern "C" int Dir_diff_get(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

int Pl_pad_input_check(classPLAYER * pPl)
{
    int result;

    result = 0;
    if (pPl->mStick_len > 2.0f) {
        if (ABS(Dir_diff_get(pPl->mStick_dir, pPl->mStick_dir_old)) > 512) {
            result++;
        }
    }
    if (pPl->mPad_trg & 0x1000) {
        result++;
    }
    if (pPl->mPad_trg & 0x4000) {
        result++;
    }
    if (pPl->mPad_trg & 0x2000) {
        result++;
    }
    if (pPl->mPad_trg & 0x8000) {
        result++;
    }
    return result;
}

#endif
