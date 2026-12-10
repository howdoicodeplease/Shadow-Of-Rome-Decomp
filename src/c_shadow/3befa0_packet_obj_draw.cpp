// Recovered from c_shadow.cpp: packet_obj_draw at 0x3befa0, 540 bytes.
// big10 clean C

// Recovered from c_shadow.cpp: packet_obj_draw at 0x3befa0, 540 bytes.

#ifndef RECOVERED_PACKET_OBJ_DRAW_CPP
#define RECOVERED_PACKET_OBJ_DRAW_CPP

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

struct MOD_PARTS_WORK {
    unsigned char pad0[104];
    u_long *pTex[22];               // +104
    QWORD tag;                      // +192
    QWORD data[11];                 // +208
};

class classMODEL_BASE {
public:
    unsigned char pad0[124];
    MOD_PARTS_WORK *pPartsWork;     // +124
    unsigned char pad1[416 - 128];
    u_long **ppVu;                  // +416
};

class classSHADOW {
public:
    QWORD *packet_obj_draw(QWORD *p, classMODEL_BASE *pModel_base, unsigned int parts_no, unsigned int vu_type, int fix_alpha);
};

extern QWORD *DAT_004b1f5c __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f60 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f64 __attribute__((section(".sdata")));
extern unsigned char DAT_004ea14a;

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

inline void vif_open(QWORD *&p, unsigned int code)
{
    p->I32[0] = 0;
    p->I32[1] = 0;
    p->I32[2] = code;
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

QWORD *classSHADOW::packet_obj_draw(QWORD *p, classMODEL_BASE *pModel_base, unsigned int parts_no, unsigned int vu_type, int fix_alpha)
{
    dma_open(p, 0x10000000);
    vif_open(p, 0x1000404);
    gif_open(p, 0x1000000000000000UL, 0xe);
    {
        QWORD *q = p;
        p++;
        q->I128 = ((QWORD *)&pModel_base->pPartsWork[parts_no])[12].I128;
    }
    gif_close(p, 1);
    vif_close(p);
    p->I32[0] = 0x20000000;
    p->I32[1] = 0xffffffcf;
    p->I32[2] = 0x700103ee;
    p->I32[3] = pModel_base->pPartsWork[parts_no].data[1].I32[0];
    if (fix_alpha != -1)
        p->I32[3] = fix_alpha;
    dma_close(p + 1);
    p++;
    p->I64[0] = (u_long)((unsigned int)pModel_base->pPartsWork[parts_no].data & 0xfffffff) << 32 | 0x30000003;
    p->I32[2] = 0x10000000;
    p->I32[3] = 0;
    p++;
    p->I64[0] = *pModel_base->ppVu[vu_type];
    p->I64[1] = 0;
    p++;
    p->I64[0] = *pModel_base->pPartsWork[parts_no].pTex[DAT_004ea14a];
    p->I64[1] = 0;
    p++;
    return p;
}

#endif
