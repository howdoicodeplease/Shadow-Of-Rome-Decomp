// Recovered from c_snd_atr.cpp: get_sndatr_id at 0x2ffaa0, 1168 bytes.
// fable2 clean C

// Recovered from classSND_ATR::get_sndatr_id at 0x2ffaa0, 1168 bytes.
// Collects up to four sound attribute ids of the areas around a position,
// sorted by how much of the field each one covers.

#ifndef RECOVERED_GET_SNDATR_ID_CPP
#define RECOVERED_GET_SNDATR_ID_CPP

#include "include/vu0.h"

struct SNDATR_PARAM {
    unsigned char _pad_0[0x18];
    unsigned char mId;              // +0x18
    unsigned char mAttr;            // +0x19
    unsigned char _pad_1a[6];
};

struct SNDATR_HEAD {
    unsigned char _pad_0[2];
    unsigned short mNum;            // +0x02
    unsigned char _pad_4[8];
    unsigned char mDef_id;          // +0x0c
    unsigned char _pad_d[3];
};

class classSND_ATR {
public:
    SNDATR_HEAD *mpHead;            // +0x0
    int get_sndatr_id(unsigned char (*pSd_id)[4], float *pos, float field_size);
};

extern "C" int hit_size_check(classSND_ATR *, SNDATR_PARAM *, float *, float);

int classSND_ATR::get_sndatr_id(unsigned char (*pSd_id)[4], float *pos, float field_size)
{
    sceVu0FVECTOR l_size = {0.0f};
    SNDATR_HEAD *pHp;
    SNDATR_PARAM *pSp;
    int j;
    int i;
    int k;
    int cnt;
    float size;
    unsigned char def_id;
    unsigned char def_plus_flag;
    // Retail keeps def_id and def_plus_flag in 16-aligned stack slots; taking
    // their addresses reproduces that.
    unsigned char *p1 = &def_id;
    unsigned char *p2 = &def_plus_flag;

    (*pSd_id)[0] = 255;
    (*pSd_id)[1] = 255;
    (*pSd_id)[2] = 255;
    (*pSd_id)[3] = 255;

    pHp = mpHead;
    if (!pHp)
        return 0;
    pSp = (SNDATR_PARAM *)(pHp + 1);
    if (!pSp)
        return 0;

    def_id = pHp->mDef_id;
    k = 0;
    def_plus_flag = 0;

    for (cnt = 0; cnt < pHp->mNum; cnt++, pSp++) {
        if (hit_size_check(this, pSp, pos, 1.0f))
            size = hit_size_check(this, pSp, pos, field_size);
        else
            size = 0.0f;
        if (size > 0.0f) {
            if ((pSp->mAttr & 8) && def_id != 255)
                def_plus_flag = 1;
            if (pSp->mAttr & 4) {
                (*pSd_id)[0] = pSp->mId;
                (*pSd_id)[1] = 255;
                (*pSd_id)[2] = 255;
                (*pSd_id)[3] = 255;
                k = 1;
                if (def_plus_flag) {
                    (*pSd_id)[1] = def_id;
                    k++;
                }
                goto end;
            }
            if (pSp->mAttr & 2)
                size = (1.0f + 2.0f * field_size) * (1.0f + 2.0f * field_size);
            for (i = 0; i < 4; i++) {
                if (pSp->mId == (*pSd_id)[i]) {
                    size += l_size[i];
                    for (j = i; j < 3; j++) {
                        l_size[j] = l_size[j + 1];
                        (*pSd_id)[j] = (*pSd_id)[j + 1];
                    }
                    l_size[3] = 0.0f;
                    k--;
                    (*pSd_id)[3] = 255;
                    break;
                }
            }
            for (i = 0; i < 4; i++) {
                if (size >= l_size[i]) {
                    for (j = 2; j >= i; j--) {
                        l_size[j + 1] = l_size[j];
                        (*pSd_id)[j + 1] = (*pSd_id)[j];
                    }
                    l_size[i] = size;
                    k++;
                    (*pSd_id)[i] = pSp->mId;
                    break;
                }
            }
        }
    }

    if (k == 0) {
        if (def_id != 255) {
            (*pSd_id)[0] = def_id;
            k++;
        }
    }
    else if (def_plus_flag) {
        if (k == 4) {
            (*pSd_id)[3] = def_id;
        }
        else {
            (*pSd_id)[k] = def_id;
            k++;
        }
    }
end:
    return k;
}

#endif
