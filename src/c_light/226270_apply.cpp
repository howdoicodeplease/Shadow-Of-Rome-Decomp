// Recovered from c_light.cpp: apply at 0x226270, 388 bytes.

#ifndef RECOVERED_APPLY_CPP
#define RECOVERED_APPLY_CPP

// Recovered from c_light.cpp: classLIGHT::apply at 0x226270, 388 bytes.
// Applies the scene lights to a model. Without lights, or when the model
// has attribute bit 2 (unlit) set, it resets the model's lights and returns 0.
// Otherwise it fetches the light directions and colours for the model's
// position, moves the brightest light into slot 0, and loads both matrices
// into the model. Returns the number of lights.

#ifndef RECOVERED_LIGHT_APPLY_CPP
#define RECOVERED_LIGHT_APPLY_CPP

#include "include/vu0.h"

enum LIGHT_GROUP { LIGHT_GROUP_0 };

class classMODEL_BASE {
public:
    unsigned int mAttribute;        // +0x0
    unsigned char _pad_4[0x8c];
    float (*mpWmat)[4];             // +0x90
    unsigned char _pad_94[0xb0];
    float mCover_rate;              // +0x144

    void light_init(void);
    void update_lc(float (*Mat)[4]);
    void update_lv(float (*Mat)[4]);
};

class classMODEL : public classMODEL_BASE {
};

struct LIGHT_EXT {
    unsigned char _pad_0[0x14];
    unsigned int mNum;              // +0x14
};

class classLIGHT {
public:
    unsigned char _pad_0[0xc00];
    unsigned int mNum;              // +0xc00
    unsigned char _pad_c04[0x80];
    LIGHT_EXT *mpExt;               // +0xc84

    unsigned int get_light_matrix(float *pos, float (*dir)[4], float (*col)[4], LIGHT_GROUP group, float *pCover_rate);
    unsigned int apply(classMODEL *pMod, LIGHT_GROUP group);
};

unsigned int classLIGHT::apply(classMODEL *pMod, LIGHT_GROUP group)
{
    sceVu0FMATRIX lv;
    sceVu0FMATRIX lc;
    unsigned int num;
    unsigned int t;
    float m;
    unsigned int i;
    sceVu0FVECTOR tmp;

    if ((mpExt != 0 ? mpExt->mNum + mNum : mNum) == 0 || (pMod->mAttribute & 4)) {
        pMod->light_init();
        return 0;
    }
    num = get_light_matrix(pMod->mpWmat[3], lv, lc, group, &pMod->mCover_rate);
    t = 0;
    m = 0.0f;
    for (i = 0; i < 4; i++) {
        if (m < lc[i][3]) {
            m = lc[i][3];
            t = i;
        }
    }
    if (t != 0) {
        sceVu0CopyVector(tmp, lc[0]);
        sceVu0CopyVector(lc[0], lc[t]);
        sceVu0CopyVector(lc[t], tmp);
        sceVu0CopyVector(tmp, lv[0]);
        sceVu0CopyVector(lv[0], lv[t]);
        sceVu0CopyVector(lv[t], tmp);
    }
    sceVu0TransposeMatrix(lv, lv);
    pMod->update_lc(lc);
    pMod->update_lv(lv);
    return num;
}

#endif

#endif
