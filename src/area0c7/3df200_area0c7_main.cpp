// Recovered from area0c7.cpp: area0c7_main at 0x3df200, 1120 bytes.
// area0c7_main

#ifndef RECOVERED_AREA0C7_MAIN_CPP
#define RECOVERED_AREA0C7_MAIN_CPP

#include "include/vu0.h"

struct AREA0C7_SHIP {
    sceVu0FMATRIX mat;             // +0x00
    sceVu0FVECTOR pivot;           // +0x40
    unsigned char _pad_50[4];
    float spd;                     // +0x54
    float swing;                   // +0x58
    float swing_w;                 // +0x5c
    short ang[4];                  // +0x60
    float (*pWmat)[4];             // +0x68
    float (*pWmat2)[4];            // +0x6c
};

struct AREA0C7_WORK {
    AREA0C7_SHIP *pShip;           // +0x0
    unsigned char mode;            // +0x4
    unsigned char rno;             // +0x5
    unsigned char _pad_6[4];
    short timer;                   // +0xa
    unsigned char _pad_c[2];
    short cnt;                     // +0xe
    unsigned int flag;             // +0x10
};

class classAREA {
public:
    unsigned char _pad_0[0x10];
    AREA0C7_WORK mWork;            // +0x10
};

extern float DAT_004232f0[];
inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }

extern "C" int area0c5_corvus_break_ck(unsigned char, unsigned int);
extern "C" float FUN_0011f410(float);
extern "C" void area0c7_update_matrix(AREA0C7_SHIP *, AREA0C7_SHIP *, AREA0C7_SHIP *, AREA0C7_SHIP *);

void area0c7_main(classAREA * pArea)
{
    AREA0C7_WORK *pw = &pArea->mWork;
    AREA0C7_SHIP *ps1;
    AREA0C7_SHIP *ps2;
    AREA0C7_SHIP *ps3;
    float rate;

    area0c5_corvus_break_ck(2, 123);
    if (pw->mode != 0) {
        AREA0C7_SHIP *ps0 = pw->pShip;
        ps1 = ps0 + 1;
        ps2 = ps0 + 2;
        ps3 = ps0 + 3;
        if (pw->mode == 1) {
            if (ps0->mat[3][1] >= ps0->pivot[1]) {
                ps0->spd -= 0.04f;
            } else {
                ps0->spd += 0.04f;
            }
            ps0->mat[3][1] += ps0->spd;
        }
        switch (pw->rno) {
        case 0:
            rate = pw->timer / 720.0f;
            ps1->mat[3][0] = -14000.0f * (1.0f - rate) + 5140.0f * rate;
            if (++pw->timer > 720) {
                pw->rno = 1;
                pw->timer = 0;
            }
            break;
        case 1:
            rate = (180.0f - pw->timer) / 180.0f;
            rate = rate * rate;
            ps1->mat[3][0] = 5140.0f * rate + 6140.0f * (1.0f - rate);
            ps1->ang[2] = 32.0f * (1.0f - rate);
            ps2->ang[2] = 352.0f * rate;
            {
                float d = ps0->mat[3][1] - ps0->pivot[1];
                if (d < 0.0f) d = -d;
                if (d < 5.0f) pw->flag |= 1;
            }
            if (rate < 0.5f && !(pw->flag & 2)) {
                pw->flag |= 2;
                ps0->swing_w = 30.0f;
            }
            if (++pw->timer > 180) {
                pw->rno = 2;
                pw->timer = 0;
            }
            break;
        case 2:
            ps1->ang[2] = 32.0f * (0.5f * (1.0f + FUN_0011f410(3.1415927f * (pw->timer / 120.0f))));
            if (++pw->timer > 120) {
                pw->rno = 3;
            }
            break;
        }
        if (pw->flag & 1) {
            ps1->mat[3][1] = ps1->pivot[1] + (ps0->pivot[1] - ps0->mat[3][1]);
            ps2->mat[3][1] = ps2->pivot[1] + (ps0->pivot[1] - ps0->mat[3][1]);
        }
        if (pw->flag & 2) {
            ps0->swing_w -= 0.1f;
            if (ps0->swing_w < 0.0f) {
                ps0->swing_w = 0.0f;
                pw->flag &= ~2;
            }
            ps0->swing = ps0->swing_w * -SIN(pw->cnt++ << 5);
            if (pw->cnt >= 128) pw->cnt = 0;
            ps0->ang[2] = ps0->swing;
        }
        area0c7_update_matrix(ps0, ps1, ps2, ps3);
    }
}

#endif
