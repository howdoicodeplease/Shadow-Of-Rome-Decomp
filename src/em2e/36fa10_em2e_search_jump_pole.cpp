// Recovered from em2e.cpp: em2e_search_jump_pole at 0x36fa10, 748 bytes.

#ifndef RECOVERED_EM2E_SEARCH_JUMP_POLE_CPP
#define RECOVERED_EM2E_SEARCH_JUMP_POLE_CPP

// Recovered from em2e.cpp: em2e_search_jump_pole at 0x36fa10, 748 bytes.
// Picks a pole for enemy 2e to jump to among the seven pole objects still
// standing. Type 0 looks for poles within 720 units of the current pole
// (the first one found, then a coin toss for each later one), falling back
// to the previous pole when it was the only one in reach. Type 1 picks the
// pole nearest to pos. Returns the pole number, or -1 when there is none.

#include "include/vu0.h"

extern "C" float sqrtf(float);

class classOBJ_MODEL;

class classOM {
public:
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife;                    // +0x382
};

class classWORK_MAN {
public:
    classOBJ_MODEL *set_no_work_get(int type, unsigned int set_no);
};

extern unsigned int DAT_00473280[];
extern classWORK_MAN DAT_004e69e0;
extern int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

static inline unsigned char em2e_pole_alive(classOM *pOm)
{
    unsigned char ret = 1;

    if (pOm != 0) {
        if (pOm->mLife <= 0) {
            ret = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}

signed char em2e_search_jump_pole(signed char pole_no, signed char pole_no_old, float *pos, unsigned char type)
{
    classOM *pOm;
    classOM *pOm2;
    float dist;
    float dist_old;
    signed char result;
    unsigned char old_pole_flag;
    unsigned char i;

    result = -1;
    old_pole_flag = 0;
    switch (type) {
    case 0:
        if (pole_no < 0) {
            return result;
        }
        pOm = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[pole_no]);
        if (!em2e_pole_alive(pOm)) {
            return -1;
        }
        break;
    case 1:
        pole_no = -1;
        break;
    }
    dist_old = 10000.0f;
    for (i = 0; i < 7; i++) {
        if (i == pole_no) {
            continue;
        }
        pOm2 = (classOM *)DAT_004e69e0.set_no_work_get(8, DAT_00473280[i]);
        if (!em2e_pole_alive(pOm2)) {
            continue;
        }
        switch (type) {
        case 0:
            dist = sqrtf((pOm2->mPos[0] - pOm->mPos[0]) * (pOm2->mPos[0] - pOm->mPos[0])
                         + (pOm2->mPos[2] - pOm->mPos[2]) * (pOm2->mPos[2] - pOm->mPos[2]));
            if (dist < 720.0f) {
                if (i == pole_no_old) {
                    old_pole_flag = 1;
                } else if (result < 0) {
                    result = i;
                } else if (RAND() & 1) {
                    result = i;
                }
            }
            break;
        case 1:
            dist = sqrtf((pOm2->mPos[0] - pos[0]) * (pOm2->mPos[0] - pos[0])
                         + (pOm2->mPos[2] - pos[2]) * (pOm2->mPos[2] - pos[2]));
            if (dist < dist_old) {
                result = i;
                dist_old = dist;
            }
            break;
        }
    }
    if (type == 0 && result < 0 && old_pole_flag) {
        result = pole_no_old;
    }
    return result;
}

#endif
