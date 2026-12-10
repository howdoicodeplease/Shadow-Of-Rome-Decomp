// Recovered from c_fade_task.cpp: fade_trans01 at 0x21dbf0, 1372 bytes.
// inline_miner clean C

#ifndef RECOVERED_FADE_TRANS01_CPP
#define RECOVERED_FADE_TRANS01_CPP

// fade_trans01 0x21dbf0 (c_fade_task.cpp), written clean from retail.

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

class classSYSTEM { public: void *packet_malloc(unsigned int size); };
class classPRIM_OT { public: void entry(void *p, unsigned int pri); };

class classFADE_TASK {
public:
    unsigned int m0;
    unsigned int m4;
    unsigned int mFlag;
    void fade_trans01(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;
extern unsigned char DAT_004ea14b;
extern "C" float sinf(float);

void classFADE_TASK::fade_trans01(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio)
{
    int i;
    unsigned short prim_x;
    unsigned short prim_y;
    unsigned short prim_w;
    unsigned short prim_h;
    unsigned short prim_w0;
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
    prim_w = alpha * 632 / 128;
    if (this->mFlag & 4) {
        prim_x = -60;
    } else {
        prim_x = 572 - prim_w;
    }
    pPrim->mTag = 0x80000000;
    pPrim->mMode = 0x5030024c;
    pPrim->mMode |= 0x32000;
    pPrim->mf = rgba >> 24;
    pPrim->mCol0 = rgba;
    pPrim->mCol1 = rgba;
    pPrim->mCol2 = rgba;
    pPrim->mCol3 = rgba;
    pPrim->mXy0 = (((prim_x + 0x700) << 4) & 0xffff) | 0x79000000;
    pPrim->mZ0 = z_prio;
    pPrim->mXy1 = (((prim_x + prim_w + 0x700) << 4) & 0xffff) | 0x79000000;
    pPrim->mZ1 = z_prio;
    pPrim->mXy2 = (((prim_x + 0x700) << 4) & 0xffff) | 0x87000000;
    pPrim->mZ2 = z_prio;
    pPrim->mXy3 = (((prim_x + prim_w + 0x700) << 4) & 0xffff) | 0x87000000;
    pPrim->mZ3 = z_prio;
    DAT_004f0800.entry(pPrim, ot_prio);
    pPrim++;

    prim_w0 = 100;
    for (i = 0; i < 128; i++) {
        prim_y = i * 448 / 128;
        prim_h = (i + 1) * 448 / 128 - prim_y;
        prim_w = alpha * 632 / 128;
        if (this->mFlag & 4) {
            prim_x = prim_w - 60;
        } else {
            prim_x = 572 - prim_w;
        }
        prim_w = (unsigned int)(48.0f * sinf(3.1415927f * (float)(i * 512) / 2048.0f) + 100.0f +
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
            pPrim->mXy1 = (((prim_x + prim_w0 + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim->mZ1 = z_prio;
            pPrim->mXy2 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf20) << 19);
            pPrim->mZ2 = z_prio;
            pPrim->mXy3 = (((prim_x + prim_w + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf20) << 19);
            pPrim->mZ3 = z_prio;
        } else {
            pPrim->mCol0 = rgb;
            pPrim->mCol1 = rgba;
            pPrim->mCol2 = rgb;
            pPrim->mCol3 = rgba;
            pPrim->mXy0 = (((prim_x - prim_w0 + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim->mZ0 = z_prio;
            pPrim->mXy1 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim->mZ1 = z_prio;
            pPrim->mXy2 = (((prim_x - prim_w + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf20) << 19);
            pPrim->mZ2 = z_prio;
            pPrim->mXy3 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf20) << 19);
            pPrim->mZ3 = z_prio;
        }
        DAT_004f0800.entry(pPrim, ot_prio);
        prim_w0 = prim_w;
        pPrim++;
    }
}

#endif
