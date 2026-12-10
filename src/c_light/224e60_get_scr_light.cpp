// Recovered from c_light.cpp: get_scr_light at 0x224e60, 512 bytes.
// group3 clean C

#ifndef RECOVERED_GET_SCR_LIGHT_CPP
#define RECOVERED_GET_SCR_LIGHT_CPP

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

struct LIGHT_LIST {
    unsigned int num;
    LIGHT_HDR *pLight[32];
};

class classLIGHT {
public:
    void get_scr_light(LIGHT_LIST *pDst, LIGHT_LIST *pSrc);
};

extern sceVu0FMATRIX DAT_004d39b0;
extern sceVu0FMATRIX DAT_004d3ab0;

extern "C" float Vu0_vector_length(float *);

void classLIGHT::get_scr_light(LIGHT_LIST *pDst, LIGHT_LIST *pSrc)
{
    sceVu0FVECTOR pos;
    sceVu0FMATRIX mat;
    unsigned int i;
    LIGHT_HDR *phdr;
    LIGHT_POINT *pwk;
    sceVu0FVECTOR tpos;
    float dist;
    unsigned int j;
    LIGHT_HDR *t;

    sceVu0InversMatrix(mat, DAT_004d39b0);
    sceVu0CopyVector(pos, mat[3]);
    for (i = 0; i < pSrc->num; i++) {
        phdr = pSrc->pLight[i];
        if (phdr->attr & 0xb) continue;
        if (phdr->id != 2) continue;
        pwk = (LIGHT_POINT *)phdr;
        Vu0CopyVectorMove(tpos, pwk->pos);
        tpos[3] = pwk->range;
        if (Vu0ViewClipFlag(DAT_004d3ab0, tpos) & 0xf0) continue;
        sceVu0SubVector(pwk->vec, pwk->pos, pos);
        dist = Vu0_vector_length(pwk->vec);
        phdr->pri = (phdr->pri & 0xff000000) | ((unsigned int)dist ^ 0xffffff);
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
}

#endif
