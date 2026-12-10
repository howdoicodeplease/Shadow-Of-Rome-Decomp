// Recovered from c_shadow.cpp: shadowreflect_draw at 0x3bf470, 2284 bytes.
// classSHADOW::shadowreflect_draw: built on the shadowplanner_draw packet inlines; uses #pragma inline_depth(8) like that registered sibling

#ifndef RECOVERED_SHADOWREFLECT_DRAW_CPP
#define RECOVERED_SHADOWREFLECT_DRAW_CPP

// classSHADOW::shadowreflect_draw at 0x3bf470, 2284 bytes (c_shadow.cpp).
// Draws the reflection pass: every type-6 work is drawn mirrored about its
// floor height with the model's own lights, then a full-screen blend pass.


#pragma inline_depth(8)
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
    unsigned char pad0[24];
    unsigned char flag; // +24
    unsigned char pad1[3];
    int attr; // +28
    unsigned char pad2[32];
    int flag2; // +64
    unsigned char pad3[12];
};

struct MOD_PARTS_HEAD {
    unsigned short num; // +0
    unsigned short vnum; // +2
    unsigned char pad[12];
    MOD_PARTS_TBL tbl[1]; // +16
};

struct MOD_PARTS_WORK {
    int m0;
    unsigned int flag; // +4
    unsigned char pad[376];
};

class classMODEL {
public:
    unsigned char pad0[120];
    MOD_PARTS_HEAD *pParts; // +120
    MOD_PARTS_WORK *pPartsWork; // +124
    unsigned char pad1[220];
    float (*pLcol)[4]; // +348
    float (*pLdir)[4]; // +352
    unsigned int addr; // +356
};

struct SHADOW_MODEL_WORK {
    int type; // +0
    classMODEL *pMod; // +4
    classMODEL *pMod2; // +8
    int pad;
    sceVu0FVECTOR dir; // +16
    sceVu0FVECTOR pos; // +32
    unsigned short attr; // +48
    unsigned char id; // +50
    unsigned char alpha; // +51
    unsigned int uid; // +52
    int pad2[2];
};

class classSHADOW {
public:
    SHADOW_MODEL_WORK mWork[128];
    unsigned int mModel_num; // +0x2000
    void shadowreflect_draw(void);
};

struct GS { unsigned int pad[3]; u_long *p; };
extern GS GSYS;
extern QWORD *DAT_004b1f5c __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f60 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f64 __attribute__((section(".sdata")));
extern QWORD *DAT_004ecd3c;
extern char DAT_00564980[];
extern float DAT_004d3930[4][4];
extern float DAT_004d38b0[4][4];
extern char DAT_004ec4f0[];
extern unsigned char DAT_004ea14a;
struct LIGHT_SET { sceVu0FVECTOR v[2]; sceVu0FMATRIX m1; sceVu0FMATRIX m2; float pad[44]; };
extern LIGHT_SET DAT_004d3610[];

extern "C" QWORD *packet_set_light(void *, QWORD *, float (*)[4], float (*)[4]);
extern "C" QWORD *packet_obj_draw(void *, QWORD *, classMODEL *, unsigned int, unsigned int, int);
extern "C" void entry(void *, QWORD *, QWORD *, unsigned int);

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

inline void set_matrix(QWORD *&p, float (*wc)[4], float (*ws)[4])
{
    p->I32[0] = 0x10000000;
    p->I32[1] = 0;
    p->I32[2] = 0x01000404;
    p->I32[3] = 0x6c0803f0;
    DAT_004b1f5c = p;
    p++;
    Vu0CopyMatrixMoveW((float (*)[4])p, wc);
    Vu0CopyMatrixMoveW((float (*)[4])(p + 4), ws);
    p += 8;
    dma_close(p);
}

#define AD(d, r) (pPd->I64[0] = (d), pPd->I64[1] = (r), pPd++)
#define CLUT_PACKET() \
    dma_open(pPd, 0x10000000); \
    vif_open_in(pPd); \
    gif_open(pPd, 0x1000000000000000UL, 0xe); \
    AD(0x41efc00000000UL, 80); \
    AD(0, 81); \
    AD(0x1000000010UL, 82); \
    AD(0, 83); \
    gif_close(pPd, 0); \
    gif_open(pPd, 0x1800000000000000UL, 0xe); \
    { \
        u_long128 *clut128 = (u_long128 *)clut; \
        unsigned int cc; \
        unsigned int n; \
        for (cc = 0; cc < 64; cc++) { \
            n = (cc ^ (cc >> 1)) & 2; \
            pPd->I128 = clut128[cc ^ (n | (n << 1))]; \
            pPd++; \
        } \
    } \
    gif_close(pPd, 0); \
    gif_open(pPd, 0x1000000000000000UL, 0xe); \
    AD(0, 63); \
    gif_close(pPd, 1); \
    vif_close(pPd); \
    dma_close(pPd);

