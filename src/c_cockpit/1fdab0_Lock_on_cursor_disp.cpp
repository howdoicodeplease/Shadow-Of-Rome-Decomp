// Recovered from c_cockpit.cpp: Lock_on_cursor_disp at 0x1fdab0, 1112 bytes.
// Lock_on_cursor_disp

#ifndef RECOVERED_LOCK_ON_CURSOR_DISP_CPP
#define RECOVERED_LOCK_ON_CURSOR_DISP_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classANM_SPR;

class classCHARACTER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x448 - 3];
    unsigned long m448;            // +0x448
    unsigned char _pad_450[0x6f0 - 0x450];
    sceVu0FVECTOR mLock_pos;       // +0x6f0
};
typedef classCHARACTER classPLAYER;

extern classCHARACTER *DAT_004b1ca0 __attribute__((section(".sdata")));
extern unsigned char DAT_004b0d30 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ca4 __attribute__((section(".sdata")));
extern int DAT_004e69e0;
extern float DAT_004d39b0[4][4];
extern float DAT_004d3a70[4][4];
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_00551411;
extern classANM_SPR DAT_004ffb00;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int Vu0_rot_trans_pers_NClip(int *, float *, float *);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void Lock_on_cursor_disp(classCHARACTER * pChr)
{
    unsigned char cursor_size;
    sceVu0IVECTOR tmp;
    sceVu0IVECTOR Ipos_ul;
    sceVu0IVECTOR Ipos_ur;
    sceVu0IVECTOR Ipos_dl;
    sceVu0IVECTOR Ipos_dr;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR Vpos;
    sceVu0FVECTOR Vpos_ul;
    sceVu0FVECTOR Vpos_ur;
    sceVu0FVECTOR Vpos_dl;
    sceVu0FVECTOR Vpos_dr;
    float div;
    unsigned int disp_size;
    float hosei;
    classPLAYER *pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);

    if (DAT_004ea16c & 0x8000000) return;
    if (pPl->mId == 3 || pPl->mId == 10) return;
    if (!(DAT_00551411 & 4)) return;
    if (!pChr) {
        DAT_004b1ca0 = 0;
        DAT_004b0d30 = 1;
        DAT_004b1ca4 = 0;
        return;
    }
    if (DAT_004b1ca0 != pChr) {
        DAT_004b1ca4 = 0;
        DAT_004b0d30 = 1;
    }
    sceVu0CopyVector(pos, pPl->mLock_pos);
    pos[3] = 1.0f;
    switch (pChr->m448 & 7) {
    case 0:
        cursor_size = 0;
        break;
    case 1:
    case 3:
        cursor_size = 1;
        break;
    case 2:
        cursor_size = 2;
        break;
    }
    if (!Vu0_rot_trans_pers_NClip(tmp, pos, &div)) return;
    if (DAT_004b0d30) {
        disp_size = 256 - (DAT_004b1ca4 << 7) / 15;
        hosei = 100.0f - 50.0f * DAT_004b1ca4 / 15.0f;
        DAT_004b1ca4++;
        if (DAT_004b1ca4 >= 15) DAT_004b0d30 = 0;
    } else {
        hosei = 50.0f;
        disp_size = 128;
    }
    sceVu0ApplyMatrix(Vpos, DAT_004d39b0, pos);
    sceVu0CopyVector(Vpos_ul, Vpos);
    Vpos_ul[0] = Vpos[0] - hosei;
    Vpos_ul[1] = Vpos[1] - hosei;
    sceVu0CopyVector(Vpos_ur, Vpos);
    Vpos_ur[0] = Vpos[0] + hosei;
    Vpos_ur[1] = Vpos[1] - hosei;
    sceVu0CopyVector(Vpos_dl, Vpos);
    Vpos_dl[0] = Vpos[0] - hosei;
    Vpos_dl[1] = Vpos[1] + hosei;
    sceVu0CopyVector(Vpos_dr, Vpos);
    Vpos_dr[0] = Vpos[0] + hosei;
    Vpos_dr[1] = Vpos[1] + hosei;
    sceVu0RotTransPers(Ipos_ul, DAT_004d3a70, Vpos_ul, 0);
    sceVu0RotTransPers(Ipos_ur, DAT_004d3a70, Vpos_ur, 0);
    sceVu0RotTransPers(Ipos_dl, DAT_004d3a70, Vpos_dl, 0);
    sceVu0RotTransPers(Ipos_dr, DAT_004d3a70, Vpos_dr, 0);
    spr_gp_disp(&DAT_004ffb00, 145, 20, Ipos_ur[0] - 0x7000, (Ipos_ur[1] - 0x7900) * 2, 0xfffff8, 2, 0x807f7f7f, disp_size, disp_size, 1536);
    spr_gp_disp(&DAT_004ffb00, 145, 20, Ipos_ul[0] - 0x7000, (Ipos_ul[1] - 0x7900) * 2, 0xfffff8, 2, 0x807f7f7f, disp_size, disp_size, 2560);
    spr_gp_disp(&DAT_004ffb00, 145, 20, Ipos_dr[0] - 0x7000, (Ipos_dr[1] - 0x7900) * 2, 0xfffff8, 2, 0x807f7f7f, disp_size, disp_size, 512);
    spr_gp_disp(&DAT_004ffb00, 145, 20, Ipos_dl[0] - 0x7000, (Ipos_dl[1] - 0x7900) * 2, 0xfffff8, 2, 0x807f7f7f, disp_size, disp_size, 3584);
    DAT_004b1ca0 = pChr;
}

#endif
