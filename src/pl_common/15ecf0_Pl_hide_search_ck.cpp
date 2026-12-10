// Recovered from pl_common.cpp: Pl_hide_search_ck at 0x15ecf0, 968 bytes.
// Pl_hide_search_ck

#ifndef RECOVERED_PL_HIDE_SEARCH_CK_CPP
#define RECOVERED_PL_HIDE_SEARCH_CK_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x800];
};

extern int DAT_00429100;
extern int DAT_004290b0;
extern int DAT_00429110;
extern int DAT_00429120;

extern "C" unsigned int pl_hide_ck_common00(classPLAYER *, int, unsigned int);
extern "C" int Dir_diff_get(int, int);
extern "C" void RotVectorY(float *, float *, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);

#define ABS(x) ((x) < 0 ? -(x) : (x))
extern classADJ_SCR_MAN * Adjline;
#define PH(o) (*(short *)((char *)pPl + (o)))
#define PF(o) (*(float *)((char *)pPl + (o)))
#define PW(o) (*(unsigned int *)((char *)pPl + (o)))
#define PL(o) (*(unsigned long *)((char *)pPl + (o)))

unsigned int Pl_hide_search_ck(classPLAYER * pPl, unsigned int mode)
{
    sceVu0FVECTOR pos0;
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos2;
    sceVu0FVECTOR pos3;
    sceVu0FVECTOR pos4;
    float height;
    unsigned int flag;

    if (mode == 0) {
        height = PF(0x300) - 20.0f;
        flag = (PW(0x7ec) & 0x800000) == 0;
    } else {
        height = PF(0x300) - 80.0f;
        flag = (PW(0x7ec) & 0x800000) != 0;
    }
    if (pl_hide_ck_common00(pPl, 2048, mode) && !(PF(0x6b0) <= 2.0f) && flag && (PL(0x448) & 0xc0)) {
        sceVu0CopyVector(pos0, (float *)((char *)pPl + 0x90));
        pos0[1] += height;
        if (ABS(Dir_diff_get(PH(0xb2), PH(0x6bc) - 1024)) < 768) {
            RotVectorY(pos1, (float *)&DAT_00429100, PH(0xb2) + 1024);
            sceVu0AddVector(pos2, pos1, pos0);
            RotVectorY(pos1, (float *)&DAT_004290b0, PH(0xb2) + 1024);
            sceVu0AddVector(pos1, pos1, pos2);
            if (Adj_scr_line_check(Adjline, 269, pos1, pos0, 0, 0)) {
                return 0;
            }
            RotVectorY(pos3, (float *)&DAT_00429110, PH(0xb2) + 2048);
            sceVu0AddVector(pos3, pos3, pos2);
            RotVectorY(pos4, (float *)&DAT_00429120, PH(0xb2));
            sceVu0AddVector(pos4, pos4, pos2);
            if (!Adj_scr_line_check(Adjline, 269, pos3, pos4, 0, 0)) {
                return 2;
            }
        } else if (ABS(Dir_diff_get(PH(0xb2), PH(0x6bc) + 1024)) < 768) {
            RotVectorY(pos1, (float *)&DAT_00429100, PH(0xb2) - 1024);
            sceVu0AddVector(pos2, pos1, pos0);
            RotVectorY(pos1, (float *)&DAT_004290b0, PH(0xb2) - 1024);
            sceVu0AddVector(pos1, pos1, pos2);
            if (Adj_scr_line_check(Adjline, 269, pos1, pos0, 0, 0)) {
                return 0;
            }
            RotVectorY(pos3, (float *)&DAT_00429110, PH(0xb2) + 2048);
            sceVu0AddVector(pos3, pos3, pos2);
            RotVectorY(pos4, (float *)&DAT_00429120, PH(0xb2));
            sceVu0AddVector(pos4, pos4, pos2);
            if (!Adj_scr_line_check(Adjline, 269, pos3, pos4, 0, 0)) {
                return 1;
            }
        }
    }
    return 0;
}

#endif
