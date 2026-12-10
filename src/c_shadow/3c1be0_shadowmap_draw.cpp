// Recovered from c_shadow.cpp: shadowmap_draw at 0x3c1be0, 6856 bytes.
// fable clean C (3.0b50); uses vu0.h Vu0ViewClipFlag5

#ifndef RECOVERED_SHADOWMAP_DRAW_CPP
#define RECOVERED_SHADOWMAP_DRAW_CPP

// shadowmap_draw draft
#include "include/vu0.h"

typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

union QWORD {
    unsigned long I64[2];
    unsigned int I32[4];
    unsigned short I16[8];
    unsigned char I8[16];
    u_long128 I128;
} __attribute__((aligned(16)));

struct MOD_PARTS_TBL {
    sceVu0FVECTOR sphere; // +0
    unsigned char pad0[8];
    unsigned char flag; // +24
    unsigned char pad1[3];
    int attr; // +28
    unsigned char pad2[48];
};

struct MOD_PARTS_ROOT {
    unsigned char pad[24];
    int jnt; // +24
    float radius; // +28
};

struct MOD_PARTS_HEAD {
    unsigned short num; // +0
    unsigned short vnum; // +2
    int pad0;
    MOD_PARTS_ROOT *pRoot; // +8
    int pad1;
    MOD_PARTS_TBL tbl[1]; // +16
};

struct MOD_PARTS_WORK {
    int m0;
    unsigned int flag; // +4
    unsigned char pad[376];
};

class classMODEL {
public:
    unsigned char pad0[104];
    unsigned short parts_num; // +104
    unsigned char pad1[14];
    MOD_PARTS_HEAD *pParts; // +120
    MOD_PARTS_WORK *pPartsWork; // +124
    unsigned char pad2[8];
    float *pPos; // +136
    int pad3;
    sceVu0FMATRIX *mpWmat; // +144
    unsigned char pad4[208];
    unsigned int addr; // +356
};

class classSCR_MODEL : public classMODEL {
public:
    unsigned char pad5[8736 - 360];
};

struct SCR_SYS {
    unsigned char pad0[9];
    unsigned char num; // +9
    unsigned char pad1[22];
    classSCR_MODEL scr[1]; // +32
};

struct SHADOW_MODEL_WORK {
    int type; // +0
    classMODEL *pMod; // +4
    int pad[2];
    unsigned char id; // +16
    unsigned char clear; // +17
    unsigned char alpha; // +18
    unsigned char mode; // +19
    unsigned char pad1[12];
    sceVu0FVECTOR dir; // +32
};

struct SHADOWMAP_VU_MATRIX {
    sceVu0FMATRIX m[7];
};

class classSHADOW {
public:
    void shadowmap_draw(SHADOW_MODEL_WORK *pHeader);
};

struct GS { unsigned int pad[3]; u_long *p; };
extern GS GSYS;
extern QWORD *DAT_004b1f5c __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f60 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f64 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f90 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f94 __attribute__((section(".sdata")));
extern unsigned short DAT_004b1880[2] __attribute__((section(".sdata")));
extern QWORD *DAT_004b1fa0[2] __attribute__((section(".sdata")));
extern QWORD *DAT_00566990[2][2];
extern unsigned int DAT_005669a0[256];
extern int DAT_005671a0[256];
extern QWORD *DAT_004ecd3c;
extern char DAT_00564980[];
extern char DAT_004ec4f0[];
extern char DAT_004ea140[];
extern unsigned char DAT_004ea14a;
extern unsigned int DAT_004d3620;
extern float DAT_00484d30[4];
extern SCR_SYS DAT_004c45b0;
struct LIGHT_SET { sceVu0FVECTOR v[2]; sceVu0FMATRIX m1; sceVu0FMATRIX m2; float pad[44]; };
extern LIGHT_SET DAT_004d3610[];

extern "C" void ext_00103b48(float *, float *);
extern "C" SHADOWMAP_VU_MATRIX *packet_malloc(void *, unsigned int);
extern "C" void make_light_view_mat(SHADOWMAP_VU_MATRIX *, float *, float *, float, unsigned int, unsigned char);
extern "C" QWORD *packet_obj_draw(void *, QWORD *, classMODEL *, unsigned int, unsigned int, int);
extern "C" QWORD *packet_scr_draw(void *, QWORD *, classMODEL *, unsigned int, unsigned int);
extern "C" void entry(void *, QWORD *, QWORD *, unsigned int);
unsigned int calc_2n(int);

