// Recovered from c_light.cpp: get_cover_rate at 0x225480, 768 bytes.
// small clean C

// classLIGHT::get_cover_rate  0x225480  (768 bytes)
// How dark pos is: finds the light area cell under pos (cell 0 when outside
// the grid), takes the strongest light of that cell's list that is enabled
// (attr bit 1 set, bit 0 clear): ambient lights by intensity, point lights
// by distance falloff, spot lights by distance and cone falloff; returns
// 1 - that, or 0 when fully lit.

#ifndef RECOVERED_GET_COVER_RATE_CPP
#define RECOVERED_GET_COVER_RATE_CPP

#include "include/vu0.h"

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
    unsigned char _pad_0[3204];
    LIGHT_AREA_DATA *mpArea_data; // +0xc84
    float get_cover_rate(float *pos);
};

extern "C" float Vu0_vector_length(float *);

float classLIGHT::get_cover_rate(float *pos)
{
    float cover_rate;
    LIGHT_AREA *pArea;
    int ax;
    int ay;
    LIGHT_LIST *pSrc;
    unsigned int i;
    LIGHT_HDR *phdr;

    cover_rate = 0.0f;
    if (!mpArea_data)
        return cover_rate;
    pArea = mpArea_data->pArea;
    ax = (int)(pArea->sx * (pos[0] - pArea->x0));
    ay = (int)(pArea->sz * (pos[2] - pArea->z0));
    if (ax >= 0 && ax < pArea->nx && ay >= 0 && ay < pArea->nz)
        pSrc = pArea->pList[ax + ay * pArea->nx];
    else
        pSrc = pArea->pList[0];
    for (i = 0; i < pSrc->num; i++) {
        phdr = pSrc->pLight[i];
        if (!(phdr->attr & 2) || (phdr->attr & 1))
            continue;
        switch (phdr->id) {
        case 1:
            if (cover_rate < phdr->intensity)
                cover_rate = phdr->intensity;
            break;
        case 2: {
            LIGHT_POINT *pwk = (LIGHT_POINT *)phdr;
            float dist;
            float rate;

            sceVu0SubVector(pwk->vec, pwk->pos, pos);
            dist = Vu0_vector_length(pwk->vec);
            if (dist <= pwk->range) {
                dist -= pwk->m14;
                if (dist <= 0.0f)
                    rate = pwk->intensity;
                else
                    rate = pwk->intensity * (1.0f - dist * pwk->m10);
                if (cover_rate < rate)
                    cover_rate = rate;
            }
            break;
        }
        case 3: {
            LIGHT_SPOT *pwk = (LIGHT_SPOT *)phdr;
            float dist;
            float a;
            float rate;

            sceVu0SubVector(pwk->vec, pwk->pos, pos);
            dist = Vu0_vector_length(pwk->vec);
            if (dist <= pwk->range) {
                sceVu0Normalize(pwk->vec, pwk->vec);
                a = sceVu0InnerProduct(pwk->vec, pwk->dir);
                if (a < pwk->m58)
                    break;
                dist -= pwk->m14;
                if (dist <= 0.0f)
                    rate = 1.0f;
                else
                    rate = 1.0f - dist * pwk->m10;
                if (a < pwk->m54)
                    rate *= 1.0f - pwk->m50 * (a - pwk->m54);
                rate *= pwk->intensity;
                if (cover_rate < rate)
                    cover_rate = rate;
            }
            break;
        }
        }
    }
    if (cover_rate >= 1.0f)
        return 0.0f;
    return 1.0f - cover_rate;
}

#endif
