// Recovered from c_fade_task.cpp: fade_trans04 at 0x21cad0, 1628 bytes.
// inline_miner clean C

#ifndef RECOVERED_FADE_TRANS04_CPP
#define RECOVERED_FADE_TRANS04_CPP

// fade_trans04 0x21cad0 (c_fade_task.cpp), written clean from retail.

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
    void fade_trans04(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;
extern "C" float sinf(float);

void classFADE_TASK::fade_trans04(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio)
{
    int i;
    unsigned short prim_x;
    unsigned short prim_y;
    short prim_h;
    short prim_h0;
    unsigned short prim_x0;
    unsigned int rgba;
    POLY_G4 *pPrim;
    unsigned int aa;
    unsigned int aa0;

    rgba = (rgb & 0xffffff) | 0x80000000;
    if ((pPrim = (POLY_G4 *)DAT_004ea140.packet_malloc(0x2040)) == 0) {
        return;
    }
    prim_h = alpha * 608 / 128;
    if (this->mFlag & 4) {
        prim_y = -160;
    } else {
        prim_y = 568 - prim_h;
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
    pPrim->mZ0 = z_prio - 1;
    pPrim->mXy1 = ((prim_y + 0xf20) << 19) | 0x9000;
    pPrim->mZ1 = z_prio - 1;
    pPrim->mXy2 = ((prim_y + prim_h + 0xf20) << 19) | 0x7000;
    pPrim->mZ2 = z_prio - 1;
    pPrim->mXy3 = ((prim_y + prim_h + 0xf20) << 19) | 0x9000;
    pPrim->mZ3 = z_prio - 1;
    DAT_004f0800.entry(pPrim, ot_prio);
    pPrim++;

    aa0 = 0x40606060;
    prim_h0 = 140;
    prim_x0 = 0;
    for (i = 0; i < 64; i++) {
        prim_h = alpha * 608 / 128;
        prim_x = i * 512 / 64 + 8;
        if (this->mFlag & 4) {
            prim_y = prim_h - 160;
        } else {
            prim_y = 568 - prim_h;
        }
        prim_h = (short)(160.0f + (float)((alpha >> 1) + 16) * sinf(3.1415927f * (float)(i * 16384 / 64) / 2048.0f) +
                         (float)((alpha >> 1) + 10) * sinf(3.1415927f * (float)(i * 4096 / 64) / 2048.0f));
        aa = ((prim_h0 - prim_h) * 2 + 64) & 0xff;
        pPrim[0].mTag = 0x80000000;
        pPrim[0].mMode = 0x5030024c;
        pPrim[0].mMode |= 0x22000;
        pPrim[0].mf = 0;
        if (this->mFlag & 4) {
            pPrim[0].mCol0 = rgba & 0xffffff;
            pPrim[0].mCol1 = rgba & 0xffffff;
            pPrim[0].mCol2 = aa0 | 0x40000000;
            pPrim[0].mCol3 = (aa << 16) | 0x40000000;
            pPrim[0].mXy0 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y + prim_h0 + 0xf02) << 19);
            pPrim[0].mZ0 = z_prio;
            pPrim[0].mXy1 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf02) << 19);
            pPrim[0].mZ1 = z_prio;
            pPrim[0].mXy2 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y + prim_h0 + 0xf1f) << 19);
            pPrim[0].mZ2 = z_prio;
            pPrim[0].mXy3 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf1f) << 19);
            pPrim[0].mZ3 = z_prio;
        } else {
            pPrim[0].mCol0 = 0x20c0c0c0;
            pPrim[0].mCol1 = 0x20c0c0c0;
            pPrim[0].mCol2 = rgba;
            pPrim[0].mCol3 = rgba;
            pPrim[0].mXy0 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y - prim_h0 + 0xf20) << 19);
            pPrim[0].mZ0 = z_prio;
            pPrim[0].mXy1 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y - prim_h + 0xf20) << 19);
            pPrim[0].mZ1 = z_prio;
            pPrim[0].mXy2 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y - prim_h0 + 0xf48) << 19);
            pPrim[0].mZ2 = z_prio;
            pPrim[0].mXy3 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y - prim_h + 0xf48) << 19);
            pPrim[0].mZ3 = z_prio;
        }
        aa0 = aa << 16;
        DAT_004f0800.entry(&pPrim[0], ot_prio);
        pPrim[1].mTag = 0x80000000;
        pPrim[1].mMode = 0x5030024c;
        pPrim[1].mMode |= 0x22000;
        pPrim[1].mf = 0;
        if (this->mFlag & 4) {
            pPrim[1].mCol0 = rgba;
            pPrim[1].mCol1 = rgba;
            pPrim[1].mCol2 = rgba;
            pPrim[1].mCol3 = rgba;
            pPrim[1].mXy0 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim[1].mZ0 = z_prio;
            pPrim[1].mXy1 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim[1].mZ1 = z_prio;
            pPrim[1].mXy2 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y + prim_h0 + 0xf20) << 19);
            pPrim[1].mZ2 = z_prio;
            pPrim[1].mXy3 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + prim_h + 0xf20) << 19);
            pPrim[1].mZ3 = z_prio;
        } else {
            pPrim[1].mCol0 = rgba;
            pPrim[1].mCol1 = rgba;
            pPrim[1].mCol2 = rgba;
            pPrim[1].mCol3 = rgba;
            pPrim[1].mXy0 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y - prim_h0 + 0xf20) << 19);
            pPrim[1].mZ0 = z_prio;
            pPrim[1].mXy1 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y - prim_h + 0xf20) << 19);
            pPrim[1].mZ1 = z_prio;
            pPrim[1].mXy2 = (((prim_x0 + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim[1].mZ2 = z_prio;
            pPrim[1].mXy3 = (((prim_x + 0x700) << 4) & 0xffff) | ((prim_y + 0xf20) << 19);
            pPrim[1].mZ3 = z_prio;
        }
        DAT_004f0800.entry(&pPrim[1], ot_prio);
        prim_x0 = prim_x;
        prim_h0 = prim_h;
        pPrim += 2;
    }
}

#endif
