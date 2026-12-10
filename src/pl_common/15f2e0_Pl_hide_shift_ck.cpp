// Recovered from pl_common.cpp: Pl_hide_shift_ck at 0x15f2e0, 560 bytes.
// Pl_hide_shift_ck: wall shift check left/right

#ifndef RECOVERED_PL_HIDE_SHIFT_CK_CPP
#define RECOVERED_PL_HIDE_SHIFT_CK_CPP

class classPLAYER {
public:
    unsigned char _pad_0[0xb2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x300 - 0xb4];
    float mHeight;                  // +0x300
    unsigned char _pad_304[0x448 - 0x304];
    unsigned long mDamage_attr;     // +0x448
    unsigned char _pad_450[0x6b0 - 0x450];
    float mInput_level;             // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mHide_dir_y;              // +0x6bc
    unsigned char _pad_6be[2];
    short mShift_dir_y;             // +0x6c0
    unsigned char _pad_6c2[0x7ec - 0x6c2];
    unsigned int mHide_attr0;       // +0x7ec
    unsigned char _pad_7f0[4];
    unsigned int mHide_attr;        // +0x7f4
};

extern unsigned int DAT_00552230;

int Dir_value_get(int);
unsigned int Pl_hide_shift_ck_sub(classPLAYER *pPl, float height, short adj_dir_y, unsigned int mode);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int Pl_hide_shift_ck(classPLAYER *pPl, unsigned int mode)
{
    float height;
    unsigned int flag0;

    if (!(DAT_00552230 & 0x200000)) {
        return 0;
    }
    if (!(pPl->mDamage_attr & 0xc0)) {
        return 0;
    }
    if (mode == 0) {
        height = pPl->mHeight - 20.0f;
        flag0 = (pPl->mHide_attr0 & 0x800000) == 0;
    } else {
        height = pPl->mHeight - 100.0f;
        flag0 = (pPl->mHide_attr0 & 0x800000) != 0;
    }
    if (flag0 && (pPl->mHide_attr & 0x80000)) {
            if (pPl->mInput_level < 2.0f || ABS(Dir_value_get(pPl->mDir_y - pPl->mHide_dir_y) < 768)) {
                if (Pl_hide_shift_ck_sub(pPl, height, 0, mode)) {
                    pPl->mShift_dir_y = pPl->mHide_dir_y;
                    return 1;
                }
            }
            if (pPl->mInput_level < 2.0f || ABS((bool)!(Dir_value_get(pPl->mDir_y - pPl->mHide_dir_y) < 1281))) {
                if (Pl_hide_shift_ck_sub(pPl, height, 2048, mode)) {
                    return 2;
                }
            }
    }
    return 0;
}

#endif
