// Recovered from c_light.cpp: apply at 0x225f10, 852 bytes.
// classLIGHT::apply: light list to colour/direction matrices (from group3 draft)

#ifndef RECOVERED_APPLY_CPP
#define RECOVERED_APPLY_CPP

// Recovered from c_light.cpp: classLIGHT::apply at 0x225f10, 852 bytes.
// Gathers the lights touching a model (scene list plus the extra list),
// packs up to four colours and directions into matrices and hands them to
// the model. Started from group3's draft (build/group3/225f10).

#include "include/vu0.h"

struct LIGHT {
    unsigned char _pad_0[8];
    unsigned int mColor;            // +0x08
    float mIntensity;               // +0x0c
    float mRange;                   // +0x10
    unsigned char _pad_14[4];
    float mAlpha;                   // +0x18
    unsigned char _pad_1c[4];
    float mDir[3];                  // +0x20
};

struct LIGHT_LIST {
    unsigned int mNum;
    LIGHT *mpLight[32];
};

class classMODEL_SCR {
public:
    unsigned int mAttribute;
    void light_init(void);
    void update_lc(float (*Mat)[4]);
    void update_lv(float (*Mat)[4]);
};

struct LIGHT_EXT {
    unsigned char _pad_0[0x14];
    LIGHT_LIST mList;               // +0x14
};

class classLIGHT {
public:
    unsigned char _pad_0[0xc00];
    LIGHT_LIST mList;               // +0xc00
    LIGHT_EXT *mpExt;               // +0xc84

    void get_scr_light(LIGHT_LIST *, LIGHT_LIST *);
    unsigned int apply(classMODEL_SCR *pScr);
};

unsigned int classLIGHT::apply(classMODEL_SCR *pScr)
{
    unsigned int i;
    unsigned int j;
    LIGHT *pLight;

    if ((mpExt != 0 ? mpExt->mList.mNum + mList.mNum : mList.mNum) == 0 || (pScr->mAttribute & 4)) {
        pScr->light_init();
        return 0;
    }
    LIGHT_LIST list = {0};
    sceVu0FMATRIX lc;
    sceVu0FMATRIX lv;
    if (mList.mNum) get_scr_light(&list, &mList);
    if (mpExt) get_scr_light(&list, &mpExt->mList);
    for (i = 0; i < list.mNum; i++) {
        pLight = list.mpLight[i];
        sceVu0FVECTOR col = {0.0f};
        col[0] = (float)(pLight->mColor & 0xff);
        col[1] = (float)((pLight->mColor >> 8) & 0xff);
        col[2] = (float)((pLight->mColor >> 16) & 0xff);
        sceVu0ScaleVector(lc[i], col, pLight->mIntensity * (1.0f / 255.0f));
        lv[0][i] = pLight->mDir[0];
        lv[1][i] = pLight->mDir[1];
        lv[2][i] = pLight->mDir[2];
        lv[3][i] = pLight->mRange * pLight->mRange;
        lc[i][3] = pLight->mAlpha;
    }
    for (j = list.mNum; j < 4; j++) {
        lc[j][0] = 0.0f;
        lc[j][1] = 0.0f;
        lc[j][2] = 0.0f;
    }
    pScr->update_lc(lc);
    pScr->update_lv(lv);
    return list.mNum;
}

#endif
