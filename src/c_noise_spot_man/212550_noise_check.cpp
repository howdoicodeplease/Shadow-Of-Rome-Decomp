// Recovered from c_noise_spot_man.cpp: noise_check at 0x212550, 716 bytes.
// noise spot hearing check

// Recovered from c_noise_spot_man.cpp: noise_check at 0x212550, 716 bytes.
// Finds the nearest noise spot a character at now_pos (hearing radius
// now_rad) can hear: spots of its own id are skipped, and spots made by a
// character of group 0-2 count only for the hearing groups in char_grp_bit
// unless flagged for everyone. A spot is heard within its radius plus
// now_rad, and not through an obstruct cube. Copies the nearest spot's
// position to spot_pos and returns 1, or returns 0.

#ifndef RECOVERED_NOISE_CHECK_CPP
#define RECOVERED_NOISE_CHECK_CPP

#include "include/vu0.h"

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x01
    unsigned char _pad_2[0x450 - 0x2];
    unsigned char mChar_grp;        // +0x450
};

struct NOISE_SPOT_WORK {
    NOISE_SPOT_WORK *pPrev;         // +0x00
    NOISE_SPOT_WORK *pNext;         // +0x04
    float rad;                      // +0x08
    short timer;                    // +0x0c
    signed char all_check_flag;     // +0x0e
    char reserved;
    float pos_x;                    // +0x10
    float pos_y;                    // +0x14
    float pos_z;                    // +0x18
    classCHARACTER *pChar;          // +0x1c
};

struct OBSTRUCT_WORK {
    unsigned char _pad_0[0x10];
    sceVu0FVECTOR size;             // +0x10
    sceVu0FMATRIX mat;              // +0x20
    unsigned char _pad_60[0x6c - 0x60];
    OBSTRUCT_WORK *pNext;           // +0x6c
};

class classNOISE_SPOT_MAN {
public:
    NOISE_SPOT_WORK *mpSpot_work_tag;   // +0x00
    NOISE_SPOT_WORK *mpSpot_work_last;  // +0x04
    OBSTRUCT_WORK *mpObstruct_work_tag; // +0x08
    int noise_check(float *spot_pos, int now_id, float *now_pos, float now_rad, int char_grp_bit);
};

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern float Vu0_distance(float *v0, float *v1);
extern int Cube_cross_check(void *mat, float *size, float *p0, float *p1, float *cross);

int classNOISE_SPOT_MAN::noise_check(float *spot_pos, int now_id, float *now_pos, float now_rad, int char_grp_bit)
{
    NOISE_SPOT_WORK *pWork;
    NOISE_SPOT_WORK *pTg;
    float dd;
    float min;
    float rad;
    float total_rad;
    int check_flag;
    sceVu0FVECTOR tg_pos;
    sceVu0FVECTOR npos;
    classCHARACTER *pChar;

    if (now_rad <= 0.0f) {
        return 0;
    }
    pWork = mpSpot_work_tag;
    min = 3.40282347e+38f;
    for (pTg = 0; pWork; pWork = pWork->pNext) {
        if ((int)pWork->pChar == now_id) {
            continue;
        }
        check_flag = 1;
        if (!pWork->all_check_flag) {
            pChar = pWork->pChar;
            if (pChar) {
                switch (pChar->mGroup) {
                case 0:
                case 1:
                case 2:
                    if (!(char_grp_bit & (1 << pChar->mChar_grp))) {
                        check_flag = 0;
                    }
                    break;
                }
            }
        }
        if (!check_flag) {
            continue;
        }
        npos[0] = pWork->pos_x;
        npos[1] = pWork->pos_y;
        npos[2] = pWork->pos_z;
        npos[3] = 1.0f;
        total_rad = pWork->rad + now_rad;
        if (!(ABS(npos[0] - now_pos[0]) <= total_rad &&
              ABS(npos[1] - now_pos[1]) <= total_rad &&
              ABS(npos[2] - now_pos[2]) <= total_rad)) {
            continue;
        }
        dd = Vu0_distance(now_pos, npos);
        rad = pWork->rad;
        {
            OBSTRUCT_WORK *pObs = mpObstruct_work_tag;
            while (pObs) {
                if (Cube_cross_check(pObs->mat, pObs->size, now_pos, npos, 0)) {
                    rad = 0.0f;
                    break;
                }
                pObs = pObs->pNext;
            }
        }
        if (rad > 0.0f && dd < rad + now_rad && min > dd) {
            pTg = pWork;
            sceVu0CopyVector(tg_pos, npos);
            min = dd;
        }
    }
    if (!pTg) {
        return 0;
    }
    sceVu0CopyVector(spot_pos, tg_pos);
    return 1;
}

#endif
