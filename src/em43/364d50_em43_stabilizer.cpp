// Recovered from em43.cpp: em43_stabilizer at 0x364d50, 828 bytes.
// em43_stabilizer

#ifndef RECOVERED_EM43_STABILIZER_CPP
#define RECOVERED_EM43_STABILIZER_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;

struct EM43_FREE {
    unsigned char _pad_0[0x24];
    float floor_y;                  // +0x24
    unsigned char _pad_28[0x60 - 0x28];
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x9a0 - 0xb4];
    EM43_FREE mFree;                // +0x9a0
};

extern classADJ_SCR_LINE DAT_004bd8c0;
extern float DAT_004232f0[];

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);

static inline float SinF(short a) { return DAT_004232f0[(short)a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[((short)a + 0x400) & 0xfff]; }

signed char em43_stabilizer(classEMNPC_EX * pEm, float height, float floor_height, float spd_y_max, unsigned char div, unsigned char adj_flag)
{
    sceVu0FVECTOR pos;
    EM43_FREE * pFree;
    float check_height1;
    float check_height2;
    float spd_y;
    unsigned char result;

    pFree = &pEm->mFree;
    result = 0;
    if (div <= 0) return 0;
    sceVu0CopyVector(pos, pEm->mPos);
    pos[1] += 400.0f;
    if (floor_check_pos(&DAT_004bd8c0, pos, &check_height1)) {
        pFree->floor_y = check_height1;
        if (pEm->mPos[1] < check_height1) {
            pEm->mPos[1] = check_height1;
            return 0;
        }
        if (adj_flag & 4) {
            sceVu0CopyVector(pos, pEm->mPos);
            pos[0] += 100.0f * SinF(pEm->mDir_y);
            pos[1] += 400.0f;
            pos[2] += 100.0f * CosF(pEm->mDir_y);
            if (floor_check_pos(&DAT_004bd8c0, pos, &check_height2)) {
                if (check_height1 < check_height2) {
                    check_height1 = check_height2;
                    div = 30;
                    if (spd_y_max < 2.0f) spd_y_max = 2.0f;
                }
            }
            if (pEm->mPos[1] < check_height1 + floor_height) {
                height = check_height1 + floor_height;
                result = 255;
            } else if (!(adj_flag & 2)) {
                spd_y_max = 0.0f;
            }
        }
    }
    spd_y_max = spd_y_max < 0.0f ? -spd_y_max : spd_y_max;
    spd_y = ABS(pEm->mPos[1] - height) / div;
    if (spd_y > spd_y_max) spd_y = spd_y_max;
    if (pEm->mPos[1] < height - 5.0f) {
        pEm->mPos[1] += spd_y;
    } else if (pEm->mPos[1] > height + 5.0f) {
        pEm->mPos[1] -= spd_y;
    } else if (result != -1) {
        result = 1;
    }
    return result;
}

#endif
