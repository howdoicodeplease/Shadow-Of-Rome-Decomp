// Recovered from area0c5.cpp: area0c5_move_ship at 0x398870, 1196 bytes.
// Area 0c5 ship sail-in legs, sounds and swing decay.

// Recovered from area0c5.cpp: area0c5_move_ship at 0x398870, 1196 bytes.
// Sails the second ship piece (ps2) of area 0c5 in through three legs of
// 150, 150 and 300 frames, with its sounds, then leaves it at its moored
// position. Once the swing flag is set, the swing width decays toward zero
// and the piece is rolled by a sine of a running counter.

#ifndef RECOVERED_AREA0C5_MOVE_SHIP_CPP
#define RECOVERED_AREA0C5_MOVE_SHIP_CPP

#include "include/vu0.h"

struct AREA0C5_SHIP {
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

struct AREA0C5_WORK {
    unsigned char mode;            // +0x0
    unsigned char step;            // +0x1
    unsigned short timer;          // +0x2
    AREA0C5_SHIP *pShip;           // +0x4
    unsigned int flag;             // +0x8
    short cnt;                     // +0xc
    short swing_cnt;               // +0xe
};

class classAREA {
public:
    unsigned char _pad_0[0x10];
    AREA0C5_WORK mWork;            // +0x10
};

extern float DAT_004232f0[];
inline float SIN(short a) { return DAT_004232f0[a & 0xfff]; }

extern "C" void Vu0_make_matrix_Z_ntrans(void *, short);
void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);
void Se_kill(unsigned int G_I_T_R, unsigned int dis_id);

void area0c5_move_ship(classAREA *pArea)
{
    AREA0C5_WORK *pw;
    AREA0C5_SHIP *ps1;
    AREA0C5_SHIP *ps2;
    float rate;
    sceVu0FVECTOR se_tmp;

    pw = &pArea->mWork;
    ps1 = pw->pShip;
    ps2 = ps1 + 1;
    switch (pw->step) {
    case 0:
        rate = pw->timer / 150.0f;
        ps2->mat[3][0] = -700.0f * (1.0f - rate);
        ps2->mat[3][2] = 14800.0f * (1.0f - rate) + 11800.0f * rate;
        if (++pw->timer > 150) {
            pw->step = 1;
            pw->flag |= 3;
            ps1->swing_w = 256.0f;
            ps2->swing_w = 320.0f;
            pw->timer = 0;
            se_tmp[0] = 1144.0f;
            se_tmp[1] = -190.0f;
            se_tmp[2] = 10181.0f;
            se_tmp[3] = 1.0f;
            se_call(0x13c0c00, 3154, se_tmp, 0, 0, 0);
        } else {
            se_tmp[0] = ps2->mat[3][0];
            se_tmp[1] = ps2->mat[3][1];
            se_tmp[2] = ps2->mat[3][2];
            se_tmp[3] = 1.0f;
            se_call(0x3c0c00, 3153, se_tmp, 4, 0, 0);
        }
        break;
    case 1:
        rate = pw->timer / 150.0f;
        ps2->mat[3][0] = -700.0f * rate;
        ps2->mat[3][2] = 11800.0f * (1.0f - rate) + 9100.0f * rate;
        if (++pw->timer > 150) {
            pw->step = 2;
            pw->timer = 0;
            pw->flag |= 4;
            Se_kill(0x3c0c00, 3153);
            se_tmp[0] = 505.0f;
            se_tmp[1] = -228.0f;
            se_tmp[2] = 7726.0f;
            se_tmp[3] = 1.0f;
            se_call(0x23c0c00, 3155, se_tmp, 0, 0, 0);
        } else {
            se_tmp[0] = ps2->mat[3][0];
            se_tmp[1] = ps2->mat[3][1];
            se_tmp[2] = ps2->mat[3][2];
            se_tmp[3] = 1.0f;
            se_call(0x3c0c00, 3153, se_tmp, 4, 0, 0);
        }
        break;
    case 2:
        rate = (300.0f - pw->timer) / 300.0f;
        rate *= rate;
        ps2->mat[3][0] = -700.0f * rate + -500.0f * (1.0f - rate);
        ps2->mat[3][2] = 9100.0f * rate + 6000.0f * (1.0f - rate);
        if (++pw->timer > 300) {
            pw->step = 3;
            pw->timer = 0;
        }
        break;
    case 3:
        ps2->mat[3][0] = -500.0f;
        ps2->mat[3][2] = 6000.0f;
        break;
    }
    if (pw->flag & 2) {
        ps2->swing_w -= 0.7f;
        if (ps2->swing_w < 0.0f) {
            ps2->swing_w = 0.0f;
            pw->flag &= ~2;
        }
        ps2->swing = ps2->swing_w * SIN(pw->swing_cnt++ << 4);
        if (pw->swing_cnt >= 256) pw->swing_cnt = 0;
        ps2->ang[2] = (short)ps2->swing;
        Vu0_make_matrix_Z_ntrans(ps2, ps2->ang[2]);
    }
}

#endif
