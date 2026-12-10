// Recovered from c_enemy_man.cpp: density_away_pos_search at 0x1d1950, 432 bytes.
// group2: area grid 3x3 then random start in 8-entry table

// density_away_pos_search at 0x1d1950, 432 bytes.

#ifndef RECOVERED_DENSITY_AWAY_POS_SEARCH_CPP
#define RECOVERED_DENSITY_AWAY_POS_SEARCH_CPP

#include "include/vu0.h"

struct EM_DENSITY_WORK {
    float x; // +0
    float z; // +4
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x1e0];
    sceVu0FVECTOR mArea_min;        // +0x1e0
    sceVu0FVECTOR mArea_size;       // +0x1f0
    float mRange_x;                 // +0x200
    unsigned char _pad_204[4];
    float mRange_z;                 // +0x208
    EM_DENSITY_WORK * density_away_area_get(int no);
    EM_DENSITY_WORK * density_away_pos_search(float * away_pos, float * my_pos);
};

extern signed char DAT_00437f20[][8];
extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

EM_DENSITY_WORK * classENEMY_MAN::density_away_pos_search(float * away_pos, float * my_pos)
{
    EM_DENSITY_WORK * pDens;
    int i;
    int base;
    sceVu0FVECTOR center;
    int area;
    signed char *tbl;

    sceVu0DivVector(center, mArea_size, 2.0f);
    sceVu0AddVector(center, mArea_min, center);
    area = 3;
    if (my_pos[2] < center[2] - mRange_z) area = 0;
    if (my_pos[2] > center[2] + mRange_z) {
        area = 6;
    }
    if (!(my_pos[0] < center[0] - mRange_x)) {
        area++;
        if (my_pos[0] > center[0] + mRange_x) area++;
    }
    base = RAND_STEP() & 3;
    tbl = DAT_00437f20[area];
    for (i = 0; i < 8; i++) {
        pDens = density_away_area_get(tbl[(base + i) % 8]);
        if (pDens) {
            away_pos[0] = pDens->x;
            away_pos[1] = mArea_min[1];
            away_pos[2] = pDens->z;
            return pDens;
        }
    }
    sceVu0DivVector(away_pos, mArea_size, 2.0f);
    sceVu0AddVector(away_pos, mArea_min, away_pos);
    return 0;
}

#endif
