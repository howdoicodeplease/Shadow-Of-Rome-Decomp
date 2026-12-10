// Recovered from c_light.cpp: get_light_matrix at 0x225780, 1932 bytes.
// classLIGHT::get_light_matrix; local aggregates zero-initialised with = {0} (MWCC's byte-clear loop), second i in its own block; clean C, no pragmas

// classLIGHT::get_light_matrix at 0x225780 (c_light.cpp)
// Collects the lights that reach pos (the global list, then the area cell's
// list), and fills the light direction and colour matrices for them.

#ifndef RECOVERED_GET_LIGHT_MATRIX_CPP
#define RECOVERED_GET_LIGHT_MATRIX_CPP

#include "include/vu0.h"

enum LIGHT_GROUP { LIGHT_GROUP_0 };

struct LIGHT_HDR {
    unsigned char id : 3;
    unsigned char group : 5;
    unsigned char attr;
    unsigned char color_no;
    unsigned char shadow_no;
    unsigned int pri;
    unsigned int color;
    float intensity;
};

struct LIGHT_INFINITE : LIGHT_HDR {
    sceVu0FVECTOR dir;              // +0x10
};

struct LIGHT_POINT : LIGHT_HDR {
    float m10;
    float m14;
    float range;                    // +0x18
    float m1c;
    sceVu0FVECTOR pos;              // +0x20
    sceVu0FVECTOR vec;              // +0x30
};

struct LIGHT_SPOT : LIGHT_HDR {
    float m10;
    float m14;
    float range;                    // +0x18
    float m1c;
    sceVu0FVECTOR pos;              // +0x20
    sceVu0FVECTOR dir;              // +0x30
    sceVu0FVECTOR vec;              // +0x40
    float m50;
    float m54;
    float m58;
    float m5c;
};

struct LIGHT_LIST {
    unsigned int num;
    LIGHT_HDR *pLight[32];
};

struct LIGHT_AREA {
    float x0;
    float z0;
    float sx;
    float sz;
    int nx;
    int nz;
    LIGHT_LIST *pList[1];
};

struct LIGHT_AREA_DATA {
    unsigned char _pad_0[8];
    LIGHT_AREA *pArea;              // +0x8
};

class classLIGHT {
public:
    unsigned char _pad_0[3072];
    LIGHT_LIST mList;               // +0xc00
    LIGHT_AREA_DATA *mpArea_data;   // +0xc84
    float get_obj_light(LIGHT_LIST *pDst, LIGHT_LIST *pSrc, float *pos, LIGHT_GROUP group);
    unsigned int get_light_matrix(float *pos, float (*dir)[4], float (*col)[4], LIGHT_GROUP group, float *pCover_rate);
};

unsigned int classLIGHT::get_light_matrix(float *pos, float (*dir)[4], float (*col)[4], LIGHT_GROUP group, float *pCover_rate)
{
    float cover_rate = 1.0f;
    LIGHT_LIST dst = {0};
    LIGHT_AREA *pArea;
    int ax;
    int ay;
    LIGHT_LIST *pList;
    unsigned int i;
    LIGHT_HDR *phdr;

    if (mList.num)
        cover_rate = get_obj_light(&dst, &mList, pos, group);
    if (mpArea_data) {
        pArea = mpArea_data->pArea;
        ax = (int)(pArea->sx * (pos[0] - pArea->x0));
        ay = (int)(pArea->sz * (pos[2] - pArea->z0));
        if (ax >= 0 && ax < pArea->nx && ay >= 0 && ay < pArea->nz)
            pList = pArea->pList[ax + ay * pArea->nx];
        else
            pList = pArea->pList[0];
        cover_rate = get_obj_light(&dst, pList, pos, group);
    }
    if (pCover_rate)
        *pCover_rate = cover_rate;
    for (i = 0; i < dst.num; i++) {
        phdr = dst.pLight[i];
        switch (phdr->id) {
        case 1: {
            LIGHT_INFINITE *pwk = (LIGHT_INFINITE *)phdr;
            float intensity;

            sceVu0ScaleVector(dir[i], pwk->dir, pwk->dir[3]);
            sceVu0FVECTOR color = {0};
            color[0] = (float)(phdr->color & 0xff);
            color[1] = (float)((phdr->color >> 8) & 0xff);
            color[2] = (float)((phdr->color >> 16) & 0xff);
            intensity = (1.0f / 255.0f) * (cover_rate * phdr->intensity);
            sceVu0ScaleVector(col[i], color, intensity);
            col[i][3] = intensity * pwk->dir[3];
            dir[i][3] = 1.0f - pwk->dir[3];
            break;
        }
        case 2: {
            LIGHT_POINT *pwk = (LIGHT_POINT *)phdr;
            float dist;
            float rate;
            float intensity;

            dist = pwk->vec[3] - pwk->m14;
            if (dist <= 0.0f)
                rate = 1.0f;
            else
                rate = 1.0f - dist * pwk->m10;
            sceVu0Normalize(dir[i], pwk->vec);
            sceVu0ScaleVector(dir[i], dir[i], pwk->m1c);
            sceVu0FVECTOR color = {0};
            color[0] = (float)(phdr->color & 0xff);
            color[1] = (float)((phdr->color >> 8) & 0xff);
            color[2] = (float)((phdr->color >> 16) & 0xff);
            intensity = (1.0f / 255.0f) * (phdr->intensity * (rate * cover_rate));
            sceVu0ScaleVector(col[i], color, intensity);
            col[i][3] = intensity * pwk->m1c;
            dir[i][3] = 1.0f - pwk->m1c;
            break;
        }
        case 3: {
            LIGHT_SPOT *pwk = (LIGHT_SPOT *)phdr;
            float dist;
            float rate;
            float a;
            float intensity;

            dist = pwk->vec[3] - pwk->m14;
            if (dist <= 0.0f)
                rate = 1.0f;
            else
                rate = 1.0f - dist * pwk->m10;
            a = pwk->m5c;
            if (a < pwk->m54)
                rate *= 1.0f - pwk->m50 * (a - pwk->m54);
            sceVu0ScaleVector(dir[i], pwk->vec, pwk->m1c);
            sceVu0FVECTOR color = {0};
            color[0] = (float)(phdr->color & 0xff);
            color[1] = (float)((phdr->color >> 8) & 0xff);
            color[2] = (float)((phdr->color >> 16) & 0xff);
            intensity = (1.0f / 255.0f) * (phdr->intensity * (rate * cover_rate));
            sceVu0ScaleVector(col[i], color, intensity);
            col[i][3] = intensity * pwk->m1c;
            dir[i][3] = 1.0f - pwk->m1c;
            break;
        }
        }
    }
    {
        unsigned int i;

        for (i = dst.num; i < 4; i++) {
            col[i][0] = 0.0f;
            col[i][1] = 0.0f;
            col[i][2] = 0.0f;
            col[i][3] = 0.0f;
        }
    }
    return dst.num;
}

#endif
