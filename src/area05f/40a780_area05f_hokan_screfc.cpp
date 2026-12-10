// Recovered from area05f.cpp: area05f_hokan_screfc at 0x40a780, 3816 bytes.

#ifndef RECOVERED_AREA05F_HOKAN_SCREFC_CPP
#define RECOVERED_AREA05F_HOKAN_SCREFC_CPP

// area05f_hokan_screfc at 0x40a780, 3816 bytes. Blends two screen-effect
// settings (gradation fog, light glare or lens flare) into the active effect
// of the same type, by the position of now_frame between st_frame and
// end_frame.

#include "include/vu0.h"

class SCREFC_MODULE;
class classSCREFC;

enum SCREFC_ID {
    SCREFC_ID_0 = 0,
    SCREFC_ID_FOG = 5,
    SCREFC_ID_GLARE = 13,
    SCREFC_ID_LENS = 14,
    SCREFC_ID_MAX = 255
};

class SCREFC_HDR {
public:
    unsigned char id;
    unsigned char displv;
    unsigned char pri;
    unsigned char active;
    unsigned short attr;
    unsigned short data_size;
    unsigned int hashcode;
    SCREFC_MODULE *pModule;
};
// class SCREFC_GRADATION_FOG, DWARF record 0xba89c6
class SCREFC_GRADATION_FOG : public SCREFC_HDR {
public:
    float start_z;
    float end_z;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned int type;
    int ___DATA_END___;
};
// class MAP, DWARF record 0xba381b
class MAP {
public:
    unsigned char alpha;
    unsigned char locate;
    unsigned char shape;
    unsigned char scale;
};
// class SHAPE, DWARF record 0xba4c38
class SHAPE {
public:
    unsigned int color[4];
    unsigned char radius[4];
    unsigned char detail;
    unsigned char aspect;
    unsigned short reserve2;
};
// class SCREFC_LENS_FLARE, DWARF record 0xba1b96
class SCREFC_LENS_FLARE : public SCREFC_HDR {
public:
    float pos[4];
    unsigned char cover[8];
    unsigned char cover_t[8];
    unsigned int cover_num;
    unsigned int cover_scale;
    unsigned int flare_num;
    MAP map[32];
    SHAPE shape[10];
    int ___DATA_END___;
};
// class SCREFC_LIGHT_GLARE, DWARF record 0xba34f9
class SCREFC_LIGHT_GLARE : public SCREFC_HDR {
public:
    float pos[4];
    unsigned int color_in;
    unsigned int color_out;
    float scale;
    unsigned int reserve1;
    unsigned int reserve2;
    unsigned char cover[16];
    unsigned char cover_t[16];
    unsigned int cover_num;
    unsigned int reserve3;
    unsigned int detail;
    unsigned int cover_scale;
    float fluctuate;
    float speed;
    float shape1;
    float shape2;
    float shape3;
    unsigned int type;
    int ___DATA_END___;
    float angle;
    unsigned char _pad1_12[12];
};



extern classSCREFC DAT_00547280;

extern "C" SCREFC_HDR *get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(classSCREFC *, SCREFC_ID, SCREFC_HDR *);
extern "C" void sceVu0ScaleVector(float *, float *, float);
extern "C" void sceVu0AddVector(float *, float *, float *);

#define LERP_TMP(c1, c2, sh)     col_temp1 = (float)(((c1) >> (sh)) & 0xff);     col_temp2 = (float)(((c2) >> (sh)) & 0xff);     result_col |= ((unsigned int)((1.0f - rate) * col_temp1 + rate * col_temp2) & 0xff) << (sh)

#define LERP_COL(c1, c2, sh) \
    (((unsigned int)((1.0f - rate) * (float)(((c1) >> (sh)) & 0xff) + rate * (float)(((c2) >> (sh)) & 0xff)) & 0xff) << (sh))

