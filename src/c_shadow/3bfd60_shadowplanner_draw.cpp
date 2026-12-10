// Recovered from c_shadow.cpp: shadowplanner_draw at 0x3bfd60, 7456 bytes.

#ifndef RECOVERED_SHADOWPLANNER_DRAW_CPP
#define RECOVERED_SHADOWPLANNER_DRAW_CPP

#pragma inline_depth(8)
// shadowplanner_draw draft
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
    unsigned char pad2[48];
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
    unsigned char pad1[228];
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
    void shadowplanner_draw(void);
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
extern "C" void Vu0_make_matrix_shadow(float (*)[4], float *, float *);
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

#define TEST_PACKET(nk) \
    if (nk) { \
        if (pWork->attr & 1) { \
            AD(0x5020b, 71); \
        } else { \
            AD(0x3020b, 71); \
        } \
    } else { \
        if (pWork->attr & 1) { \
            AD(0x5020a, 71); \
        } else { \
            AD(0x3020a, 71); \
        } \
    }

void classSHADOW::shadowplanner_draw(void)
{
    QWORD *pPd;
    QWORD *pTop;
    sceVu0FMATRIX ldir;
    sceVu0FMATRIX lcol;
    unsigned int clut[256];

    pPd = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pTop = pPd;
    dma_open(pPd, 0x10000000);
    pPd->I32[0] = 0x13000000;
    pPd->I32[1] = 0;
    pPd->I32[2] = 0;
    pPd->I32[3] = 0;
    pPd++;
    dma_close(pPd);

    sceVu0UnitMatrix(ldir);
    sceVu0UnitMatrix(lcol);
    lcol[0][0] = 0.0f;
    lcol[1][1] = 0.0f;
    lcol[2][2] = 0.0f;
    lcol[3][3] = 0.0f;
    pPd = packet_set_light(DAT_00564980, pPd, lcol, ldir);

    {
        unsigned int i;
        for (i = 0; i < 256; i++) {
            clut[i] = 0xff00;
        }
    }
    {
        unsigned int i;
        for (i = 0; i < 4; i++) {
            clut[248 + i] &= (((16 << i) ^ 0xf0) | 0xf) << 8;
        }
    }
    CLUT_PACKET();

    dma_open(pPd, 0x10000000);
    vif_open(pPd);
    gif_open(pPd, 0x1000000000000000UL, 0xe);
    AD(0x790000007000UL, 25);
    AD(0x1310000b0UL, 79);
    AD(0x3040a, 72);
    AD(0x2003df8e25b20000UL, 7);
    AD(0x80078, 77);
    AD(0x37c007fc00aUL, 9);
    AD(790, 0);
    AD(0, 21);
    {
        unsigned int j;
        for (j = 0; j < 8; j++) {
            AD((u_long)(j * 64) | (u_long)(j * 64 + 63) << 16 | 0xdf000000000000UL, 65);
            AD(0x80008, 3);
            AD(0xffffffff79007000UL, 13);
            AD(0x0e092009, 3);
            AD(0xffffffff87009000UL, 5);
        }
    }
    AD(0, 63);
    AD(0x1310000b0UL, 78);
    AD(0x3040b, 71);
    AD(GSYS.p[8], 25);
    gif_close(pPd, 1);
    vif_close(pPd);
    dma_close(pPd);

    {
        unsigned char vu = 0;
        unsigned char alpha = 64;
        unsigned char cur_id = 255;
        unsigned char cur_attr = 255;
        unsigned int cur_uid = 0xffffffff;
        int cur_nuki = -1;
        unsigned int i;

        for (i = 0; i < mModel_num; i++) {
            SHADOW_MODEL_WORK *pWork = &mWork[i];
            if (pWork->type == 2) {
                classMODEL *pMod = pWork->pMod;
                sceVu0FMATRIX ws;
                sceVu0FMATRIX wc;
                sceVu0FMATRIX m;
                sceVu0FVECTOR p;
                sceVu0FVECTOR light_dir;
                unsigned int k;

                alpha = pWork->alpha;
                if (cur_uid != pWork->uid) {
                    cur_uid = pWork->uid;
                    Vu0CopyVector(p, pWork->pos);
                    sceVu0ScaleVector(light_dir, pWork->dir, -1.0f);
                    Vu0_make_matrix_shadow(m, p, light_dir);
                    sceVu0MulMatrix(ws, DAT_004d3930, m);
                    sceVu0MulMatrix(wc, DAT_004d38b0, m);
                    set_matrix(pPd, wc, ws);
                }
                if (cur_id != pWork->id || cur_attr != pWork->attr) {
                    cur_id = pWork->id;
                    cur_attr = pWork->attr;
                    dma_open(pPd, 0x10000000);
                    vif_open(pPd);
                    gif_open(pPd, 0x1000000000000000UL, 0xe);
                    if (pWork->attr & 2) {
                        AD((u_long)(unsigned int)~((1 << pWork->id) << 8) << 32 | 0x80078, 76);
                    } else {
                        AD((u_long)(unsigned int)~((17 << pWork->id) << 8) << 32 | 0x80078, 76);
                    }
                    TEST_PACKET(cur_nuki)
                    AD(0x1310000b0UL, 78);
                    AD(0x80000000aaUL, 66);
                    gif_close(pPd, 1);
                    vif_close(pPd);
                    dma_close(pPd);
                }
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
                    if (!(pTbl->flag & 2)) continue;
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
                        TEST_PACKET(nuki)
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
        AD(1, 26);
        AD(0x790000007000UL, 25);
        AD(0x1310000b0UL, 79);
        AD(0x30000, 72);
        AD(0, 21);
        AD(0xff00000000UL, 59);
        AD(0x700007fc00aUL, 9);
        AD(0x2003df8e64220f00UL, 7);
        AD(0x3fff02080078UL, 77);
        AD(790, 0);
        {
            unsigned int j;
            for (j = 0; j < 16; j++) {
                AD((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0x1c0000000000000UL, 65);
                AD(0x80008, 3);
                AD(0xffffffff79007080UL, 13);
                AD(0x1c092009, 3);
                AD(0xffffffff95009080UL, 5);
            }
        }
        AD(0, 63);
        gif_close(pPd, 1);
        vif_close(pPd);
        dma_close(pPd);

        {
            unsigned int i;
            for (i = 0; i < 256; i++) {
                if ((((i >> 4) ^ 0xf) & (i ^ 0xf)) & 0xf) {
                    clut[i] = (128 - alpha) << 24;
                } else {
                    clut[i] = 0x80808080;
                }
            }
        }
        CLUT_PACKET();

        dma_open(pPd, 0x10000000);
        vif_open(pPd);
        gif_open(pPd, 0x1000000000000000UL, 0xe);
        AD(0x2003df8e25b20f00UL, 7);
        AD(0xff00000000080000UL, 77);
        AD(0x37c007fc00aUL, 9);
        AD(854, 0);
        AD(96, 21);
        AD(0x8000000089UL, 67);
        {
            unsigned int j;
            for (j = 0; j < 16; j++) {
                AD((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0xdf000000000000UL, 65);
                AD(0x100010, 3);
                AD(0xffffffff79007000UL, 13);
                AD(0x0e102010, 3);
                AD(0xffffffff87009000UL, 5);
            }
        }
        AD(0, 63);
        gif_close(pPd, 1);
        vif_close(pPd);
        dma_close(pPd);

        dma_open(pPd, 0x10000000);
        vif_open(pPd);
        gif_open(pPd, 0x1000000000000000UL, 0xe);
        AD(0xff00000000080000UL, 76);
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
            entry(DAT_004ec4f0, pTop, pEnd, 12);
        }
    }
}

#endif
