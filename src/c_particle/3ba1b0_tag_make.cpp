// Recovered from c_particle.cpp: tag_make at 0x3ba1b0, 3148 bytes.
// big10 clean C

#ifndef RECOVERED_TAG_MAKE_CPP
#define RECOVERED_TAG_MAKE_CPP

typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

union QWORD {
    unsigned long I64[2];
    unsigned int I32[4];
    unsigned short I16[8];
    unsigned char I8[16];
    float F32[4];
    u_long128 I128;
} __attribute__((aligned(16)));

class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
    unsigned char _pad_0[10];
    unsigned char mLight_no; // +0xa
};

class classTEX_HANDLE {
public:
    unsigned long get_tex0(unsigned int no, unsigned int clut);
};

struct PARTICLE_HEADER {
    PARTICLE_HEADER *pNext;         // +0x0
    unsigned char _pad_4[4];
    unsigned char mFlag;            // +0x8
    unsigned char mPrio;            // +0x9
    unsigned short mAlpha;          // +0xa
    unsigned int mNum;              // +0xc
    QWORD *pVertex;                 // +0x10
    unsigned char *pColor;          // +0x14
    unsigned int *pSize;            // +0x18
    unsigned short *pRotation;      // +0x1c
    unsigned int mAddr;             // +0x20
    unsigned char mTop;             // +0x24
    unsigned char _pad_25;
    unsigned char mTex_no;          // +0x26
    unsigned char mClut_no;         // +0x27
    classTEX_HANDLE *pTex;          // +0x28
    void *pStart;                   // +0x2c
    void *pEnd;                     // +0x30
    unsigned int mParam;            // +0x34
    unsigned int mDepth;            // +0x38
};

struct PARTICLE_LIGHT {
    unsigned int mVal;
    unsigned char _pad[332];
};

class classPARTICLE {
public:
    unsigned int mpMat;             // +0x0
    PARTICLE_HEADER *mpHeader;      // +0x4
    void tag_make(PARTICLE_HEADER *pHeader, unsigned char flag);
};

extern classSYSTEM DAT_004ea140;
extern QWORD *DAT_004b1f5c __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f60 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f64 __attribute__((section(".sdata")));
extern QWORD *DAT_004ecd3c;
extern unsigned int DAT_00560980[];
extern unsigned short DAT_0040c500;
extern unsigned int DAT_0040c504;
extern float DAT_004d3a98;
extern float DAT_004d3a9c;

extern PARTICLE_LIGHT DAT_004d3620[];
extern PARTICLE_LIGHT DAT_004d3624[];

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

inline void gif_open(QWORD *&p, u_long tag, u_long regs)
{
    p->I64[0] = tag;
    p->I64[1] = regs;
    DAT_004b1f64 = p;
    p++;
}

inline void dma_tag(QWORD *&p, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    p->I32[0] = a;
    p->I32[1] = b;
    p->I32[2] = c;
    p->I32[3] = d;
    DAT_004b1f5c = p;
    p++;
}

#define AD(d, r) (p->I64[0] = (d), p->I64[1] = (r), p++)

