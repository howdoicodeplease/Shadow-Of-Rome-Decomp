// Recovered from c_fade_task.cpp: fade_trans05 at 0x21c5a0, 1324 bytes.
// classFADE_TASK::fade_trans05, clean C (transposed fade_trans01 recipe)

// classFADE_TASK::fade_trans05 at 0x21c5a0 (c_fade_task.cpp)
// Wave fade: a solid band over the top (or bottom) of the screen, then 128
// gouraud strips whose height follows two summed sine waves, fading from
// the fade colour to clear.

#ifndef RECOVERED_FADE_TRANS05_CPP
#define RECOVERED_FADE_TRANS05_CPP

struct POLY_G4 {
    unsigned int mTag;
    unsigned int mMode;
    unsigned char m8[7];
    unsigned char mf;
    unsigned int mCol0;
    unsigned int mCol1;
    unsigned int mXy0;
    unsigned int mZ0;
    unsigned int mXy1;
    unsigned int mZ1;
    unsigned int mCol2;
    unsigned int mCol3;
    unsigned int mXy2;
    unsigned int mZ2;
    unsigned int mXy3;
    unsigned int mZ3;
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

class classPRIM_OT {
public:
    void entry(void *p, unsigned int pri);
};

extern classSYSTEM DAT_004ea140;
extern unsigned char DAT_004ea14b;
extern classPRIM_OT DAT_004f0800;

extern "C" float sinf(float);

class classFADE_TASK {
public:
    unsigned char _pad_0[8];
    unsigned int mFlag;         // +0x8
    void fade_trans05(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio);
};

void classFADE_TASK::fade_trans05(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio)
{
    int i;
    unsigned short prim_x;
    unsigned short prim_y;
    unsigned short prim_w;
    unsigned short prim_h;
    unsigned short prim_h0;
    unsigned int rgba;
    POLY_G4 *pPrim;

    if (DAT_004ea14b == 1) {
        rgba = alpha / 2;
    } else {
        rgba = alpha + 64;
    }
    if (rgba > 128) {
        rgba = 128;
    }
    rgb &= 0xffffff;
    rgba = rgba << 24 | rgb;
    if ((pPrim = (POLY_G4 *)DAT_004ea140.packet_malloc(0x2040)) == 0) {
        return;
    }
    sinf(3.1415927f * -48.0f / 2048.0f);
    sinf(3.1415927f * -512.0f / 2048.0f);
    prim_h = alpha * 568 / 128;
    if (this->mFlag & 4) {
        prim_y = -60;
    } else {
        prim_y = 508 - prim_h;
    }
    pPrim->mTag = 0x80000000;
    pPrim->mMode = 0x5030024c;
    pPrim->mMode |= 0x32000;
    pPrim->mf = rgba >> 24;
    pPrim->mCol0 = rgba;
    pPrim->mCol1 = rgba;
    pPrim->mCol2 = rgba;
    pPrim->mCol3 = rgba;
    pPrim->mXy0 = ((prim_y + 0xf20) << 19) | 0x7000;
    pPrim->mZ0 = z_prio;
    pPrim->mXy1 = ((prim_y + 0xf20) << 19) | 0x9000;
    pPrim->mZ1 = z_prio;
    pPrim->mXy2 = ((prim_y + prim_h + 0xf20) << 19) | 0x7000;
    pPrim->mZ2 = z_prio;
    pPrim->mXy3 = ((prim_y + prim_h + 0xf20) << 19) | 0x9000;
    pPrim->mZ3 = z_prio;
    DAT_004f0800.entry(pPrim, ot_prio);
    pPrim++;

    prim_h0 = 100;
    for (i = 0; i < 128; i++) {
        prim_x = i * 512 / 128;
        prim_w = (i + 1) * 512 / 128 - prim_x;
        prim_h = alpha * 568 / 128;
        if (this->mFlag & 4) {
            prim_y = prim_h - 60;
        } else {
            prim_y = 508 - prim_h;
        }
        prim_h = (unsigned int)(48.0f * sinf(3.1415927f * (float)(i * 512) / 2048.0f) + 100.0f +
                           48.0f * sinf(3.1415927f * (float)(i * 6144 / 128) / 2048.0f));
        pPrim->mTag = 0x80000000;
        pPrim->mMode = 0x5030024c;
        pPrim->mMode |= 0x22000;
        pPrim->mf = 0;
        if (this->mFlag & 4) {
            pPrim->mCol0 = rgba;
            pPrim->mCol1 = rgb;
            pPrim->mCol2 = rgba;
            pPrim->mCol3 = rgb;
            pPrim->mXy0 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim->mZ0 = z_prio;
            pPrim->mXy1 = ((prim_y + 0xf20) << 19) | (((prim_x + prim_w + 0x700) << 4) & 0xffff);
            pPrim->mZ1 = z_prio;
            pPrim->mXy2 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + prim_h0 + 0xf20) << 19);
            pPrim->mZ2 = z_prio;
            pPrim->mXy3 = (((prim_x + prim_w + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf20) << 19);
            pPrim->mZ3 = z_prio;
        } else {
            pPrim->mCol0 = rgb;
            pPrim->mCol1 = rgba;
            pPrim->mCol2 = rgb;
            pPrim->mCol3 = rgba;
            pPrim->mXy0 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y - prim_h0 + 0xf20) << 19);
            pPrim->mZ0 = z_prio;
            pPrim->mXy1 = (((prim_x + prim_w + 0x700) << 4) & 0xffff) | ((prim_y - prim_h + 0xf20) << 19);
            pPrim->mZ1 = z_prio;
            pPrim->mXy2 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim->mZ2 = z_prio;
            pPrim->mXy3 = ((prim_y + 0xf20) << 19) | (((prim_x + prim_w + 0x700) << 4) & 0xffff);
            pPrim->mZ3 = z_prio;
        }
        DAT_004f0800.entry(pPrim, ot_prio);
        prim_h0 = prim_h;
        pPrim++;
    }
}

#endif
