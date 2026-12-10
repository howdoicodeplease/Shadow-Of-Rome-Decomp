// Recovered from c_water.cpp: scr0_stencil_tag at 0x305940, 2444 bytes.
// classWATER_SURFACE::scr0_stencil_tag, clean C

// classWATER_SURFACE::scr0_stencil_tag at 0x305940 (c_water.cpp)
// Builds the DMA chain that renders the mirrored scene into the stencil
// area for the water surface: GS setup and a cleared 256-pixel area, then a
// chain that uploads the mirrored world-screen and world-clip matrices and
// calls the screen's OT, then restores the frame registers.

#ifndef RECOVERED_SCR0_STENCIL_TAG_CPP
#define RECOVERED_SCR0_STENCIL_TAG_CPP

#include "include/vu0.h"

typedef unsigned int u_long128 __attribute__((mode(TI)));

class QWORD {
public:
    unsigned long I64[2];
};

struct sceVif1Packet {
    unsigned int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    unsigned int *pVifCode;
};

struct sceGifTag {
    unsigned long NLOOP:15;
    unsigned long EOP:1;
    unsigned long pad16:16;
    unsigned long id:14;
    unsigned long PRE:1;
    unsigned long PRIM:11;
    unsigned long FLG:2;
    unsigned long NREG:4;
    unsigned long REGS0:4;
    unsigned long REGS1:4;
    unsigned long REGS2:4;
    unsigned long REGS3:4;
    unsigned long REGS4:4;
    unsigned long REGS5:4;
    unsigned long REGS6:4;
    unsigned long REGS7:4;
    unsigned long REGS8:4;
    unsigned long REGS9:4;
    unsigned long REGS10:4;
    unsigned long REGS11:4;
    unsigned long REGS12:4;
    unsigned long REGS13:4;
    unsigned long REGS14:4;
    unsigned long REGS15:4;
} __attribute__((aligned(16)));

struct FMATRIX {
    float m[4][4];
};

class GLOBAL_MATRIX {
public:
    FMATRIX prj;        // +0x000
    FMATRIX vs2;        // +0x040
    FMATRIX ws;         // +0x080
    FMATRIX ws2;        // +0x0c0
    FMATRIX wv;         // +0x100
    FMATRIX pad140;     // +0x140
    FMATRIX pad180;     // +0x180
    FMATRIX vs;         // +0x1c0
    FMATRIX wclip;      // +0x200
    FMATRIX pad240;     // +0x240
    FMATRIX prj2;       // +0x280
};

// One per frame buffer, just before the global matrices.
struct SCR_MATRIX {
    unsigned char pad0[32];
    FMATRIX wc;         // +0x20
    FMATRIX ws;         // +0x60
    unsigned char padA0[176];
};

struct GS_ENV {
    unsigned char pad0[64];
    unsigned long xyoffset;     // +0x40
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int size);
};

class classSCR {
public:
    void entry(QWORD *pOt, int n);
};

class classWATER_SURFACE {
public:
    unsigned char pad0[20];
    float m14;                  // +0x14
    void scr0_stencil_tag(sceVif1Packet *p);
};

extern classSYSTEM DAT_004ea140;
extern unsigned char DAT_004ea14a;
extern SCR_MATRIX DAT_004d3610[2];
extern GLOBAL_MATRIX DAT_004d38b0;
extern classSCR DAT_004c45c0;
extern float DAT_004c8b7c;
extern float DAT_004e4820;
extern float DAT_004e4824;
extern void *DAT_004ecd3c;
extern GS_ENV *DAT_004ec27c;

extern "C" {
void sceVif1PkOpenDirectCode(sceVif1Packet *, int);
void sceVif1PkCloseDirectCode(sceVif1Packet *);
void sceVif1PkOpenGifTag(sceVif1Packet *, u_long128);
void sceVif1PkCloseGifTag(sceVif1Packet *);
void sceVif1PkAddGsAD(sceVif1Packet *, unsigned int, unsigned long);
void FUN_001026b0(sceVif1Packet *, u_long128 *);         // sceVif1PkInit
void FUN_001026c0(sceVif1Packet *);                      // sceVif1PkReset
void *FUN_001026d0(sceVif1Packet *);                     // sceVif1PkTerminate
void FUN_00102728(sceVif1Packet *, unsigned int);        // sceVif1PkCnt
void FUN_00102780(sceVif1Packet *, void *, unsigned int); // sceVif1PkNext
void FUN_001027f0(sceVif1Packet *, void *, unsigned int, unsigned int, unsigned int, unsigned int); // sceVif1PkRef
void FUN_00102888(sceVif1Packet *, void *, unsigned int); // sceVif1PkCall
void FUN_00102be8(sceVif1Packet *, int, int);            // sceVif1PkAlign
void FUN_00102c68(sceVif1Packet *, unsigned int);        // sceVif1PkAddCode
void sceVu0ViewScreenMatrix(float (*m)[4], float scrz, float ax, float ay, float cx, float cy,
                            float zmin, float zmax, float nearz, float farz);
}

