// Recovered from c_water_ctrl.cpp: get_water at 0x361630, 532 bytes.

#ifndef RECOVERED_GET_WATER_CPP
#define RECOVERED_GET_WATER_CPP

// Recovered from c_water_ctrl.cpp: classWATER_CTRL::get_water at 0x361630, 532 bytes.
// Finds the active water surface under a position: the position must lie
// inside the surface's bounds and inside one of its control shapes (circles
// or boxes around the surface centre) whose hit type allows it. Among the
// candidates it returns the one whose height is nearest to the position, and
// only if that is within 100 units.

#include "include/vu0.h"

struct WATER_DEFINE {
    unsigned char disp_lv;
    unsigned char pri;
    unsigned char active;
    signed char path_num;
    float min_pos_x;
    float min_pos_z;
    float max_pos_x;
    float max_pos_z;
    float height;
};

class classWATER_SURFACE {
public:
    WATER_DEFINE mDefine_tbl;
};

struct WATER_CTRL_SHAPE {
    unsigned char type;
    unsigned char hit;
    unsigned char _pad_2[2];
    float x;
    float z;
    float r;
    float w;
    float d;
};

struct WATER_CTRL_WORK {
    classWATER_SURFACE *pwsf;
    WATER_CTRL_SHAPE shape[16];
};

extern "C" float fabsf(float);

class classWATER_CTRL {
public:
    WATER_CTRL_WORK *mpWork[16];
    classWATER_SURFACE * get_water(float * pos);
};

classWATER_SURFACE * classWATER_CTRL::get_water(float * pos)
{
    float mem_dh;
    classWATER_SURFACE * pwsf;
    unsigned int i;
    float wcx;
    float wcz;
    unsigned char hit;
    unsigned int j;
    WATER_CTRL_SHAPE * ps;
    float cx;
    float cz;
    float dx;
    float dz;
    float dh;

    mem_dh = 100.0f;
    pwsf = 0;
    for (i = 0; i < 16; i++) {
        if (mpWork[i] == 0) continue;
        WATER_DEFINE *pdef = &mpWork[i]->pwsf->mDefine_tbl;
        if (!pdef->active) continue;
        if (pos[0] <= pdef->min_pos_x || !(pos[0] < pdef->max_pos_x)) continue;
        if (pos[2] <= pdef->min_pos_z || !(pos[2] < pdef->max_pos_z)) continue;
        wcx = 0.5f * (pdef->max_pos_x + pdef->min_pos_x);
        wcz = 0.5f * (pdef->max_pos_z + pdef->min_pos_z);
        hit = 0;
        for (j = 0; j < 16; j++) {
            ps = &mpWork[i]->shape[j];
            if (ps->type == 0) continue;
            cx = ps->x + wcx;
            cz = ps->z + wcz;
            if (ps->type == 1) {
                dx = cx - pos[0];
                dz = cz - pos[2];
                if (dx * dx + dz * dz < ps->r * ps->r) {
                    if (ps->hit == 0 || ps->hit == 2) {
                        hit = 1;
                    } else {
                        hit = 0;
                    }
                }
            }
            if (ps->type == 2) {
                if (!(pos[0] <= cx - ps->w) && pos[0] < cx + ps->w &&
                    !(pos[2] <= cz - ps->d) && pos[2] < cz + ps->d) {
                    if (ps->hit == 0 || ps->hit == 2) {
                        hit = 1;
                    } else {
                        hit = 0;
                    }
                }
            }
        }
        if (hit) {
            dh = fabsf(pdef->height - pos[1]);
            if (mem_dh > dh) {
                mem_dh = dh;
                pwsf = mpWork[i]->pwsf;
            }
        }
    }
    return pwsf;
}

#endif