unsigned char area05f_hokan_screfc(SCREFC_HDR *screfc1, SCREFC_HDR *screfc2, SCREFC_ID scr_type,
                                   unsigned short st_frame, unsigned short end_frame,
                                   unsigned short now_frame)
{
    sceVu0FVECTOR pos1;
    sceVu0FVECTOR pos2;
    SCREFC_HDR *pScr;
    SCREFC_GRADATION_FOG *pFog;
    SCREFC_GRADATION_FOG *pFog1;
    SCREFC_GRADATION_FOG *pFog2;
    SCREFC_LIGHT_GLARE *pGlare;
    SCREFC_LIGHT_GLARE *pGlare1;
    SCREFC_LIGHT_GLARE *pGlare2;
    SCREFC_LENS_FLARE *pLens;
    SCREFC_LENS_FLARE *pLens1;
    SCREFC_LENS_FLARE *pLens2;
    float col_temp1;
    float alpha_temp;
    float cover1;
    float cover2;
    float col_temp2;
    unsigned int result_col;
    float rate;
    unsigned char i;

    // i doubles as the search flag; the original has no separate local for it.
    i = 1;
    pScr = get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(&DAT_00547280, scr_type, 0);
    while (i) {
        if (pScr) {
            if (pScr->pri != 1) {
                pScr = get_effect__11classSCREFCF9SCREFC_IDP10SCREFC_HDR(&DAT_00547280, scr_type, pScr);
            } else {
                i = 0;
            }
        } else {
            return 0;
        }
    }

    if (now_frame < st_frame) {
        rate = 0.0f;
    } else if (end_frame < now_frame) {
        rate = 1.0f;
    } else {
        rate = (float)(now_frame - st_frame);
        rate /= (float)(end_frame - st_frame);
    }

    switch ((unsigned char)scr_type) {
    case SCREFC_ID_FOG:
        pFog = (SCREFC_GRADATION_FOG *)pScr;
        pFog1 = (SCREFC_GRADATION_FOG *)screfc1;
        pFog2 = (SCREFC_GRADATION_FOG *)screfc2;
        pFog->start_z = (1.0f - rate) * pFog1->start_z + rate * pFog2->start_z;
        pFog->end_z = (1.0f - rate) * pFog1->end_z + rate * pFog2->end_z;
        for (i = 0; i < pFog->color_num; i++) {
            result_col = 0;
            LERP_TMP(pFog1->color[i], pFog2->color[i], 0);
            LERP_TMP(pFog1->color[i], pFog2->color[i], 8);
            LERP_TMP(pFog1->color[i], pFog2->color[i], 16);
            LERP_TMP(pFog1->color[i], pFog2->color[i], 24);
            pFog->color[i] = result_col;
        }
        for (i = 0; i < pFog->alpha_num; i++) {
            alpha_temp = (1.0f - rate) * (float)pFog1->alpha[i];
            alpha_temp += rate * (float)pFog2->alpha[i];
            pFog->alpha[i] = (unsigned int)alpha_temp;
        }
        break;
    case SCREFC_ID_GLARE:
        pGlare = (SCREFC_LIGHT_GLARE *)pScr;
        pGlare1 = (SCREFC_LIGHT_GLARE *)screfc1;
        pGlare2 = (SCREFC_LIGHT_GLARE *)screfc2;
        sceVu0ScaleVector(pos1, pGlare1->pos, 1.0f - rate);
        sceVu0ScaleVector(pos2, pGlare2->pos, rate);
        sceVu0AddVector(pGlare->pos, pos1, pos2);
        result_col = 0;
        LERP_TMP(pGlare1->color_in, pGlare2->color_in, 0);
        LERP_TMP(pGlare1->color_in, pGlare2->color_in, 8);
        LERP_TMP(pGlare1->color_in, pGlare2->color_in, 16);
        result_col |= LERP_COL(pGlare1->color_in, pGlare2->color_in, 24);
        pGlare->color_in = result_col;
        result_col = 0;
        LERP_TMP(pGlare1->color_out, pGlare2->color_out, 0);
        LERP_TMP(pGlare1->color_out, pGlare2->color_out, 8);
        LERP_TMP(pGlare1->color_out, pGlare2->color_out, 16);
        LERP_TMP(pGlare1->color_out, pGlare2->color_out, 24);
        pGlare->color_out = result_col;
        cover1 = (float)pGlare1->cover[0];
        cover2 = (float)pGlare2->cover[0];
        pGlare->cover[0] = (unsigned int)((1.0f - rate) * cover1 + rate * cover2);
        cover1 = (float)pGlare1->cover[1];
        cover2 = (float)pGlare2->cover[1];
        pGlare->cover[1] = (unsigned int)((1.0f - rate) * cover1 + rate * cover2);
        pGlare->scale = (1.0f - rate) * pGlare1->scale + rate * pGlare2->scale;
        break;
    case SCREFC_ID_LENS:
        pLens = (SCREFC_LENS_FLARE *)pScr;
        pLens1 = (SCREFC_LENS_FLARE *)screfc1;
        pLens2 = (SCREFC_LENS_FLARE *)screfc2;
        sceVu0ScaleVector(pos1, pLens1->pos, 1.0f - rate);
        sceVu0ScaleVector(pos2, pLens2->pos, rate);
        sceVu0AddVector(pLens->pos, pos1, pos2);
        cover1 = (float)pLens1->cover[0];
        cover2 = (float)pLens2->cover[0];
        pLens->cover[0] = (unsigned int)((1.0f - rate) * cover1 + rate * cover2);
        cover1 = (float)pLens1->cover[1];
        cover2 = (float)pLens2->cover[1];
        pLens->cover[1] = (unsigned int)((1.0f - rate) * cover1 + rate * cover2);
        break;
    }
    return 0;
}

#endif
