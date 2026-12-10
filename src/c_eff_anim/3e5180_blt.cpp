// Recovered from c_eff_anim.cpp: blt at 0x3e5180, 448 bytes.
// exact; inline head_set(pLoadimage, tex0) + (unsigned long)NLOOP & 0x7fff

#ifndef RECOVERED_BLT_CPP
#define RECOVERED_BLT_CPP

typedef struct {
    unsigned long TBP0:14;
    unsigned long TBW:6;
    unsigned long PSM:6;
    unsigned long TW:4;
    unsigned long TH:4;
    unsigned long TCC:1;
    unsigned long TFX:2;
    unsigned long CBP:14;
    unsigned long CPSM:4;
    unsigned long CSM:1;
    unsigned long CSA:5;
    unsigned long CLD:3;
} sceGsTex0;

struct QWORD {
    unsigned long I64[2];
};

struct sceGsLoadImage {
    unsigned char body[0x50];
    struct {
        unsigned short NLOOP;
        unsigned short pad[3];
        unsigned long REGS;
    } giftag1;
};

struct LOADIMAGE_WK {
    QWORD dma_cnt;
    sceGsLoadImage loadimage;
    QWORD dma_ref;
    QWORD dma_end;
};

struct EFF_TEX {
    unsigned long tex0;
    char pad8[16];
};

struct EFFANIM_WK {
    void *pData;
    EFF_TEX *pTex;
    unsigned int tex_no;
    char padc[4];
    void **pPix;
    char pad14[0x20 - 0x14];
    unsigned int pix_no;
    char pad24[0x2c - 0x24];
};

class classSYSTEM {
public:
    void *packet_malloc(unsigned int);
};

class classDISPLAY_LIST {
public:
    void entry(void *, void *, unsigned int);
};

class classEFFANIM {
public:
    EFFANIM_WK mWk[1];
    int blt(unsigned int no);
};

extern classSYSTEM DAT_004ea140;
extern classDISPLAY_LIST DAT_004ec4f0;
extern unsigned int DAT_004ea170;

extern "C" int FUN_001014e0(void *, short, short, short, short, short, short, short);

#define TEX0_TBP(t) ((t) & 0x3fff)
#define TEX0_TBW(t) (((t) >> 14) & 0x3f)
#define TEX0_PSM(t) (((t) >> 20) & 0x3f)
#define TEX0_TW(t) (((t) >> 26) & 0xf)
#define TEX0_TH(t) (((t) >> 30) & 0xf)
#define DMA_ADDR(a) ((unsigned long)((unsigned int)(a) & 0xfffffff) << 32)

static inline void loadimage_head_set(LOADIMAGE_WK *pLoadimage, unsigned long tex0)
{
    pLoadimage->dma_cnt.I64[0] = 0x10000006;
    ((unsigned int *)&pLoadimage->dma_cnt)[2] = 0;
    ((unsigned int *)&pLoadimage->dma_cnt)[3] = 0x50000006;
    FUN_001014e0(&pLoadimage->loadimage, TEX0_TBP(tex0), TEX0_TBW(tex0), TEX0_PSM(tex0), 0, 0,
                 1 << TEX0_TW(tex0), 1 << TEX0_TH(tex0));
}

int classEFFANIM::blt(unsigned int no)
{
    LOADIMAGE_WK *pLoadimage;

    if (DAT_004ea170 & 0x10000000)
        return 0;
    if (mWk[no].pData) {
        pLoadimage = (LOADIMAGE_WK *)DAT_004ea140.packet_malloc(sizeof(LOADIMAGE_WK));
        if (!pLoadimage)
            return 0;
        loadimage_head_set(pLoadimage, mWk[no].pTex[mWk[no].tex_no].tex0);
        pLoadimage->dma_ref.I64[0] = DMA_ADDR(mWk[no].pPix[mWk[no].pix_no]) | (((unsigned long)pLoadimage->loadimage.giftag1.NLOOP & 0x7fff) | 0x30000000);
        ((unsigned int *)&pLoadimage->dma_ref)[2] = 0;
        ((unsigned int *)&pLoadimage->dma_ref)[3] = (pLoadimage->loadimage.giftag1.NLOOP & 0x7fff) | 0x50000000;
        pLoadimage->dma_end.I64[0] = 0x70000000;
        pLoadimage->dma_end.I64[1] = 0;
        DAT_004ec4f0.entry(pLoadimage, &pLoadimage->dma_end, 15);
    }
    return 1;
}

#endif
