// Recovered from c_screfc.cpp: screfc_gamma_correct at 0x2bdb70, 864 bytes.
// inline_miner clean C

// Recovered from c_screfc.cpp: screfc_gamma_correct at 0x2bdb70, 864 bytes.

#ifndef RECOVERED_SCREFC_GAMMA_CORRECT_CPP
#define RECOVERED_SCREFC_GAMMA_CORRECT_CPP

#include "include/vu0.h"

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_GAMMA_CORRECT : public SCREFC_HDR {
public:
    float r;
    float g;
    float b;
    unsigned int base;
    int ___DATA_END___;
};

extern "C" float FUN_0011f870(float, float);

class classSCREFC {
public:
    unsigned char pad0000[0x78d0];
    unsigned int mClut_adr;     // +0x78d0

    void trans_clut(unsigned int adr, unsigned int *clut);
    void rgb_to_alpha(unsigned int fadr_dst, unsigned int fadr_src, unsigned int w, unsigned int h, unsigned int mode);
    void trans_alpha(unsigned int fadr_dst, unsigned int fadr_src, unsigned int w, unsigned int h, unsigned int clut_adr, unsigned int mask);
    void screfc_gamma_correct(SCREFC_GAMMA_CORRECT *pWk);
};

void classSCREFC::screfc_gamma_correct(SCREFC_GAMMA_CORRECT *pWk)
{
    unsigned int clut[256];
    unsigned int i;
    float fi;
    unsigned int r;
    unsigned int g;
    unsigned int b;

    for (i = 0; i < 256; i++) {
        fi = (float)i / 255.0f;
        r = ((pWk->base & 0xff) * (unsigned int)(255.0f * FUN_0011f870(fi, 1.0f / pWk->r))) >> 7;
        g = (((pWk->base >> 8) & 0xff) * (unsigned int)(255.0f * FUN_0011f870(fi, 1.0f / pWk->g))) >> 7;
        b = (((pWk->base >> 16) & 0xff) * (unsigned int)(255.0f * FUN_0011f870(fi, 1.0f / pWk->b))) >> 7;
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (b > 255) b = 255;
        clut[i] = r + (g << 8) + (b << 16) + (i << 24);
    }
    rgb_to_alpha(120, 0, 512, 224, 1);
    trans_clut(mClut_adr, clut);
    trans_alpha(0, 120, 512, 224, mClut_adr, 0xffff00ff);
    rgb_to_alpha(120, 0, 512, 224, 0);
    trans_clut(mClut_adr, clut);
    trans_alpha(0, 120, 512, 224, mClut_adr, 0xffffff00);
    rgb_to_alpha(120, 0, 512, 224, 2);
    trans_clut(mClut_adr, clut);
    trans_alpha(0, 120, 512, 224, mClut_adr, 0xff00ffff);
}

#endif