void classPARTICLE::tag_make(PARTICLE_HEADER *pHeader, unsigned char flag)
{
    QWORD *p;
    QWORD *pTag_begin;
    QWORD *pTag_draw;
    unsigned int *pRot;
    unsigned int *pSin_cos;
    unsigned short *pRotation;
    unsigned int *pRot_dst;
    unsigned int r;
    unsigned int num;

    pRot = 0;
    if (pHeader->pRotation) {
        pRot = (unsigned int *)DAT_004ea140.packet_malloc((pHeader->mNum * 4 + 15) & ~15);
        pSin_cos = DAT_00560980;
        pRotation = pHeader->pRotation;
        pRot_dst = pRot;
        for (r = 0; r < pHeader->mNum / 4; r++) {
            pRot_dst[0] = pSin_cos[pRotation[0] & 0xfff];
            pRot_dst[1] = pSin_cos[pRotation[1] & 0xfff];
            pRot_dst[2] = pSin_cos[pRotation[2] & 0xfff];
            pRot_dst[3] = pSin_cos[pRotation[3] & 0xfff];
            pRot_dst += 4;
            pRotation += 4;
        }
        pRotation = pHeader->pRotation;
        for (r *= 4; r < pHeader->mNum; r++) {
            pRot[r] = pSin_cos[pRotation[r] & 0xfff];
        }
    }

    p = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pTag_begin = p;
    p->I32[0] = 0x10000000;
    p->I32[1] = 0;
    p->I32[2] = 0x11000000;
    p->I32[3] = 0;
    DAT_004b1f5c = p;
    p++;
    p->I32[0] = 0x3000024;
    p->I32[1] = 0x20001e2;
    p->I32[2] = 0;
    DAT_004b1f60 = p;
    p++;
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(0x51001, 71);
    AD(pHeader->pTex->get_tex0(pHeader->mTex_no, pHeader->mClut_no), 6);
    AD((long)(int)(pHeader->mAlpha & 0xff) | ((pHeader->mAlpha & 0xff00) << 24), 66);
    gif_close(p, 1);
    vif_close(p);
    dma_close(p);
    p[0].I32[0] = (pHeader->mTop >> 1) | 0x30000000;
    p[0].I32[1] = pHeader->mAddr;
    p[0].I32[2] = 0x1000404;
    p[0].I32[3] = (pHeader->mTop << 16) | 0x6d000000;
    p[1].I32[0] = 0x10000000;
    p[1].I32[1] = 0;
    p[1].I32[2] = 0x1000404;
    p[1].I32[3] = 0x6c010023;
    DAT_004b1f5c = p + 1;
    p += 2;
    p->I32[0] = pHeader->mFlag;
    p->I32[1] = pHeader->mParam;
    p->F32[2] = DAT_004d3a98;
    p->F32[3] = DAT_004d3a9c;
    dma_close(p + 1);
    if (flag) {
        p++;
        p->I32[0] = 0x30000004;
        p->I32[1] = mpMat;
        p->I32[2] = 0x1000404;
        p->I32[3] = 0x6c0403e8;
        p++;
        p->I32[0] = DAT_0040c500 | 0x30000000;
        p->I32[1] = DAT_0040c504;
        p->I32[2] = 0;
        p->I32[3] = 0;
        p++;
    } else {
        p[1].I32[0] = 0x10000000;
        p[1].I32[1] = 0;
        p[1].I32[2] = 0;
        p[1].I32[3] = 0x14000000;
        DAT_004b1f5c = p + 1;
        p += 2;
    }
    p->I32[0] = 0x60000000;
    p->I32[1] = 0;
    p->I32[2] = 0;
    p->I32[3] = 0;
    DAT_004ecd3c = p + 1;
    DAT_004b1f5c = p;

    p = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pTag_draw = p;
    num = pHeader->mNum;
    switch (pHeader->mFlag) {
    case 0:
    case 1: {
        unsigned int draw_num;
        unsigned int draw_index;
        p->I32[0] = 0x10000000;
        p->I32[1] = 0;
        p->I32[2] = 0x20000000;
        p->I32[3] = 0x3f3f3f3f;
        DAT_004b1f5c = p;
        p++;
        p->I32[0] = 0;
        p->I32[1] = 0;
        p->I32[2] = 0;
        DAT_004b1f60 = p;
        p++;
        gif_open(p, 0x1000000000000000UL, 0xe);
        AD(342, 0);
        gif_close(p, 1);
        vif_close(p);
        dma_close(p);
        for (draw_index = 0; draw_index < pHeader->mNum; draw_index += 32) {
            draw_num = (num > 32) ? 32 : num;
            dma_tag(p, 0x10000000, 0, 0x1000404, 0x6c018000);
            p->I64[0] = (u_long)draw_num | 0x5000000000008000UL;
            p->I64[1] = 0x43431;
            p++;
            dma_close(p);
            if (draw_num < 32) draw_num = (draw_num + 15) & ~15;
            p->I32[0] = draw_num | 0x30000000;
            p->I32[1] = (unsigned int)(pHeader->pVertex + draw_index);
            p->I32[2] = 0x1000103;
            p->I32[3] = (draw_num << 16) | 0x6c008001;
            p++;
            p->I32[0] = (draw_num >> 2) | 0x30000000;
            p->I32[1] = (unsigned int)(pHeader->pSize + draw_index);
            p->I32[2] = 0x1000103;
            p->I32[3] = (draw_num << 16) | 0x6e008003;
            p++;
            p->I32[0] = (draw_num >> 4) | 0x30000000;
            p->I32[1] = (unsigned int)(pHeader->pColor + draw_index);
            p->I32[2] = 0x1000103;
            p->I32[3] = (draw_num << 16) | 0x72008002;
            p++;
            p->I32[0] = 0x10000000;
            p->I32[1] = 0;
            p->I32[2] = 0;
            p->I32[3] = 0x17000000;
            DAT_004b1f5c = p;
            p++;
            num -= 32;
        }
        break;
    }
    case 2:
    case 3: {
        unsigned int draw_num;
        unsigned int draw_index;
        p->I32[0] = 0x10000000;
        p->I32[1] = 0;
        p->I32[2] = 0;
        p->I32[3] = 0;
        DAT_004b1f5c = p;
        p++;
        p->I32[0] = 0;
        p->I32[1] = 0;
        p->I32[2] = 0;
        DAT_004b1f60 = p;
        p++;
        gif_open(p, 0x1000000000000000UL, 0xe);
        AD(340, 0);
        gif_close(p, 1);
        vif_close(p);
        dma_close(p);
        for (draw_index = 0; draw_index < pHeader->mNum; draw_index += 32) {
            draw_num = (num > 32) ? 32 : num;
            dma_tag(p, 0x10000000, 0, 0x1000404, 0x6c018000);
            p->I64[0] = (u_long)draw_num | 0x9000000000008000UL;
            p->I64[1] = 0x434343431UL;
            p++;
            dma_close(p);
            if (draw_num < 32) draw_num = (draw_num + 15) & ~15;
            p->I32[0] = draw_num | 0x30000000;
            p->I32[1] = (unsigned int)(pHeader->pVertex + draw_index);
            p->I32[2] = 0x1000103;
            p->I32[3] = (draw_num << 16) | 0x6c008001;
            p++;
            p->I32[0] = (draw_num >> 2) | 0x30000000;
            p->I32[1] = (unsigned int)(pHeader->pSize + draw_index);
            p->I32[2] = 0x1000103;
            p->I32[3] = (draw_num << 16) | 0x6e008003;
            p++;
            p->I32[0] = 0x10000000;
            p->I32[1] = 0;
            p->I32[2] = 0x20000000;
            p->I32[3] = 0x3f3f3f3f;
            DAT_004b1f5c = p;
            p++;
            p->I32[0] = (draw_num >> 4) | 0x30000000;
            p->I32[1] = (unsigned int)(pHeader->pColor + draw_index);
            p->I32[2] = 0x1000103;
            p->I32[3] = (draw_num << 16) | 0x72008002;
            p++;
            p->I32[0] = 0x10000000;
            p->I32[1] = 0;
            p->I32[2] = 0x20000000;
            p->I32[3] = 0xf0f0f0f0;
            p++;
            p->I32[0] = (draw_num >> 2) | 0x30000000;
            p->I32[1] = (unsigned int)(pRot + draw_index);
            p->I32[2] = 0x1000103;
            p->I32[3] = (draw_num << 16) | 0x75008002;
            p++;
            p->I32[0] = 0x10000000;
            p->I32[1] = 0;
            p->I32[2] = 0;
            p->I32[3] = 0x17000000;
            DAT_004b1f5c = p;
            p++;
            num -= 32;
        }
        break;
    }
    }
    p->I32[0] = 0x60000000;
    p->I32[1] = 0;
    p->I32[2] = 0;
    p->I32[3] = 0;
    DAT_004ecd3c = p + 1;

    p = (QWORD *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pHeader->pStart = p;
    p->I32[0] = 0x50000000;
    p->I32[1] = (unsigned int)pTag_begin;
    p->I32[2] = 0;
    p->I32[3] = 0;
    p++;
    p->I32[0] = 0x50000000;
    p->I32[1] = (unsigned int)pTag_draw;
    p->I32[2] = 0;
    p->I32[3] = 0;
    p++;
    p->I32[0] = 0x10000000;
    p->I32[1] = 0;
    p->I32[2] = 0x11000000;
    p->I32[3] = 0;
    DAT_004b1f5c = p;
    p++;
    p->I32[0] = DAT_004d3620[DAT_004ea140.mLight_no].mVal;
    p->I32[1] = DAT_004d3624[DAT_004ea140.mLight_no].mVal;
    p->I32[2] = 0x1000404;
    p->I32[3] = 0;
    p++;
    dma_close(p);
    pHeader->pEnd = p;
    p->I32[0] = 0x70000000;
    p->I32[1] = 0;
    p->I32[2] = 0x11000000;
    p->I32[3] = 0;
    DAT_004b1f5c = p;
    DAT_004ecd3c = p + 1;
}

#endif
