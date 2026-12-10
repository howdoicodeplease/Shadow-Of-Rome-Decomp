// Recovered from c_adj_scr.cpp: Adj_scr_grid_bit_get at 0x153390, 356 bytes.
// Adj_scr_grid_bit_get: first try

// Recovered from c_adj_scr.cpp: Adj_scr_grid_bit_get at 0x153390, 356 bytes.
// Builds, for each axis, a bit mask of the grid cells that the box
// [pos_min, pos_max] covers. The box is first clipped to the manager's
// bounds; each end is turned into a cell index (div_rad wide cells,
// clamped to 0..div_num-1) and the mask keeps the bits from the low cell
// up to the high cell.

#ifndef RECOVERED_ADJ_SCR_GRID_BIT_GET_CPP
#define RECOVERED_ADJ_SCR_GRID_BIT_GET_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN {
public:
    float mMin[4];                  // +0x0
    float mMax[4];                  // +0x10
};

void Adj_scr_grid_bit_get(classADJ_SCR_MAN *pManager, float *pos_min, float *pos_max, int div_num, float *div_rad, unsigned int *pGrid)
{
    int i;
    int d0;
    unsigned int bit_lo;
    unsigned int bit_hi;
    sceVu0FVECTOR grid_min;
    sceVu0FVECTOR grid_max;

    sceVu0CopyVector(grid_min, pos_min);
    sceVu0CopyVector(grid_max, pos_max);
    for (i = 0; i < 3; i++) {
        if (grid_min[i] < pManager->mMin[i]) {
            grid_min[i] = pManager->mMin[i];
        }
        if (!(grid_max[i] <= pManager->mMax[i])) {
            grid_max[i] = pManager->mMax[i];
        }
        d0 = (int)((grid_min[i] - pManager->mMin[i]) / div_rad[i]);
        if (d0 < 0) {
            d0 = 0;
        }
        if (d0 >= div_num) {
            d0 = div_num - 1;
        }
        bit_lo = ~((1 << d0) - 1);
        d0 = (int)((grid_max[i] - pManager->mMin[i]) / div_rad[i]);
        if (d0 < 0) {
            d0 = 0;
        }
        if (d0 >= div_num) {
            d0 = div_num - 1;
        }
        bit_hi = (1 << (d0 + 1)) - 1;
        pGrid[i] = bit_hi & bit_lo;
    }
}

#endif
