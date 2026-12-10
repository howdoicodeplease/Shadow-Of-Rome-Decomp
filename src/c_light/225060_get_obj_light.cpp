// Recovered from c_light.cpp: get_obj_light at 0x225060, 1056 bytes.
// fable2 clean C

// Recovered from c_light.cpp: get_obj_light at 0x225060, 1056 bytes.
// classLIGHT::get_obj_light: picks the lights for an object at pos. Lights
// of the asked groups that are "cover" lights (attr bit 1) only add to the
// darkness value; the others get a priority from their distance and go in
// the destination list, which keeps the four nearest. Returns 1 - cover.

#ifndef RECOVERED_GET_OBJ_LIGHT_CPP
#define RECOVERED_GET_OBJ_LIGHT_CPP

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
    float m5c;
};

struct LIGHT_LIST {
    unsigned int num;
    LIGHT_HDR *pLight[32];
};

enum LIGHT_GROUP { LIGHT_GROUP_0 };

class classLIGHT {
public:
    float get_obj_light(LIGHT_LIST *pDst, LIGHT_LIST *pSrc, float *pos, LIGHT_GROUP group);
};

extern "C" float Vu0_vector_length(float *);

float classLIGHT::get_obj_light(LIGHT_LIST *pDst, LIGHT_LIST *pSrc, float *pos, LIGHT_GROUP group)
{
    float cover_rate;
    unsigned int i;
    LIGHT_HDR *phdr;
    unsigned int j;
    LIGHT_HDR *t;

    cover_rate = 0.0f;
    for (i = 0; i < pSrc->num; i++) {
        phdr = pSrc->pLight[i];
        if (phdr->attr & 0x21)
            continue;
        if (!(phdr->group & (unsigned char)group))
            continue;
        switch (phdr->id) {
        case 1:
            if (phdr->attr & 2) {
                if (cover_rate < phdr->intensity)
                    cover_rate = phdr->intensity;
                continue;
            }
            phdr->pri = (phdr->pri & 0xff000000) | 1;
            break;
        case 2: {
            LIGHT_POINT *pwk = (LIGHT_POINT *)phdr;
            float dist;
            float rate;

            sceVu0SubVector(pwk->vec, pwk->pos, pos);
            dist = Vu0_vector_length(pwk->vec);
            if (!(dist <= pwk->range))
                continue;
            if (phdr->attr & 2) {
                dist -= pwk->m14;
                if (dist <= 0.0f)
                    rate = pwk->intensity;
                else
                    rate = pwk->intensity * (1.0f - dist * pwk->m10);
                if (cover_rate < rate)
                    cover_rate = rate;
                continue;
            }
            phdr->pri = (phdr->pri & 0xff000000) | ((unsigned int)dist ^ 0xffffff);
            pwk->vec[3] = dist;
            break;
        }
        case 3: {
            LIGHT_SPOT *pwk = (LIGHT_SPOT *)phdr;
            float dist;
            float a;
            float rate;

            sceVu0SubVector(pwk->vec, pwk->pos, pos);
            dist = Vu0_vector_length(pwk->vec);
            if (!(dist <= pwk->range))
                continue;
            sceVu0Normalize(pwk->vec, pwk->vec);
            a = sceVu0InnerProduct(pwk->vec, pwk->dir);
            if (a < pwk->m58)
                continue;
            if (phdr->attr & 2) {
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
                continue;
            }
            phdr->pri = (phdr->pri & 0xff000000) | ((unsigned int)dist ^ 0xffffff);
            pwk->vec[3] = dist;
            pwk->m5c = a;
            break;
        }
        default:
            continue;
        }
        for (j = 0; j < pDst->num; j++) {
            if (pDst->pLight[j]->pri < phdr->pri) {
                t = pDst->pLight[j];
                pDst->pLight[j] = phdr;
                phdr = t;
            }
        }
        if (pDst->num < 4) {
            pDst->pLight[pDst->num++] = phdr;
        }
    }
    if (cover_rate >= 1.0f)
        return 0.0f;
    return 1.0f - cover_rate;
}

#endif
