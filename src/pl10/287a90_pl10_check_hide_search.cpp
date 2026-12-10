// Recovered from pl10.cpp: pl10_check_hide_search at 0x287a90, 392 bytes.
// pl10 hide search, sibling of crouch_search

#ifndef RECOVERED_PL10_CHECK_HIDE_SEARCH_CPP
#define RECOVERED_PL10_CHECK_HIDE_SEARCH_CPP

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;           // +0x14
    unsigned char mRno1;           // +0x15
    unsigned char mRno2;           // +0x16
    unsigned char mRno3;           // +0x17
    unsigned char _pad_18[0xb2 - 0x18];
    short mDir_y;                  // +0xb2
    unsigned char _pad_b4[0x6b0 - 0xb4];
    float mInput_level;            // +0x6b0
    unsigned char _pad_6b4[0x6bc - 0x6b4];
    short mInput_dir;              // +0x6bc
    unsigned char _pad_6be[0x7f4 - 0x6be];
    unsigned int mHide_attr;       // +0x7f4
};

extern "C" int Pl_hide_ck(classPLAYER *, unsigned int);
extern "C" int Pl_crouch_ck(classPLAYER *);
extern "C" unsigned int Pl_hide_walk_ck(classPLAYER *, unsigned int);
extern "C" int Dir_diff_get(int, int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl10_check_hide_search(classPLAYER * pPl)
{
    if (Pl_hide_ck(pPl, 0) >= 0) {
        if (pPl->mRno2 == 2 && (pPl->mHide_attr & 0x280000)) {
            *(unsigned int *)&pPl->mRno0 = (pPl->mRno3 << 24) + 0x20f00 + pPl->mRno0;
            return 1;
        }
        if (pPl->mRno2 == 2 && pPl->mInput_level > 9.0f &&
            ABS(Dir_diff_get(pPl->mDir_y, pPl->mInput_dir)) < 256) {
            *(unsigned int *)&pPl->mRno0 = (pPl->mRno3 << 24) + 0x31000 + pPl->mRno0;
            return 1;
        }
        if (pPl->mRno2 < 3) {
            if (Pl_crouch_ck(pPl) > 0 || !Pl_hide_walk_ck(pPl, 1)) {
                *(unsigned int *)&pPl->mRno0 = (pPl->mRno3 << 24) + 0x31000 + pPl->mRno0;
                return 1;
            }
        }
    } else {
        *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x3c00;
        return 1;
    }
    return 0;
}

#endif
