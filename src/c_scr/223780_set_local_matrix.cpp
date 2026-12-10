// Recovered from c_scr.cpp: set_local_matrix at 0x223780, 332 bytes.
// Fable C with vu0.h helper

#ifndef RECOVERED_SET_LOCAL_MATRIX_CPP
#define RECOVERED_SET_LOCAL_MATRIX_CPP

#include "include/vu0.h"

class classHEAP;
struct MD_EX_PARTS_WORK;
struct MD_EX_MOVE_SCR;

struct MD_PARTS {
    unsigned char _pad_0[40];
    unsigned char mUnit_flg;       // +0x28
    unsigned char _pad_29[80 - 41];
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[4];
    unsigned int mFlg;             // +0x4
    unsigned char _pad_8[384 - 8];
};

struct MATRIX_COPY {
    sceVu0FVECTOR m[4];
};

class classMODEL_SCR {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;           // +0x68
    unsigned char _pad_6a[0x78 - 0x6a];
    MD_PARTS *mpParts;                   // +0x78
    MD_PARTS_WORK *mpParts_work;         // +0x7c
    unsigned char _pad_80[0x1c0 - 0x80];
    unsigned int mUnit_move_scr_flg;     // +0x1c0
    sceVu0FMATRIX *mpMove_scr_mat_local; // +0x1c4
    MD_PARTS *get_parts(unsigned int no) { return &mpParts[no]; }
    MD_PARTS_WORK *get_parts_work(unsigned int no) { return &mpParts_work[no]; }
    void set_local_matrix(unsigned int unit_no, float (*matrix)[4]);
};

extern int DAT_004bd6c0;

extern "C" MD_EX_PARTS_WORK *get_ex_parts_work(MD_PARTS_WORK *, unsigned int);
extern "C" unsigned int *malloc(classHEAP *, unsigned int, int);
extern "C" void set_ex_parts_work(MD_PARTS_WORK *, MD_EX_PARTS_WORK *, unsigned int);

static inline int unit_check(unsigned char flg, unsigned int unit)
{
    return flg & (1 << unit);
}

void classMODEL_SCR::set_local_matrix(unsigned int unit_no, float (*matrix)[4])
{
    unsigned int parts;
    MD_EX_PARTS_WORK *pEx_parts_work;

    for (parts = 0; parts < mParts_num; parts++) {
        if (unit_check(mpParts[parts].mUnit_flg, unit_no)) {
            pEx_parts_work = get_ex_parts_work(get_parts_work(parts), 3);
            if (!pEx_parts_work) {
                MD_EX_MOVE_SCR *pEx = (MD_EX_MOVE_SCR *)malloc((classHEAP *)&DAT_004bd6c0, 144, 16);
                set_ex_parts_work(get_parts_work(parts), (MD_EX_PARTS_WORK *)pEx, 3);
                mpParts_work[parts].mFlg |= 0x8000;
            }
        }
    }
    sceVu0CopyMatrix(mpMove_scr_mat_local[unit_no], matrix);
    mUnit_move_scr_flg |= 1 << unit_no;
}

#endif