void classSHADOW::shadowreflect_draw(void)
{
    QWORD *pPd;
    QWORD *pTop;
    unsigned char vu;
    int cur_nuki;
    unsigned int i;

    pPd = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pTop = pPd;
    dma_open(pPd, 0x10000000);
    pPd->I32[0] = 0x13000000;
    pPd->I32[1] = 0;
    pPd->I32[2] = 0;
    pPd->I32[3] = 0;
    pPd++;
    dma_close(pPd);

    vu = 0;
    cur_nuki = -1;
    for (i = 0; i < mModel_num; i++) {
        SHADOW_MODEL_WORK *pWork = &mWork[i];
        if (pWork->type == 6) {
            classMODEL *pMod = pWork->pMod;
            sceVu0FMATRIX ws;
            sceVu0FMATRIX wc;
            sceVu0FMATRIX m;
            sceVu0FMATRIX ldir;
            sceVu0FMATRIX lcol;
            unsigned int k;

            sceVu0UnitMatrix(m);
            m[1][1] = -1.0f;
            m[3][1] = 2.0f * pWork->dir[0];
            sceVu0MulMatrix(ws, DAT_004d3930, m);
            sceVu0MulMatrix(wc, DAT_004d38b0, m);
            set_matrix(pPd, wc, ws);
            Vu0CopyMatrixMove(ldir, pMod->pLdir);
            Vu0CopyMatrixMove(lcol, pMod->pLcol);
            pPd = packet_set_light(DAT_00564980, pPd, lcol, ldir);
            if (pWork->pMod2 != 0) {
                classMODEL *pM = pWork->pMod2;
                pPd->I64[0] = ((u_long)pM->addr & 0xfffffff) << 32 | (pM->pParts->vnum << 2 | 0x30000000L);
                pPd->I32[2] = 0;
                pPd->I32[3] = pM->pParts->vnum << 18 | 0x6c000000;
                pPd++;
            } else {
                pPd->I64[0] = ((u_long)pMod->addr & 0xfffffff) << 32 | (pMod->pParts->vnum << 2 | 0x30000000L);
                pPd->I32[2] = 0;
                pPd->I32[3] = pMod->pParts->vnum << 18 | 0x6c000000;
                pPd++;
            }
            for (k = 0; k < pMod->pParts->num; k++) {
                MOD_PARTS_TBL *pTbl = &pMod->pParts->tbl[k];
                int nuki;
                if (!(pTbl->flag & 1)) continue;
                if (!(pTbl->flag2 & 2)) continue;
                if (!(pMod->pPartsWork[k].flag & 0x3000000)) continue;
                if (pTbl->attr & 2) {
                    nuki = 1;
                } else {
                    nuki = 0;
                }
                if (cur_nuki != nuki) {
                    cur_nuki = nuki;
                    dma_open(pPd, 0x10000000);
                    vif_open(pPd);
                    gif_open(pPd, 0x1000000000000000UL, 0xe);
                    if (nuki) {
                        AD(0x5020b, 71);
                    } else {
                        AD(0x5020a, 71);
                    }
                    gif_close(pPd, 1);
                    vif_close(pPd);
                    dma_close(pPd);
                }
                if (!vu) {
                    vu = 1;
                    pPd = packet_obj_draw(DAT_00564980, pPd, pMod, k, 0, 0);
                } else {
                    pPd = packet_obj_draw(DAT_00564980, pPd, pMod, k, 20, 0);
                }
            }
        }
    }

    {
        int id = DAT_004ea14a;
        pPd->I32[0] = 0x30000004;
        pPd->I32[1] = (unsigned int)DAT_004d3610[id].m1;
        pPd->I32[2] = 0x01000404;
        pPd->I32[3] = 0x6c0403f0;
        pPd++;
        pPd->I32[0] = 0x30000004;
        pPd->I32[1] = (unsigned int)DAT_004d3610[id].m2;
        pPd->I32[2] = 0x01000404;
        pPd->I32[3] = 0x6c0403f4;
        pPd++;
    }
    dma_open(pPd, 0x10000000);
    pPd->I32[0] = 0x13000000;
    pPd->I32[1] = 0;
    pPd->I32[2] = 0;
    pPd->I32[3] = 0;
    pPd++;
    dma_close(pPd);

    dma_open(pPd, 0x10000000);
    vif_open(pPd);
    gif_open(pPd, 0x1000000000000000UL, 0xe);
    AD(0x80000, 76);
    AD(0x310000b0, 78);
    AD(0x517fd, 71);
    AD(GSYS.p[8], 25);
    AD(0, 9);
    AD(0x310000b0, 79);
    AD(0x5020b, 72);
    AD(0, 75);
    AD(GSYS.p[4], 77);
    AD(0xdf000001ff0000UL, 65);
    AD(1, 70);
    AD(97, 21);
    gif_close(pPd, 1);
    vif_close(pPd);
    dma_close(pPd);

    {
        QWORD *pEnd = pPd;
        dma_open(pPd, 0x70000000);
        DAT_004ecd3c = pPd;
        entry(DAT_004ec4f0, pTop, pEnd, 5);
    }
}

#endif
