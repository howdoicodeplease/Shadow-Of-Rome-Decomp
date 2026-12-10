// Recovered from c_system.cpp: wbuf_swap at 0x1e92d0, 340 bytes.
// inline_miner clean C, #pragma opt_propagation off

#ifndef RECOVERED_WBUF_SWAP_CPP
#define RECOVERED_WBUF_SWAP_CPP

// classSYSTEM::wbuf_swap at 0x1e92d0, 340 bytes.
// Swaps the double buffer: picks the back buffer's draw or clear packet by
// the draw mode, sets its XY offset (half a line lower on odd fields), as
// in the shared env packet, kicks it to the display list, then writes the
// front buffer's PMODE and DISPLAY1 registers and points the system at it.

typedef unsigned long u_long;
typedef unsigned int QWORD[4];
typedef unsigned int u_int;

typedef struct {
    u_long EN1:1;
    u_long EN2:1;
    u_long CRTMD:3;
    u_long MMOD:1;
    u_long AMOD:1;
    u_long SLBG:1;
    u_long ALP:8;
    u_long p0:16;
    u_long p1:32;
} sceGsPmode;

typedef struct {
    sceGsPmode pmode;
    u_long smode2;
    u_long dispfb;
    u_long display;
    u_long bgcolor;
} sceGsDispEnv;

typedef struct {
    sceGsDispEnv disp[2];
    char pad[816 - 80];
} sceGsDBuffDc;

struct WBUF_DISP {
    sceGsDispEnv disp;
    u_long pad[2];
};

struct WBUF_DRAW_PKT {
    u_long dmatag;
    u_int vif0;
    u_int vif1;
    u_long giftag[2];
    u_long ad[13][2];
    u_long endtag;
    u_int end0;
    u_int end1;
};

struct WBUF_CLEAR_PKT {
    u_long dmatag;
    u_int vif0;
    u_int vif1;
    u_long giftag[2];
    u_long ad[8][2];
    u_long endtag;
    u_int end0;
    u_int end1;
};

struct SWAP_GS_ENV {
    u_long dmatag;
    u_int vif0;
    u_int vif1;
    u_long giftag[2];
    u_long ad[8][2];
};

class classDISPLAY_LIST {
public:
    void entry(void *pTop, void *pEnd, unsigned int displv);
};

class classSYSTEM {
public:
    char pad0[10];
    unsigned char m0a;
    unsigned char m0b;
    char pad1[0x213c - 0xc];
    WBUF_CLEAR_PKT *mpClear;
    WBUF_DISP *mpDisp;
    char pad2[0x2280 - 0x2144];
    u_long m2280;
    u_long m2288;
    u_long m2290;
    u_long m2298;
    SWAP_GS_ENV m22a0;
    char pad3[0x2360 - 0x2340];
    u_long m2360;
    u_long m2368;
    char pad4[0x23b0 - 0x2370];
    classDISPLAY_LIST mDisplay_list;
    char pad5[0x26b0 - 0x23b1];
    WBUF_DISP mDisp[2];
    WBUF_DRAW_PKT mDraw[2];
    WBUF_CLEAR_PKT mClear[2];
    void wbuf_swap(void);
};

#pragma opt_propagation off
#define UNCACHED(p) ((unsigned short *)((u_int)(p) | 0x30000000))

void classSYSTEM::wbuf_swap(void)
{
    SWAP_GS_ENV *pSe;
    int wb_id;
    QWORD *pDmaEn;
    QWORD *pEnd;
    unsigned short *pXy_ofs;
    short Ofs_y;

    wb_id = m0a ^ 1;
    switch (m0b) {
    case 0:
        pSe = (SWAP_GS_ENV *)&mDraw[wb_id];
        pEnd = (QWORD *)&((WBUF_DRAW_PKT *)pSe)->endtag;
        break;
    case 1:
    case 2:
        pSe = (SWAP_GS_ENV *)&mClear[wb_id];
        pEnd = (QWORD *)&((WBUF_CLEAR_PKT *)pSe)->endtag;
        break;
    }
    Ofs_y = ((*(volatile u_int *)0x12001000 >> 10) & 8) + 0x7900;
    pXy_ofs = UNCACHED(&pSe->ad[2][0]);
    pXy_ofs[0] = 0x7000;
    pXy_ofs[2] = Ofs_y;
    pXy_ofs[8] = 0x7000;
    pXy_ofs[10] = Ofs_y;
    pXy_ofs = UNCACHED(&m22a0);
    pXy_ofs[0] = 0x7000;
    pXy_ofs[2] = Ofs_y;
    pXy_ofs[8] = 0x7000;
    pXy_ofs[10] = Ofs_y;
    mDisplay_list.entry(pSe, pEnd, 0);
    *(volatile u_long *)0x12000000 = *(u_long *)&mDisp[wb_id].disp.pmode;
    *(volatile u_long *)0x12000080 = mDisp[wb_id].pad[1];
    m2280 = 0x80000;
    m2290 = 0x80000;
    mpDisp = &mDisp[wb_id];
    mpClear = (WBUF_CLEAR_PKT *)pSe;
    m2360 = 0x624020700;
    m2368 = 0x624020000;
}
#pragma opt_propagation reset

#endif
