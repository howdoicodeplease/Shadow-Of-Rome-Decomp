// Recovered from c_cockpit.cpp: draw_life_gauge at 0x200d90, 308 bytes.
// draw_life_gauge

#ifndef RECOVERED_DRAW_LIFE_GAUGE_CPP
#define RECOVERED_DRAW_LIFE_GAUGE_CPP

// draw_life_gauge at 0x200d90 (c_cockpit.cpp).

#include "include/vu0.h"

class classANM_SPR;

class classCHARACTER {
public:
    unsigned char _pad_0[0x380];
    short mLife_max;               // +0x380
    short mLife;                   // +0x382
};

extern classANM_SPR DAT_004ffb00;

extern "C" int Vu0_rot_trans_pers_NClip(int *, float *, float *);
extern "C" int get_spr_gp_size(classANM_SPR *, int *, unsigned int, unsigned int, int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void draw_life_gauge(classCHARACTER * pChr, float * pos)
{
    sceVu0IVECTOR size;
    sceVu0IVECTOR tmp;
    float div;
    unsigned int num_tmp;
    int width;

    if (Vu0_rot_trans_pers_NClip(tmp, pos, &div)) {
        get_spr_gp_size(&DAT_004ffb00, size, 16, 0, -1);
        width = size[2];
        num_tmp = (pChr->mLife * 40) / pChr->mLife_max;
        tmp[0] -= (unsigned int)width / 2 * 16;
        spr_gp_disp(&DAT_004ffb00, 13, 20, tmp[0] - 0x7000, (tmp[1] - 0x78b0) * 2, 0xfffff9, 2, 0x80007f7f, (num_tmp << 8) >> 3, 256, 0);
        spr_gp_disp(&DAT_004ffb00, 16, 20, tmp[0] + (unsigned int)width / 2 * 16 - 0x7000, (tmp[1] - 0x78b0) * 2, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    }
}

#endif