inline void gif_close(QWORD *p, int eop)
{
    unsigned short nloop;
    unsigned int flg;
    unsigned int nreg;

    flg = DAT_004b1f64->I32[1] >> 26 & 3;
    nreg = DAT_004b1f64->I32[1] >> 28 & 0xf;
    switch (flg) {
    case 0:
    case 2:
        nloop = (p - DAT_004b1f64) - 1;
        break;
    case 1:
        nloop = ((p - DAT_004b1f64) - 1) * 2 / nreg;
        break;
    }
    DAT_004b1f64->I16[0] = nloop | (eop << 15);
}

inline void vif_close(QWORD *p)
{
    DAT_004b1f60->I32[3] = ((p - DAT_004b1f60) - 1) | 0x50000000;
}

inline void dma_close(QWORD *p)
{
    DAT_004b1f5c->I16[0] = (p - DAT_004b1f5c) - 1;
}

inline void dma_open4(QWORD *&p, unsigned int id, unsigned int w2, unsigned int w3)
{
    p->I32[0] = id;
    p->I32[1] = 0;
    p->I32[2] = w2;
    p->I32[3] = w3;
    DAT_004b1f5c = p;
    p++;
}

inline void dma_open(QWORD *&p, unsigned int id)
{
    p->I32[0] = id;
    p->I32[1] = 0;
    p->I32[2] = 0;
    p->I32[3] = 0;
    DAT_004b1f5c = p;
    p++;
}

inline void vif_open_in(QWORD *&p)
{
    p--;
    DAT_004b1f60 = p;
    p++;
}

inline void vif_open(QWORD *&p)
{
    p->I32[0] = 0;
    p->I32[1] = 0;
    p->I32[2] = 0;
    DAT_004b1f60 = p;
    p++;
}

inline void gif_open(QWORD *&p, u_long tag, u_long regs)
{
    p->I64[0] = tag;
    p->I64[1] = regs;
    DAT_004b1f64 = p;
    p++;
}

#define AD(d, r) (p->I64[0] = (d), p->I64[1] = (r), p++)
#define W4(a, b, c, d) (p->I32[0] = (a), p->I32[1] = (b), p->I32[2] = (c), p->I32[3] = (d), p++)
#define CLUT(tbl) \
    { \
        u_long128 *clut128 = (u_long128 *)tbl; \
        unsigned int cc; \
        unsigned int n; \
        for (cc = 0; cc < 64; cc++) { \
            n = (cc ^ (cc >> 1)) & 2; \
            p->I128 = clut128[cc ^ (n | (n << 1))]; \
            p++; \
        } \
    }
#define MODEL_DRAW() { \
    p->I64[0] = ((u_long)pMod->addr & 0xfffffff) << 32 | (pMod->pParts->vnum << 2 | 0x30000000L); \
    p->I32[2] = 0; \
    p->I32[3] = pMod->pParts->vnum << 18 | 0x6c000000; \
    p++; \
    vu = 16; \
    unsigned int k; \
    for (k = 0; k < pMod->parts_num; k++) { \
        MOD_PARTS_TBL *pTbl = &pMod->pParts->tbl[k]; \
        if (!(pMod->pPartsWork[k].flag & 0x3000000)) continue; \
        if (pHeader->type == 4) { \
            if (!(pTbl->flag & 1)) continue; \
        } else { \
            if (!(pTbl->flag & 2)) continue; \
        } \
        p = packet_obj_draw(DAT_00564980, p, pMod, k, vu, -1); \
        vu = 20; \
    } \
    dma_open4(p, 0x10000000, 0x11000000, 0); }

