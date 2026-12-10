// Recovered from c_scr.cpp: v_work_malloc at 0x2238d0, 332 bytes.
// small thread: classMODEL_SCR::v_work_malloc

#ifndef RECOVERED_V_WORK_MALLOC_CPP
#define RECOVERED_V_WORK_MALLOC_CPP

// classMODEL_SCR::v_work_malloc  0x2238d0  (332 bytes)  from c_scr.cpp
// Carve the screen model's work areas out of pBuf: parts work, env work,
// three matrix sets for the moving units (the local set starts as unit
// matrices), the parts status and the draw tags.  Returns the end.

#include "include/vu0.h"

class QWORD;

struct MOD_PARTS_TBL {
    unsigned char _pad_0[0x28];
    unsigned char mUnit_bit;        // +0x28
    unsigned char _pad_29[0x50 - 0x29];
};

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x180];
};

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;      // +0x68
    unsigned char _pad_6a[0x78 - 0x6a];
    MOD_PARTS_TBL *mpParts_tbl;     // +0x78
    MD_PARTS_WORK *mpParts;         // +0x7c
    unsigned char _pad_80[0x1a0 - 0x80];
    QWORD *mVu_code_tbl;            // +0x1a0
    unsigned char *get_parts_work(unsigned char *pBuf);
    unsigned char *parts_status_exec(unsigned char *pBuf);
};

class classMODEL_SCR : public classMODEL_BASE {
public:
    unsigned char _pad_1a4[0x1c0 - 0x1a4];
    unsigned int mUnit_move_scr_flg;            // +0x1c0
    sceVu0FMATRIX *mpMove_scr_mat_local;        // +0x1c4
    sceVu0FMATRIX *mpMove_scr_mat_ws;           // +0x1c8
    sceVu0FMATRIX *mpMove_scr_mat_wc;           // +0x1cc
    unsigned char *v_work_malloc(unsigned char *pBuf);
    unsigned char *get_env_work(unsigned char *pBuf);
    unsigned char *tag_make(void *pBuf);
};

extern QWORD DAT_00455090;

unsigned char *classMODEL_SCR::v_work_malloc(unsigned char *pBuf)
{
    unsigned int unit_num;
    unsigned int parts;
    unsigned int unit_bit;
    int unit_count;
    unsigned int unit;

    mVu_code_tbl = &DAT_00455090;
    pBuf = (unsigned char *)(((unsigned int)pBuf + 15) & ~15);
    mpParts = (MD_PARTS_WORK *)pBuf;
    pBuf = get_parts_work(pBuf + mParts_num * sizeof(MD_PARTS_WORK) + 32);
    pBuf = get_env_work(pBuf);
    unit_num = 0;
    for (parts = 0; parts < mParts_num; parts++) {
        unit_bit = mpParts_tbl[parts].mUnit_bit;
        unit_count = 0;
        while (unit_bit) {
            unit_bit >>= 1;
            unit_count++;
        }
        if (unit_num < unit_count)
            unit_num = unit_count;
    }
    mpMove_scr_mat_local = (sceVu0FMATRIX *)pBuf;
    for (unit = 0; unit < unit_num; unit++) {
        sceVu0UnitMatrix((float (*)[4])pBuf);
        pBuf += sizeof(sceVu0FMATRIX);
    }
    mpMove_scr_mat_ws = (sceVu0FMATRIX *)pBuf;
    pBuf += unit_num * sizeof(sceVu0FMATRIX);
    mpMove_scr_mat_wc = (sceVu0FMATRIX *)pBuf;
    pBuf += unit_num * sizeof(sceVu0FMATRIX);
    mUnit_move_scr_flg = 0;
    pBuf = parts_status_exec(pBuf);
    return tag_make(pBuf);
}

#endif
