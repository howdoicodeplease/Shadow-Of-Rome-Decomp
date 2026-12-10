// Recovered from c_enemy_man.cpp: density_check at 0x1d1f10, 536 bytes.
// big10 clean C

#ifndef RECOVERED_DENSITY_CHECK_CPP
#define RECOVERED_DENSITY_CHECK_CPP

// classENEMY_MAN::density_check  0x1d1f10  (536 bytes)
// from c_enemy_man.cpp.  Counts the enemies of each density grid cell into
// the current half of a double buffer; once a second it sums each occupied
// cell's neighbourhood from the last count and asks crowded enemies to move
// away.

struct EM_DENSITY_WORK {
    float x;                        // +0x0
    float z;                        // +0x4
    signed char mCount[2];          // +0x8
    signed char mSum;               // +0xa
    unsigned char mOn_route;        // +0xb
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x1c8];
    signed char mDensity_check_flag; // +0x1c8
    signed char mDensity_side;      // +0x1c9
    short mDensity_check_timer;     // +0x1ca
    signed char mDensity_limit;     // +0x1cc
    unsigned char _pad_1cd[0x214 - 0x1cd];
    short mDensity_grid_num_x;      // +0x214
    short mDensity_grid_num_z;      // +0x216
    EM_DENSITY_WORK * mpDensity;    // +0x218
    void density_check(void);
    int density_away_req_check(EM_DENSITY_WORK *pDens);
    inline EM_DENSITY_WORK * density_work_get(int x, int z)
    {
        if (mpDensity == 0) return 0;
        if (x < 0 || x >= mDensity_grid_num_x || z < 0 || z >= mDensity_grid_num_z) return 0;
        return (mpDensity + z * mDensity_grid_num_x) + x;
    }
};

void classENEMY_MAN::density_check(void)
{
    EM_DENSITY_WORK * pDens;
    int x;
    int z;
    int x0;
    int z0;
    int check_ok;

    check_ok = 0;
    if (!mDensity_check_flag || !mpDensity)
        return;
    if (--mDensity_check_timer < 0) {
        check_ok = 1;
        mDensity_check_timer = 60;
    }
    mDensity_side ^= 1;
    pDens = mpDensity;
    for (z = 0; z < mDensity_grid_num_z; z++) {
        for (x = 0; x < mDensity_grid_num_x; x++, pDens++) {
            pDens->mCount[mDensity_side] = 0;
            if (!check_ok)
                continue;
            pDens->mSum = 0;
            if (!pDens->mCount[mDensity_side ^ 1])
                continue;
            for (z0 = z - 1; z0 <= z + 1; z0++) {
                for (x0 = x - 1; x0 < x + 1; x0++) {
                    EM_DENSITY_WORK * p = density_work_get(x0, z0);
                    if (p)
                        pDens->mSum += p->mCount[mDensity_side ^ 1];
                }
            }
            if (pDens->mSum > mDensity_limit) {
                if (density_away_req_check(pDens))
                    return;
            }
        }
    }
}

#endif