inline void make_prj(float (*m)[4], float nearz, float farz, float w, float h)
{
    sceVu0UnitMatrix(m);
    m[0][0] = 2.0f * nearz / (w + w);
    m[1][1] = 2.0f * nearz / (h + h);
    m[2][2] = (farz + nearz) / (farz - nearz);
    m[3][2] = -2.0f * (farz * nearz) / (farz - nearz);
    m[2][3] = 1.0f;
    m[3][3] = 0.0f;
}

// Screen matrix for the mirrored view (512x448 output at the 2048 centre).
inline void view_screen_set(float (*m)[4])
{
    float farz = DAT_004e4824;
    float nearz = DAT_004e4820;

    sceVu0ViewScreenMatrix(m, DAT_004c8b7c, 0.8f, 0.46666667f, 2048.0f, 2048.0f, 1.0f, 65535.0f, nearz, farz);
}

void classWATER_SURFACE::scr0_stencil_tag(sceVif1Packet *p)
{
    unsigned int wb_id;
    sceGifTag gif_tag;
    unsigned int zbuf_addr;
    int sc;
    QWORD *pNext_tag;

    wb_id = DAT_004ea14a;
    sceVif1PkOpenDirectCode(p, 0);
    gif_tag.NLOOP = 0;
    gif_tag.EOP = 1;
    gif_tag.PRE = 0;
    gif_tag.FLG = 0;
    gif_tag.NREG = 1;
    gif_tag.REGS0 = 14;
    sceVif1PkOpenGifTag(p, *(u_long128 *)&gif_tag);
    sceVif1PkAddGsAD(p, 0x4c, 0xa040078);
    sceVif1PkAddGsAD(p, 0x3b, 127UL | (127UL << 32));
    sceVif1PkAddGsAD(p, 0x45, 1);
    sceVif1PkAddGsAD(p, 0x44, 0x71603524UL | (0x60712435UL << 32));
    sceVif1PkAddGsAD(p, 0x47, 0x30000);
    zbuf_addr = 128;
    sceVif1PkAddGsAD(p, 0x4e, (unsigned long)zbuf_addr | 0x3a000000);
    sceVif1PkAddGsAD(p, 0x18, 28672UL | (30976UL << 32));
    for (sc = 0; sc < 256; sc += 32) {
        sceVif1PkAddGsAD(p, 0x40, (unsigned long)sc | ((unsigned long)(sc + 31) << 16) | (0x6fUL << 48));
        sceVif1PkAddGsAD(p, 0x00, 6);
        sceVif1PkAddGsAD(p, 0x01, 1UL << 32);
        sceVif1PkAddGsAD(p, 0x0d, 0);
        sceVif1PkAddGsAD(p, 0x05, 0xfff0fff0);
    }
    sceVif1PkAddGsAD(p, 0x40, 0xff0000UL | (0x6fUL << 48));
    sceVif1PkAddGsAD(p, 0x47, 0x517fd);
    sceVif1PkCloseGifTag(p);
    sceVif1PkCloseDirectCode(p);
    FUN_00102be8(p, 2, 0);
    pNext_tag = (QWORD *)p->pCurrent;
    FUN_00102780(p, 0, 0);
    FUN_00102be8(p, 2, 0);
    DAT_004ecd3c = FUN_001026d0(p);
    {
        sceVu0FMATRIX Ws_bak;
        sceVu0FMATRIX aspect_mat;
        sceVu0FMATRIX aspect_trans_mat;
        sceVu0FMATRIX aspect_inv_trans_mat;
        QWORD *pOffscreen_render_tag;
        float (*pMirror_Ws)[4];
        float (*pMirror_Wc)[4];

        sceVu0UnitMatrix(aspect_mat);
        sceVu0UnitMatrix(aspect_trans_mat);
        sceVu0UnitMatrix(aspect_inv_trans_mat);
        aspect_mat[0][0] = 0.5f;
        aspect_mat[1][1] = 0.5f;
        aspect_trans_mat[3][0] = 1920.0f;
        aspect_inv_trans_mat[3][0] = -2048.0f;
        aspect_trans_mat[3][1] = 1992.0f;
        aspect_inv_trans_mat[3][1] = -2048.0f;
        sceVu0CopyMatrix(Ws_bak, DAT_004d38b0.ws.m);
        sceVu0MulMatrix(DAT_004d38b0.ws.m, aspect_inv_trans_mat, DAT_004d38b0.ws.m);
        sceVu0MulMatrix(DAT_004d38b0.ws.m, aspect_mat, DAT_004d38b0.ws.m);
        sceVu0MulMatrix(DAT_004d38b0.ws.m, aspect_trans_mat, DAT_004d38b0.ws.m);
        sceVu0CopyMatrix(DAT_004d38b0.ws.m, Ws_bak);
        pOffscreen_render_tag = 0;
        pMirror_Ws = (float (*)[4])DAT_004ea140.packet_malloc(64);
        pMirror_Wc = (float (*)[4])DAT_004ea140.packet_malloc(64);
        {
            QWORD *pNew_tag;

            pNew_tag = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
            pNew_tag = (QWORD *)(((unsigned int)pNew_tag + 15) & ~15);
            ((unsigned int *)pNext_tag)[1] = (unsigned int)pNew_tag;
            FUN_001026b0(p, (u_long128 *)pNew_tag);
        }
        FUN_001026c0(p);
        FUN_00102728(p, 0);
        if (pOffscreen_render_tag) {
            FUN_00102888(p, pOffscreen_render_tag, 0);
        }
        {
            sceVu0FMATRIX Vc_bak;
            sceVu0FMATRIX mirror_mat;
            sceVu0FMATRIX vs_mat;
            sceVu0FMATRIX ws_mat;
            sceVu0FMATRIX wc_mat;
            float gsx;
            float gsy;
            float clipw;
            float cliph;
            float nearz;
            float farz;
            float scrz;
            float zmax;
            float zmin;
            QWORD *pOt;
            unsigned int i;

            sceVu0UnitMatrix(mirror_mat);
            mirror_mat[1][1] = -1.0f;
            mirror_mat[3][1] = 2.0f * m14;
            view_screen_set(vs_mat);
            sceVu0MulMatrix(ws_mat, vs_mat, DAT_004d38b0.wv.m);
            scrz = DAT_004c8b7c;
            nearz = DAT_004e4820;
            farz = DAT_004e4824;
            zmax = 2000.0f;
            gsx = nearz * zmax / scrz;
            gsy = nearz * zmax / scrz;
            make_prj(wc_mat, nearz, farz, gsx, gsy);
            sceVu0MulMatrix(wc_mat, wc_mat, DAT_004d38b0.wv.m);
            sceVu0MulMatrix(pMirror_Ws, ws_mat, mirror_mat);
            sceVu0MulMatrix(pMirror_Wc, wc_mat, mirror_mat);
            sceVu0MulMatrix(pMirror_Ws, aspect_inv_trans_mat, pMirror_Ws);
            sceVu0MulMatrix(pMirror_Ws, aspect_mat, pMirror_Ws);
            sceVu0MulMatrix(pMirror_Ws, aspect_trans_mat, pMirror_Ws);
            FUN_001027f0(p, pMirror_Wc, 4, 0x1000404, 0x6c0403f0, 0);
            FUN_001027f0(p, pMirror_Ws, 4, 0x1000404, 0x6c0403f4, 0);
            FUN_00102be8(p, 2, 0);
            pOt = (QWORD *)p->pCurrent;
            for (i = 0; i < 8; i++) {
                FUN_00102780(p, (QWORD *)p->pCurrent + 1, 0);
                FUN_00102be8(p, 2, 0);
            }
            FUN_00102c68(p, 0x10000000);
            FUN_00102c68(p, 0);
            FUN_001027f0(p, DAT_004d3610[wb_id].wc.m, 4, 0x1000404, 0x6c0403f0, 0);
            FUN_001027f0(p, DAT_004d3610[wb_id].ws.m, 4, 0x1000404, 0x6c0403f4, 0);
            FUN_00102be8(p, 2, 0);
            pNext_tag = (QWORD *)p->pCurrent;
            FUN_00102780(p, 0, 0);
            FUN_00102be8(p, 2, 0);
            DAT_004ecd3c = FUN_001026d0(p);
            sceVu0CopyMatrix(Vc_bak, DAT_004d38b0.wclip.m);
            sceVu0MulMatrix(DAT_004d38b0.wclip.m, DAT_004d38b0.wclip.m, mirror_mat);
            DAT_004c45c0.entry(pOt, 8);
            sceVu0CopyMatrix(DAT_004d38b0.wclip.m, Vc_bak);
        }
    }
    {
        QWORD *pNew_tag;

        pNew_tag = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
        pNew_tag = (QWORD *)(((unsigned int)pNew_tag + 15) & ~15);
        ((unsigned int *)pNext_tag)[1] = (unsigned int)pNew_tag;
        FUN_001026b0(p, (u_long128 *)pNew_tag);
    }
    FUN_001026c0(p);
    FUN_00102728(p, 0);
    FUN_00102c68(p, 0x13000000);
    FUN_00102c68(p, 0);
    sceVif1PkOpenDirectCode(p, 0);
    gif_tag.NLOOP = 0;
    gif_tag.EOP = 1;
    gif_tag.PRE = 0;
    gif_tag.FLG = 0;
    gif_tag.NREG = 1;
    gif_tag.REGS0 = 14;
    sceVif1PkOpenGifTag(p, *(u_long128 *)&gif_tag);
    sceVif1PkAddGsAD(p, 0x4c, (wb_id ? 0x80000UL : 0x80000UL) | 0xff00000000000000UL);
    sceVif1PkAddGsAD(p, 0x18, DAT_004ec27c->xyoffset);
    sceVif1PkAddGsAD(p, 0x40, 0x1ff0000UL | (0xdfUL << 48));
    sceVif1PkAddGsAD(p, 0x47, 0x517fd);
    sceVif1PkAddGsAD(p, 0x4e, 0x310000b0);
    sceVif1PkAddGsAD(p, 0x3f, 0);
    sceVif1PkAddGsAD(p, 0x45, 0);
    sceVif1PkCloseGifTag(p);
    sceVif1PkCloseDirectCode(p);
}

#endif
