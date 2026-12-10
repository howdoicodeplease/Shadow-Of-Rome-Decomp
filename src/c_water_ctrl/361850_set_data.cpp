// Recovered from c_water_ctrl.cpp: set_data at 0x361850, 656 bytes.

#ifndef RECOVERED_SET_DATA_CPP
#define RECOVERED_SET_DATA_CPP

// Recovered from c_water_ctrl.cpp: classWATER_CTRL::set_data at 0x361850, 656 bytes.
// Loads water control data: checks the version (1) and the "WTR" id, frees
// every control work set up before, then creates one work per entry, copying
// its control shapes, path data and the surface definition into it. Finally
// refreshes each surface's parameters and mesh. Returns 1 on success.

#include "include/vu0.h"

struct WATER_PARAM {
    float _pad_0;
    float distortion;
    float light_power;
    float specular_power;
    unsigned long alpha;
    unsigned int tex_kind;
    unsigned char tex_no;
    unsigned char clut_no;
    unsigned short reserved;
    unsigned int base_color;
    float param[3];
    sceVu0IVECTOR gif_tag_ex;
    sceVu0FMATRIX tex_matrix;
};

struct WATER_PARAM_TBL {
    WATER_PARAM param[4];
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
    WATER_PARAM_TBL param;
};

class classWATER_SURFACE {
public:
    WATER_DEFINE mDefine_tbl;
    void param_update();
};

class classWATER {
public:
    void delete_water(classWATER_SURFACE *pWater);
};

class classHEAP {
public:
    void free(void *p);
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

struct WATER_CTRL_SHAPE_TBL {
    WATER_CTRL_SHAPE shape[16];
};

struct WATER_CTRL_PATH_TBL {
    unsigned int path[64];
};

struct WATER_CTRL_WORK {
    classWATER_SURFACE *pwsf;
    WATER_CTRL_SHAPE_TBL shape;
    WATER_CTRL_PATH_TBL path;
};

struct WATER_CTRL_DATA {
    unsigned int _pad_0;
    WATER_CTRL_SHAPE_TBL shape;
    WATER_CTRL_PATH_TBL path;
    WATER_DEFINE define;
};

struct WATER_CTRL_DATA_HDR {
    unsigned int id;
    unsigned int version;
    unsigned int num;
    unsigned int _pad_c;
    WATER_CTRL_DATA data[1];
};

class classWATER_CTRL {
public:
    WATER_CTRL_WORK *mpWork[16];
    unsigned char set_data(WATER_CTRL_DATA_HDR *pHdr);
    WATER_CTRL_WORK *create();
    void update_mesh(WATER_CTRL_WORK *pWork);
    inline void release(WATER_CTRL_WORK *pWork);
};

extern char DAT_004a2030[];
extern char DAT_004a2060[];
extern classWATER DAT_005558a0;
extern classHEAP DAT_004bd6c0;
extern "C" int printf(const char *, ...);

inline void classWATER_CTRL::release(WATER_CTRL_WORK *pWork)
{
    unsigned int j;

    if (pWork != 0) {
        DAT_005558a0.delete_water(pWork->pwsf);
        for (j = 0; j < 16; j++) {
            if (mpWork[j] == pWork) {
                mpWork[j] = 0;
            }
        }
        DAT_004bd6c0.free(pWork);
    }
}

unsigned char classWATER_CTRL::set_data(WATER_CTRL_DATA_HDR *pHdr)
{
    unsigned int k;
    unsigned int i;
    WATER_CTRL_WORK *pinfo;

    if (pHdr->version != 1) {
        printf(DAT_004a2030); // "classWATER_CTRL::Invalid data version.\n"
        return 0;
    }
    if (pHdr->id != 0x525457) {
        printf(DAT_004a2060); // "classWATER_CTRL::Invalid data format.\n"
        return 0;
    }
    {
        for (k = 0; k < 16; k++) {
            if (mpWork[k] != 0) {
                release(mpWork[k]);
            }
        }
    }
    for (i = 0; i < pHdr->num; i++) {
        WATER_DEFINE *pDst;
        pinfo = create();
        pinfo->path = pHdr->data[i].path;
        pinfo->shape = pHdr->data[i].shape;
        pDst = &pinfo->pwsf->mDefine_tbl;
        pDst->disp_lv = pHdr->data[i].define.disp_lv;
        pDst->pri = pHdr->data[i].define.pri;
        pDst->active = pHdr->data[i].define.active;
        pDst->path_num = pHdr->data[i].define.path_num;
        pDst->min_pos_x = pHdr->data[i].define.min_pos_x;
        pDst->min_pos_z = pHdr->data[i].define.min_pos_z;
        pDst->max_pos_x = pHdr->data[i].define.max_pos_x;
        pDst->max_pos_z = pHdr->data[i].define.max_pos_z;
        pDst->height = pHdr->data[i].define.height;
        pDst->influence = pHdr->data[i].define.influence;
        pDst->min_height = pHdr->data[i].define.min_height;
        pDst->max_height = pHdr->data[i].define.max_height;
        pDst->decline_rate = pHdr->data[i].define.decline_rate;
        pDst->x_div_num = pHdr->data[i].define.x_div_num;
        pDst->z_div_num = pHdr->data[i].define.z_div_num;
        pDst->reserved = pHdr->data[i].define.reserved;
        pDst->param = pHdr->data[i].define.param;
    }
    {
        unsigned int m;
        for (m = 0; m < 16; m++) {
            if (mpWork[m] != 0) {
                mpWork[m]->pwsf->param_update();
                update_mesh(mpWork[m]);
            }
        }
    }
    return 1;
}

#endif
