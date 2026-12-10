// Recovered from c_water_ctrl.cpp: update_mesh at 0x361340, 752 bytes.

#ifndef RECOVERED_UPDATE_MESH_CPP
#define RECOVERED_UPDATE_MESH_CPP

// Recovered from c_water_ctrl.cpp: classWATER_CTRL::update_mesh at 0x361340, 752 bytes.
// Rebuilds a water surface's per-vertex colour and edge flags from its
// control shapes. Each layer's grid vertex starts with the layer's base
// colour (alpha cleared). A vertex inside an active shape (a circle or a box
// around the surface centre) gets the colour with alpha cleared (hit 1),
// the full base colour (hit 0), or, for the first layer, its edge flag set
// (hit 3) or reset to the left-column value (other hits).

#include "include/vu0.h"

struct WATER_PARAM {
    unsigned char _pad_0[0x20];
    unsigned int base_color;        // +0x20
    unsigned char _pad_24[0x5c];
};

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
    float influence;
    float min_height;
    float max_height;
    float decline_rate;
    unsigned short x_div_num;
    unsigned short z_div_num;
    unsigned int reserved;
    WATER_PARAM param[4];
};

struct WATER_VERTEX {
    unsigned char _pad_0[6];
    unsigned short flag;            // +0x6
};

class classWATER_SURFACE {
public:
    WATER_DEFINE mDefine_tbl;       // +0x0
    unsigned char _pad_230[0x34];
    WATER_VERTEX *mpVertex;         // +0x264
    unsigned int *mpColor[4];       // +0x268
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

struct WATER_CTRL_INFO {
    classWATER_SURFACE *pwsf;
    WATER_CTRL_SHAPE shape[16];
};

class classWATER_CTRL {
public:
    void update_mesh(WATER_CTRL_INFO *pinfo);
};

void classWATER_CTRL::update_mesh(WATER_CTRL_INFO *pinfo)
{
    classWATER_SURFACE *pws;
    WATER_DEFINE *pdf;
    unsigned int i;
    unsigned int *pdst;
    WATER_VERTEX *pvert;
    unsigned int base_color;
    float ax;
    float az;
    float wcx;
    float wcz;
    float wz;
    int z;
    float wx;
    int x;
    unsigned int k;
    unsigned int j;
    WATER_CTRL_SHAPE *ps;
    unsigned char t;
    float cx;
    float cz;
    unsigned char enable;
    float dx;
    float dz;

    pws = pinfo->pwsf;
    pdf = &pws->mDefine_tbl;
    for (i = 0; i < pdf->path_num; i++) {
        pdst = pws->mpColor[i];
        pvert = pws->mpVertex;
        if (pdst == 0) {
            return;
        }
        base_color = pdf->param[i].base_color;
        ax = (1.0f / pdf->x_div_num) * (pdf->max_pos_x - pdf->min_pos_x);
        az = (1.0f / pdf->z_div_num) * (pdf->max_pos_z - pdf->min_pos_z);
        wcx = 0.5f * (pdf->max_pos_x + pdf->min_pos_x);
        wcz = 0.5f * (pdf->max_pos_z + pdf->min_pos_z);
        for (z = 0, wz = pdf->min_pos_z; z < pdf->z_div_num; z++, wz += az) {
            for (x = 0, wx = pdf->min_pos_x; x < pdf->x_div_num; x++, wx += ax) {
                j = z * pdf->x_div_num + x;
                pdst[j] = base_color & 0xffffff;
                if (i == 0) {
                    pvert[j].flag = (x == 0);
                }
                for (k = 0; k < 16; k++) {
                    ps = &pinfo->shape[k];
                    if ((t = pinfo->shape[k].type) == 0) {
                        continue;
                    }
                    cx = ps->x + wcx;
                    cz = ps->z + wcz;
                    enable = 0;
                    if (t == 1) {
                        dx = cx - wx;
                        dz = cz - wz;
                        if (dx * dx + dz * dz < ps->r * ps->r) {
                            enable = 1;
                        }
                    } else {
                        if (wx > cx - ps->w && wx < cx + ps->w && wz > cz - ps->d && wz < cz + ps->d) {
                            enable = 1;
                        }
                    }
                    if (enable) {
                        if (ps->hit == 1) {
                            pdst[j] = base_color & 0xffffff;
                        } else if (ps->hit == 0) {
                            pdst[j] = base_color;
                        } else if (ps->hit == 3) {
                            if (i == 0) {
                                pvert[j].flag = 1;
                            }
                        } else {
                            if (i == 0) {
                                pvert[j].flag = (x == 0) ? 1 : 0;
                            }
                        }
                    }
                }
            }
        }
    }
}

#endif