void classSHADOW::shadowmap_draw(SHADOW_MODEL_WORK *pHeader)
{
    unsigned int clear;
    unsigned int size;
    unsigned int vu;
    SHADOWMAP_VU_MATRIX *pMat;
    QWORD *p;
    classMODEL *pMod;
    unsigned int id;
    unsigned int mode;
    QWORD *pTop;
    QWORD *pTop2;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR ldir;
    float radius;
    unsigned char alpha;

    pMod = pHeader->pMod;
    if (pMod->pParts->pRoot != 0) {
        sceVu0CopyVector(pos, pMod->mpWmat[pMod->pParts->pRoot->jnt][3]);
        radius = pMod->pParts->pRoot->radius;
    } else {
        pos[0] = pMod->pPos[0];
        pos[1] = pMod->pPos[1];
        pos[2] = pMod->pPos[2];
        pos[3] = 1.0f;
        radius = 300.0f;
    }
    sceVu0FVECTOR dir = {0.0f, -1.0f, 0.0f, 0.0f};
    id = 1;
    clear = 1;
    alpha = 128;
    mode = 1;
    switch (pHeader->type) {
    case 3:
        id = pHeader->id;
        clear = pHeader->clear;
        mode = pHeader->mode;
        alpha = pHeader->alpha;
        ext_00103b48(dir, pHeader->dir);
        ext_00103b48(ldir, pHeader->dir);
        break;
    case 4:
        id = pHeader->id;
        clear = pHeader->clear;
        mode = pHeader->mode;
        alpha = pHeader->alpha;
        ext_00103b48(dir, pHeader->dir);
        ext_00103b48(ldir, pHeader->dir);
        break;
    }
    size = DAT_004b1880[id];
    switch (mode) {
    case 0:
        break;
    case 1:
        sceVu0Normalize(dir, dir);
        dir[3] = 0.0f;
        sceVu0ScaleVector(dir, dir, -4096.0f);
        sceVu0AddVector(ldir, pos, dir);
        break;
    }
    pMat = packet_malloc(DAT_004ea140, 448);
    make_light_view_mat(pMat, ldir, pos, radius, size, pHeader->type);

    p = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pTop = p;
    W4(0x50000000, (unsigned int)DAT_004b1f90, 0, 0);
    if (pHeader->type == 3) {
        W4(0x50000000, (unsigned int)DAT_00566990[id][0], 0, 0);
    } else {
        W4(0x50000000, (unsigned int)DAT_00566990[id][1], 0, 0);
    }
    W4(0x30000010, (unsigned int)pMat, 0x01000404, 0x6c1003f0);
    {
        unsigned int tbp = DAT_004d3620 & 0x3ff;
        dma_open4(p, 0x10000000, 0x01000404, 0x6c0203ec);
        gif_open(p, 0x1000000000000000UL, 0xe);
        p[-1].I32[3] = tbp;
    }
    AD(0xc20020f00UL, 7);
    gif_close(p, 1);
    dma_close(p);

    MODEL_DRAW()

    if (clear) {
        W4(0x50000000, (unsigned int)DAT_004b1fa0[id], 0, 0);
    }
    {
        int lid = DAT_004ea14a;
        W4(0x30000004, (unsigned int)DAT_004d3610[lid].m1, 0x01000404, 0x6c0403f0);
        W4(0x30000004, (unsigned int)DAT_004d3610[lid].m2, 0x01000404, 0x6c0403f4);
    }
    W4(0x30000004, (unsigned int)pMat->m[4], 0x01000404, 0x6c0403fc);
    dma_open4(p, 0x10000000, 0x11000000, 0);
    vif_open(p);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(0xff00000000080078UL, 77);
    AD(0x310000b0, 79);
    AD(0xdf000001ff0000UL, 65);
    AD(GSYS.p[8], 25);
    AD(0x31001, 72);
    AD(6, 0);
    AD(512, 27);
    AD(0, 1);
    {
        unsigned int x;
        for (x = 0; x < 512; x += 32) {
            AD((u_long)x | (u_long)(x + 31) << 16 | 0xdf000000000000UL, 65);
            AD(0x79007000, 13);
            AD(0x87009000UL, 5);
        }
    }
    AD(0xdf000001ff0000UL, 65);
    AD(536, 27);
    AD(0x51001, 72);
    gif_close(p, 1);
    vif_close(p);
    dma_close(p);

    dma_open4(p, 0x10000000, 0x01000404, 0x6c0203ec);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD((u_long)(size >> 6) << 14 | 0x1b00f80 | (u_long)calc_2n(size) << 26 | (u_long)calc_2n(size) << 30 | 0x2003df84UL << 32, 7);
    gif_close(p, 1);
    dma_close(p);

    W4(0x30000004, (unsigned int)pMat->m[5], 0x01000404, 0x6c0403fc);
    if (pHeader->type == 4) {
        MODEL_DRAW()
    }
    vu = 22;
    {
        unsigned int i;
        for (i = 0; i < DAT_004c45b0.num; i++) {
            classSCR_MODEL *pScr = &DAT_004c45b0.scr[i];
            MOD_PARTS_TBL *pTbl = pScr->pParts->tbl;
            unsigned int k;
            for (k = 0; k < pScr->parts_num; k++) {
                if (pTbl[k].attr & 0x800) {
                    if (!(Vu0ViewClipFlag5(pMat->m[6], pTbl[k].sphere) & 0xf0)) {
                        p = packet_scr_draw(DAT_00564980, p, pScr, k, vu);
                    }
                }
            }
        }
    }
    dma_open4(p, 0x10000000, 0x11000000, 0);

    if (pHeader->type == 4) {
        W4(0x50000000, (unsigned int)DAT_004b1f94, 0, 0);
        dma_open(p, 0x10000000);
        vif_open_in(p);
        gif_open(p, 0x1000000000000000UL, 0xe);
        AD(0xff0000ff00080078UL, 77);
        AD(0x37c007fc00aUL, 9);
        AD(848, 27);
        AD(0x80000000a1UL, 67);
        AD(0x790000007000UL, 25);
        AD(0x41efc00000000UL, 80);
        AD(0, 81);
        AD(0x1000000010UL, 82);
        AD(0, 83);
        gif_close(p, 0);
        gif_open(p, 0x1800000000000000UL, 0xe);
        CLUT(DAT_005669a0)
        gif_close(p, 0);
        gif_open(p, 0x1000000000000000UL, 0xe);
        AD(0, 63);
        AD(0x31001, 72);
        AD(0x2003df8e65b20f00UL, 7);
        AD(97, 21);
        AD(6, 0);
        {
            unsigned int x;
            for (x = 0; x < 512; x += 32) {
                AD((u_long)x | (u_long)(x + 31) << 16 | 0xdf000000000000UL, 65);
                AD(0x80008, 3);
                AD(0xffff79007000UL, 13);
                AD(0x0e082008, 3);
                AD(0xffff87009000UL, 5);
            }
        }
        AD(0xdf000001ff0000UL, 65);
        gif_close(p, 1);
        vif_close(p);
        dma_close(p);
    }

    dma_open(p, 0x10000000);
    vif_open(p);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(0x790000007000UL, 24);
    AD(1, 26);
    AD(0x31001, 71);
    AD(0, 20);
    AD(0xff00000000UL, 59);
    AD(0xea4220f00UL, 6);
    AD(0x3fff02080078UL, 76);
    AD(5, 8);
    AD(278, 0);
    {
        unsigned int x;
        for (x = 0; x < 512; x += 32) {
            AD((u_long)x | (u_long)(x + 31) << 16 | 0x1bf000000000000UL, 64);
            AD(0x80008, 3);
            AD(0x79007080, 13);
            AD(0x1c082008, 3);
            AD(0x95009080UL, 5);
        }
    }
    AD(97, 20);
    AD(0x41efc00000000UL, 80);
    AD(0, 81);
    AD(0x1000000010UL, 82);
    AD(0, 83);
    gif_close(p, 0);
    gif_open(p, 0x1800000000000000UL, 0xe);
    CLUT(DAT_005671a0)
    gif_close(p, 0);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(0, 63);
    AD(1, 26);
    AD(GSYS.p[4] | 0xff00000000000000UL, 76);
    AD(0x310000b0, 78);
    AD(0, 8);
    AD(0x790000007000UL, 24);
    AD(0x2003df8665b20f00UL, 6);
    AD(68, 66);
    AD(0x31001, 71);
    AD(342, 0);
    AD((u_long)alpha << 24 | 0x808080, 1);
    {
        unsigned int x;
        for (x = 0; x < 512; x += 32) {
            AD((u_long)x | (u_long)(x + 31) << 16 | 0xdf000000000000UL, 64);
            AD(0x80008, 3);
            AD(0xffff79007000UL, 13);
            AD(0x0e082008, 3);
            AD(0xffff87009000UL, 5);
        }
    }
    AD(0xdf000001ff0000UL, 64);
    AD(GSYS.p[8], 24);
    AD(GSYS.p[4], 76);
    AD(0x517fd, 71);
    gif_close(p, 1);
    vif_close(p);
    dma_close(p);
    {
        QWORD *pEnd = p;
        dma_open(p, 0x70000000);
        DAT_004ecd3c = p;
        entry(DAT_004ec4f0, pTop, pEnd, 5);
    }

    p = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pTop2 = p;
    dma_open4(p, 0x10000000, 0x11000000, 0);
    W4(0x03000288, 0x020000b0, 0x01000404, 0);
    dma_close(p);
    {
        QWORD *pEnd = p;
        dma_open4(p, 0x70000000, 0x11000000, 0);
        DAT_004ecd3c = p;
        entry(DAT_004ec4f0, pTop2, pEnd, 7);
    }
}

#endif
