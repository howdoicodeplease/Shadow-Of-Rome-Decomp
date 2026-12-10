// Recovered from c_water.cpp: make_draw_tag at 0x306ae0, 2072 bytes.
// Fable clean C

#ifndef RECOVERED_MAKE_DRAW_TAG_CPP
#define RECOVERED_MAKE_DRAW_TAG_CPP

// classWATER_SURFACE::make_draw_tag at 0x306ae0 (c_water.cpp), clean C.
// Allocates the largest free block of the heap, builds the VIF1 draw chain
// for every work buffer and path into it (reference tags that unpack the
// colour, vertex, height and slope rows in strips of 20 columns), then
// gives the unused tail of the block back to the heap.

typedef unsigned int u_long128 __attribute__((mode(TI)));

class classHEAP {
public:
    int get_left_space();
    void part_free(void *p, int size);
};

struct WATER_MCB {
    char id[4];
    WATER_MCB *next;
    classHEAP *pHeap;
    int pad;
};

struct sceVif1Packet {
    unsigned int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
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

struct WATER_PARAM {
    unsigned char active;
    unsigned char _pad_1[0x80 - 1];
};

struct WATER_DEFINE {
    unsigned char disp_lv;
    unsigned char pri;
    unsigned char active;
    signed char path_num;
    float min_pos_x;
    float min_pos_z;
    float max_pos_x;
    float max_pos_z;
    float height;
    float influence;
    float min_height;
    float max_height;
    float decline_rate;
    unsigned short x_div_num;
    unsigned short z_div_num;
    unsigned int reserved;
    WATER_PARAM param[4];
};

struct WATER_VERTEX {
    short x;
    short y;
    short z;
    short edge;
};

struct SCR_MATRIX {
    unsigned char pad0[16];
    unsigned int m10;
    unsigned int m14;
    unsigned char pad18[0x150 - 0x18];
};

class classWATER_SURFACE {
public:
    WATER_DEFINE mDefine_tbl;
    unsigned int mBe_flg;           // +0x230
    unsigned int mWidth;
    unsigned int mHeight;
    unsigned int mSize_x;
    unsigned int mSize_y;
    float *mpSpeed_buf[2];          // +0x244
    float *mpHeight_buf[2];         // +0x24c
    float *mpDiff_x_buf[2];         // +0x254
    float *mpDiff_z_buf[2];         // +0x25c
    WATER_VERTEX *mpVertex;         // +0x264
    unsigned int *mpColor[4];       // +0x268
    unsigned char _pad_278[0x284 - 0x278];
    void *mpTag_buffer;             // +0x284
    void *mpPacket[2][4];           // +0x288
    unsigned int release();
    unsigned int make_draw_tag();
};

extern WATER_MCB *Water;
extern classHEAP DAT_004bd6c0;
extern unsigned char DAT_004ea14a;
extern SCR_MATRIX DAT_004d3610[2];
extern const char DAT_004a0d70[];
extern const char DAT_004a0d90[];
extern const char DAT_004a0db0[];
extern const char DAT_004a0e00[];
extern const char DAT_004a0e20[];

extern "C" {
void *malloc(classHEAP *, unsigned int, int);
void FUN_00126f60(const char *, ...);
void FUN_001026b0(sceVif1Packet *, void *);
void FUN_001026c0(sceVif1Packet *);
void *FUN_001026d0(sceVif1Packet *);
void FUN_00102728(sceVif1Packet *, unsigned int);
void FUN_001027f0(sceVif1Packet *, void *, unsigned int, unsigned int, unsigned int, unsigned int);
void FUN_001028f8(sceVif1Packet *, unsigned int);
void FUN_001029a8(sceVif1Packet *, int, int, int, int);
void FUN_00102a38(sceVif1Packet *);
void FUN_00102be8(sceVif1Packet *, int, int);
void FUN_00102c68(sceVif1Packet *, unsigned int);
void FUN_00102c80(sceVif1Packet *, unsigned int);
void FUN_00102c98(sceVif1Packet *, u_long128);
}

static inline void water_free(void *p)
{
    if (p) {
        unsigned char *pMcb = (unsigned char *)p - 16;
        *pMcb = '-';
        FUN_00126f60(DAT_004a0d70, pMcb);
    }
}

static inline void *water_malloc(unsigned int size)
{
    WATER_MCB *p;
    classHEAP *pHeap = &DAT_004bd6c0;

    p = (WATER_MCB *)malloc(pHeap, size + 16, 16);

    if (!p) {
        return 0;
    }
    p->id[0] = 'W';
    p->id[1] = 'M';
    p->id[2] = 'C';
    p->id[3] = 'B';
    p->next = Water;
    p->pHeap = pHeap;
    Water = p;
    FUN_00126f60(DAT_004a0d90, p, size);
    return p + 1;
}

unsigned int classWATER_SURFACE::make_draw_tag()
{
    sceVif1Packet vif_packet;
    WATER_DEFINE *pDefine = &mDefine_tbl;
    sceVif1Packet *p;
    void *pPacket;
    int x;
    int y;
    int memory_size;
    unsigned int wb_id;
    int path;
    sceGifTag gif_tag;
    int use_size;
    char *pTag;
    classHEAP *pHeap;
    int i;

    water_free(mpTag_buffer);
    mpTag_buffer = 0;
    for (i = 0; i < 4; i++) {
        mpPacket[0][i] = 0;
        mpPacket[1][i] = 0;
    }
    p = &vif_packet;
    pHeap = &DAT_004bd6c0;
    memory_size = pHeap->get_left_space() - 80;
    if (memory_size <= 0) {
        return 0;
    }
    pTag = (char *)water_malloc(memory_size);
    if (!pTag) {
        release();
        return 0;
    }
    mpTag_buffer = pTag;
    pPacket = pTag;
    FUN_00126f60(DAT_004a0db0);
    FUN_00126f60(DAT_004a0e00, this);
    FUN_00126f60(DAT_004a0db0);
    for (wb_id = 0; wb_id < 2; wb_id++) {
        for (path = 0; path < pDefine->path_num; path++) {
            mpPacket[wb_id][path] = pPacket;
            FUN_001026b0(p, pPacket);
            FUN_001026c0(p);
            FUN_00102728(p, 0);
            for (y = 0; y < mHeight - 1; y++) {
                for (x = 0; x < mWidth; x += 20) {
                    unsigned int n = mWidth - x < 20 ? mWidth - x : 20;

                    FUN_001029a8(p, 0xc000, 108, 4, 4);
                    gif_tag.NLOOP = n * 2;
                    gif_tag.EOP = 1;
                    gif_tag.PRE = 0;
                    gif_tag.FLG = 0;
                    gif_tag.NREG = 3;
                    gif_tag.REGS0 = 2;
                    gif_tag.REGS1 = 1;
                    gif_tag.REGS2 = 4;
                    FUN_00102c98(p, *(u_long128 *)&gif_tag);
                    FUN_00102a38(p);
                    FUN_001027f0(p, &mpColor[path][x + y * mWidth], n >> 2, 0x1000106, 0x6e00c002 | (n << 16), 0);
                    FUN_001027f0(p, &mpColor[path][x + (y + 1) * mWidth], n >> 2, 0x1000106, 0x6e00c005 | (n << 16), 0);
                    FUN_001027f0(p, &mpVertex[x + y * mWidth], n >> 1, 0x1000106, 0x6d00c001 | (n << 16), 0);
                    FUN_001027f0(p, &mpVertex[x + (y + 1) * mWidth], n >> 1, 0x1000106, 0x6d00c004 | (n << 16), 0);
                    FUN_00102728(p, 0);
                    FUN_00102c68(p, 0x20000000);
                    FUN_00102c80(p, 0xf3f3f3f3);
                    FUN_001027f0(p, &mpHeight_buf[wb_id][x + (y + 1) * mSize_x + 4], n >> 2, 0x1000106, 0x7000c001 | (n << 16), 0);
                    FUN_001027f0(p, &mpHeight_buf[wb_id][x + (y + 2) * mSize_x + 4], n >> 2, 0x1000106, 0x7000c004 | (n << 16), 0);
                    FUN_001027f0(p, &mpDiff_z_buf[wb_id][x + (y + 1) * mSize_x + 4], n >> 2, 0x1000106, 0x7000c003 | (n << 16), 0);
                    FUN_001027f0(p, &mpDiff_z_buf[wb_id][x + (y + 2) * mSize_x + 4], n >> 2, 0x1000106, 0x7000c006 | (n << 16), 0);
                    FUN_00102728(p, 0);
                    FUN_00102c68(p, 0x20000000);
                    FUN_00102c80(p, 0xfcfcfcfc);
                    FUN_001027f0(p, &mpDiff_x_buf[wb_id][x + (y + 1) * mSize_x + 4], n >> 2, 0x1000106, 0x7000c003 | (n << 16), 0);
                    FUN_001027f0(p, &mpDiff_x_buf[wb_id][x + (y + 2) * mSize_x + 4], n >> 2, 0x1000106, 0x7000c006 | (n << 16), 0);
                    FUN_00102728(p, 0);
                    FUN_00102c68(p, 0x17000000);
                }
            }
            FUN_00102c68(p, 0x20000000);
            FUN_00102c80(p, 0);
            FUN_001028f8(p, 0);
            FUN_00102c68(p, 0x13000000);
            FUN_00102c68(p, 0);
            FUN_00102c68(p, DAT_004d3610[DAT_004ea14a].m10);
            FUN_00102c68(p, DAT_004d3610[DAT_004ea14a].m14);
            FUN_00102c68(p, 0x1000404);
            FUN_00102be8(p, 2, 0);
            pPacket = FUN_001026d0(p);
        }
    }
    use_size = (char *)pPacket - pTag;
    pHeap->part_free(pTag - 16, memory_size - use_size);
    FUN_00126f60(DAT_004a0db0);
    FUN_00126f60(DAT_004a0e20, use_size);
    FUN_00126f60(DAT_004a0db0);
    return 1;
}

#endif
