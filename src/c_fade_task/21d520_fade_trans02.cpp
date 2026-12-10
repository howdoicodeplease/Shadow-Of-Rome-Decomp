// Recovered from c_fade_task.cpp: fade_trans02 at 0x21d520, 1736 bytes.
// DeepSeek rewrite: _sx17 = i * 14 assigned before the first i*160 use fixes the induction init order

// classFADE_TASK::fade_trans02 at 0x21d520 (c_fade_task.cpp)

#ifndef RECOVERED_FADE_TRANS02_CPP
#define RECOVERED_FADE_TRANS02_CPP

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
    void fade_trans02(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f0800;
extern "C" float sinf(float);

void classFADE_TASK::fade_trans02(unsigned int rgb, unsigned char alpha, unsigned int z_prio, unsigned int ot_prio)
{
    POLY_G4 *pPrim;
    int i;
    unsigned short prim_x;
    unsigned short prim_x0;
    unsigned short prim_w;
    unsigned short prim_w0;
    unsigned int rgba;
    __typeof__(i * 14) _sx17;
    __typeof__(i * 14) _sx33;

    if ((pPrim = (POLY_G4 *)DAT_004ea140.packet_malloc(0x2000)) == 0) {
        return;
    }
    rgb &= 0xffffff;
    for (i = 0; i < 32; i++) {
        _sx17 = i * 14;
        prim_w = alpha * 512 / 128;
        prim_x = prim_w + (unsigned short)((i + 1) * 160 / 32 - 80) - 256;
        prim_x0 = prim_w + (unsigned short)(i * 160 / 32 - 80) - 256;
        pPrim->mTag = 0x80000000;
        pPrim->mMode = 0x5030024c;
        pPrim->mMode |= 0x32000;
        pPrim->mf = 128;
        pPrim->mCol0 = rgb | 0x80000000;
        pPrim->mCol1 = rgb | 0x80000000;
        pPrim->mCol2 = rgb | 0x80000000;
        pPrim->mCol3 = rgb | 0x80000000;
        pPrim->mXy0 = (((0 + 0x700) << 4) & 0xffff) | (((unsigned short)(_sx17) + 0xf20) << 19);
        pPrim->mZ0 = z_prio;
        pPrim->mXy1 = (((prim_x0 + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 0xf20) << 19);
        pPrim->mZ1 = z_prio;
        pPrim->mXy2 = (((0 + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ2 = z_prio;
        pPrim->mXy3 = (((prim_x + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ3 = z_prio;
        DAT_004f0800.entry(pPrim, ot_prio);
        pPrim++;
        prim_w = (unsigned int)(100.0f - 64.0f * sinf(3.1415927f * (float)((i + 1) * 28672 / 32) / 2048.0f));
        prim_w0 = (unsigned int)(100.0f - 64.0f * sinf(3.1415927f * (float)(i * 28672 / 32) / 2048.0f));
        pPrim->mTag = 0x80000000;
        pPrim->mMode = 0x5030024c;
        pPrim->mMode |= 0x22000;
        pPrim->mf = 0;
        pPrim->mCol0 = rgb | 0x80000000;
        pPrim->mCol1 = rgb;
        pPrim->mCol2 = rgb | 0x80000000;
        pPrim->mCol3 = rgb;
        pPrim->mXy0 = (((prim_x0 + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 0xf20) << 19);
        pPrim->mZ0 = z_prio;
        _sx17 = i * 14;
        pPrim->mXy1 = (((prim_x0 + prim_w0 + 0x700) << 4) & 0xffff) | (((unsigned short)(_sx17) + 0xf20) << 19);
        pPrim->mZ1 = z_prio;
        pPrim->mXy2 = (((prim_x + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ2 = z_prio;
        pPrim->mXy3 = (((prim_x + prim_w + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ3 = z_prio;
        DAT_004f0800.entry(pPrim, ot_prio);
        pPrim++;
        prim_w = alpha * 512 / 128;
        prim_x = 768 - prim_w + (unsigned short)((i + 1) * 160 / 32 - 80);
        prim_x0 = 768 - prim_w + (unsigned short)(i * 160 / 32 - 80);
        pPrim->mTag = 0x80000000;
        pPrim->mMode = 0x5030024c;
        pPrim->mMode |= 0x32000;
        pPrim->mf = 128;
        pPrim->mCol0 = rgb | 0x80000000;
        pPrim->mCol1 = rgb | 0x80000000;
        pPrim->mCol2 = rgb | 0x80000000;
        pPrim->mCol3 = rgb | 0x80000000;
        pPrim->mXy0 = (((prim_x0 + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 0xf20) << 19);
        pPrim->mZ0 = z_prio;
        pPrim->mXy1 = (((512 + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 0xf20) << 19);
        pPrim->mZ1 = z_prio;
        pPrim->mXy2 = (((prim_x + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ2 = z_prio;
        pPrim->mXy3 = (((512 + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ3 = z_prio;
        DAT_004f0800.entry(pPrim, ot_prio);
        pPrim++;
        prim_w = (unsigned int)(100.0f + 64.0f * sinf(3.1415927f * (float)((i + 1) * 28672 / 32) / 2048.0f));
        prim_w0 = (unsigned int)(100.0f + 64.0f * sinf(3.1415927f * (float)(i * 28672 / 32) / 2048.0f));
        pPrim->mTag = 0x80000000;
        pPrim->mMode = 0x5030024c;
        pPrim->mMode |= 0x22000;
        pPrim->mf = 0;
        pPrim->mCol0 = rgb;
        pPrim->mCol1 = rgb | 0x80000000;
        pPrim->mCol2 = rgb;
        pPrim->mCol3 = rgb | 0x80000000;
        _sx33 = i * 14;
        pPrim->mXy0 = (((prim_x0 - prim_w0 + 0x700) << 4) & 0xffff) | (((unsigned short)(_sx33) + 0xf20) << 19);
        pPrim->mZ0 = z_prio;
        pPrim->mXy1 = (((prim_x0 + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 0xf20) << 19);
        pPrim->mZ1 = z_prio;
        pPrim->mXy2 = (((prim_x - prim_w + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ2 = z_prio;
        pPrim->mXy3 = (((prim_x + 0x700) << 4) & 0xffff) | (((unsigned short)(i * 14) + 14 + 0xf20) << 19);
        pPrim->mZ3 = z_prio;
        DAT_004f0800.entry(pPrim, ot_prio);
        pPrim++;
    }
}

#endif
