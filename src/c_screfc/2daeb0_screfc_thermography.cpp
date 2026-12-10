// Recovered from c_screfc.cpp: screfc_thermography at 0x2daeb0, 13160 bytes.
// fable clean C

#ifndef RECOVERED_SCREFC_THERMOGRAPHY_CPP
#define RECOVERED_SCREFC_THERMOGRAPHY_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_THERMOGRAPHY : public SCREFC_HDR {
public:
    float start_z;
    float end_z;
    unsigned char depth[16];
    unsigned char depth_t[16];
    unsigned int depth_num;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned int feedback;
    unsigned char color_id[16];
    unsigned char alpha_id[16];
    unsigned int noise;
    int ___DATA_END___;
};

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
};

enum SCREFC_REDUCTION_FILTER { SCREFC_REDUCTION_FILTER_0, SCREFC_REDUCTION_FILTER_1 };

// Mersenne Twister state.
class classRANDOM {
public:
    unsigned int mt[624];          // +0x000
    unsigned int mti;              // +0x9c0
};

extern classRANDOM DAT_00544840;
extern "C" void next_table(classRANDOM *);
extern int DAT_004b1d9c __attribute__((section(".sdata")));
extern float DAT_004e4820;
extern float DAT_004e4824;
extern u_long *DAT_004ec27c;

inline unsigned int rand_u32(classRANDOM * pRnd)
{
    unsigned int y;

    if (pRnd->mti >= 624) {
        next_table(pRnd);
    }
    y = pRnd->mt[pRnd->mti++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y;
}

struct SCREFC_PACKET {
    u_long regs;                // +0x7820
    unsigned int nreg;          // +0x7828
    unsigned int flg;           // +0x782c
    u_long *pTag;               // +0x7830
    unsigned int pad34[2];
    unsigned char *pCur;        // +0x783c
};

struct SCREFC_ENV {
    unsigned int za_level;      // +0x78b4
    unsigned int debug_disp;
    unsigned int debug_mode;
    unsigned int scissor_t;     // +0x78c0
    unsigned int scissor_b;     // +0x78c4
    unsigned int scissor_r;     // +0x78c8
    unsigned int scissor_l;     // +0x78cc
};

class classSCREFC {
public:
    unsigned char pad0000[0x7820];
    SCREFC_PACKET pkt;          // +0x7820
    SCREFC_MODULE *pModule;     // +0x7840
    unsigned char za_cache;     // +0x7844
    unsigned char pad7845[0x78b4 - 0x7845];
    SCREFC_ENV mEnv;            // +0x78b4
    unsigned int mClut_adr;     // +0x78d0

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    void pkt_mark();
    void make_clut(unsigned int *pClut, unsigned int *pColor, unsigned char *pColor_t, unsigned int color_num);
    void trans_clut(unsigned int adr, unsigned int *clut);
    unsigned int calc_2n(int n);
    void reduction(unsigned int fadr_dst, unsigned int fadr_src, unsigned int dw, unsigned int dh, unsigned int sw, unsigned int sh, SCREFC_REDUCTION_FILTER filter, unsigned int fadr_work, unsigned int mask);
    void direct_copy(unsigned int dest, unsigned int src, unsigned int w, unsigned int h, unsigned int mask);
    void screfc_thermography(SCREFC_THERMOGRAPHY *pWk);
};

inline void classSCREFC::pkt_open(unsigned int flg, unsigned int nreg, u_long regs)
{
    unsigned int qwc;
    unsigned int nloop;
    unsigned char *p;

    if (pkt.flg == flg && pkt.nreg == nreg && pkt.regs == regs) {
        return;
    }
    if (pkt.regs) {
        qwc = (int)(pkt.pCur - (unsigned char *)pkt.pTag) / 16 - 1;
        if (pkt.flg == 1) {
            qwc *= 2;
        }
        nloop = pkt.nreg ? qwc / pkt.nreg : qwc / 16;
        if (pkt.flg == 2) {
            nloop = qwc;
        }
        pkt.pTag[0] = ((u_long)pkt.flg << 58) | (u_long)nloop | ((u_long)pkt.nreg << 60);
        pkt.pTag[1] = pkt.regs;
        pkt.flg = 0;
        pkt.nreg = 0;
        pkt.regs = 0;
    }
    p = pkt.pCur;
    pkt.pCur = p + 16;
    pkt.pTag = (u_long *)p;
    pkt.flg = flg;
    pkt.nreg = nreg;
    pkt.regs = regs;
}

#define SCIS ((u_long)(mEnv.scissor_b - 1) << 34 | ((u_long)mEnv.scissor_t << 24 | ((u_long)mEnv.scissor_l << 4 | 0xa | (u_long)(mEnv.scissor_r - 1) << 14)))

inline void classSCREFC::pkt_ad(u_long data, u_long reg)
{
    ((u_long *)pkt.pCur)[0] = data;
    ((u_long *)pkt.pCur)[1] = reg;
    pkt.pCur += 16;
}

inline void classSCREFC::pkt_mark()
{
    SCREFC_MODULE *pM;

    pM = pModule;
    if (pM) {
        pM->mark[pM->mark_pt++] = (int)(pkt.pCur - pM->pBase) / 16;
    }
}

inline unsigned int rand_gray(classRANDOM * pRnd)
{
    unsigned int c;

    c = rand_u32(pRnd) & 0xff;
    return c + (c << 8) + (c << 16) + 0x80000000;
}

static inline u_long tex0_tbp(unsigned int tbp)
{
    return (u_long)tbp | 0x1b20000;
}

static inline int z_rate(float z, float s, float e)
{
    return (int)(255.0f * ((z - s) / (e - s)));
}

static inline float z_zn(float zmax, float n) { return zmax * n; }
inline float zbuf_to_z(unsigned char idx)
{
    unsigned int z = ((idx ^ 0xff) << 8) | 0xff;
    float zmax = 16777215.0f;
    float zmin = 1.0f;
    float n = DAT_004e4820;
    float f = DAT_004e4824;
    float b = -(z_zn(zmax, n) - zmin * f) / (f - n);
    float a = n * (f * (zmax - zmin)) / (f - n);

    return a / ((float)z - b);
}

void classSCREFC::screfc_thermography(SCREFC_THERMOGRAPHY *pWk)
{
    unsigned int clut[256];

    pkt_open(0, 1, 0xe);
    {
        unsigned int i;
        int t;
        unsigned int ta;
        unsigned int j;

        for (i = 0; i < mEnv.za_level * 32; i++) {
            t = z_rate(zbuf_to_z(i), pWk->start_z, pWk->end_z);
            if (t < 0) {
                t = 0;
            }
            if (t > 255) {
                t = 255;
            }
            ta = 128;
            for (j = 0; j < pWk->depth_num; j++) {
                if (t <= pWk->depth_t[j]) {
                    unsigned int k = j ? j - 1 : 0;
                    int d;
                    if (t == pWk->depth_t[k]) {
                        d = 0;
                    } else {
                        d = ((t - pWk->depth_t[k]) << 7) / (pWk->depth_t[j] - pWk->depth_t[k]);
                    }
                    ta = pWk->depth[k] + (((pWk->depth[j] - pWk->depth[k]) * d) >> 7);
                    break;
                }
            }
            clut[i] = ta << 24;
        }
    }
    trans_clut(mClut_adr, clut);
    pkt_ad(128UL << 32, 59);
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | tex0_tbp(za_cache ? 1792U : 3840U)) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x00ffffff00040088UL, 77);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    pkt_ad(790, 0);
    pkt_ad(SCIS, 9);
    {
        unsigned int j;
        for (j = 0; j < mEnv.scissor_r / 2 >> 5; j++) {
            pkt_ad((u_long)(mEnv.scissor_b / 2 - 1) << 48 | ((u_long)(mEnv.scissor_t / 2) << 32 | ((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16)), 65);
            pkt_ad(0, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x0e002000, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
    }
    if (DAT_004b1d9c == 0) {
        return;
    }
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0xff00000000040088UL, 77);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    pkt_ad(152 | (128UL << 32), 67);
    pkt_ad(854, 0);
    pkt_ad(SCIS, 9);
    {
        unsigned int j;
        for (j = 0; j < mEnv.scissor_r / 2 >> 5; j++) {
            pkt_ad((u_long)(mEnv.scissor_b / 2 - 1) << 48 | ((u_long)(mEnv.scissor_t / 2) << 32 | ((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16)), 65);
            pkt_ad(0, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x0e002000, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
    }
    if (DAT_004b1d9c == 1) {
        return;
    }
    {
        unsigned int i;
        for (i = 0; i <= 128; i++) {
            clut[i] = pWk->color_id[6] + (pWk->color_id[6] << 8) + (pWk->color_id[6] << 16) + (pWk->alpha_id[6] << 24);
        }
    }
    {
        unsigned int i;
        for (i = 0; i < 8; i++) {
            clut[248 + i] = pWk->color_id[i] + (pWk->color_id[i] << 8) + (pWk->color_id[i] << 16) + (pWk->alpha_id[i] << 24);
        }
    }
    {
        unsigned int i;
        for (i = 60; i <= 118; i++) {
            clut[i | 0x80] = pWk->color_id[8] + (pWk->color_id[8] << 8) + (pWk->color_id[8] << 16) + (pWk->alpha_id[8] << 24);
        }
    }
    {
        unsigned int i;
        for (i = 1; i <= 59; i++) {
            clut[i | 0x80] = pWk->color_id[9] + (pWk->color_id[9] << 8) + (pWk->color_id[9] << 16) + (pWk->alpha_id[9] << 24);
        }
    }
    trans_clut(mClut_adr, clut);
    pkt_ad(128UL << 32, 59);
    pkt_ad((u_long)calc_2n(224) << 30 | ((u_long)calc_2n(512) << 26 | 0x1b20000) | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0xff00000000040088UL, 77);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    pkt_ad(68 | (128UL << 32), 67);
    pkt_ad(854, 0);
    pkt_ad(SCIS, 9);
    {
        unsigned int j;
        for (j = 0; j < mEnv.scissor_r / 2 >> 5; j++) {
            pkt_ad((u_long)(mEnv.scissor_b / 2 - 1) << 48 | ((u_long)(mEnv.scissor_t / 2) << 32 | ((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16)), 65);
            pkt_ad(0, 3);
            pkt_ad(0xffffffff79007000UL, 13);
            pkt_ad(0x0e002000, 3);
            pkt_ad(0xffffffff80008000UL, 5);
        }
    }
    if (DAT_004b1d9c == 2) {
        return;
    }
    reduction(120, 136, 128, 56, 256, 112, SCREFC_REDUCTION_FILTER_1, 0, 0);
    pkt_ad(0x1fc00a | (220UL << 32), 9);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    {
        unsigned int i;
        for (i = 0; i < pWk->feedback; i++) {
        pkt_ad((u_long)calc_2n(128) << 26 | 0x8f00 | (u_long)calc_2n(56) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x20088, 77);
        pkt_ad(790, 0);
        {
            unsigned int j;
            for (j = 0; j < 4; j++) {
                pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0x37UL << 48, 65);
                pkt_ad(0, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x03800800, 3);
                pkt_ad(0xffffffff7c807800UL, 5);
            }
        }
        pkt_ad((u_long)calc_2n(128) << 26 | 0x9100 | (u_long)calc_2n(56) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(0x20078, 77);
        pkt_ad(790, 0);
        {
            unsigned int j;
            for (j = 0; j < 4; j++) {
                pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0x37UL << 48, 65);
                pkt_ad(0x100010, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad(0x03900810, 3);
                pkt_ad(0xffffffff7c807800UL, 5);
            }
        }
        }
    }
    pkt_ad(0, 21);
    pkt_ad(255UL << 32, 59);
    pkt_ad((u_long)calc_2n(128) << 26 | 0x208f00 | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0x02020088, 77);
    pkt_ad(0x1fc005 | (892UL << 32), 9);
    pkt_ad(790, 0);
    {
        unsigned int j;
        for (j = 0; j < 4; j++) {
            pkt_ad((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16 | 0x8fUL << 48, 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0xffffffff79007080UL, 13);
            pkt_ad(0x0e090809, 3);
            pkt_ad(0xffffffff87007880UL, 5);
        }
    }
    pkt_ad(0, 63);
    if (DAT_004b1d9c == 3) {
        return;
    }
    pkt_open(0, 1, 0xe);
    pkt_ad((u_long)0x10f00 << 32, 80);
    pkt_ad(0, 81);
    pkt_ad(64 | (32UL << 32), 82);
    pkt_ad(0, 83);
    pkt_open(2, 1, 1);
    {
        unsigned int i;
        for (i = 0; i < 512; i++) {
            ((unsigned int *)pkt.pCur)[0] = rand_gray(&DAT_00544840);
            ((unsigned int *)pkt.pCur)[1] = rand_gray(&DAT_00544840);
            ((unsigned int *)pkt.pCur)[2] = rand_gray(&DAT_00544840);
            ((unsigned int *)pkt.pCur)[3] = rand_gray(&DAT_00544840);
            pkt.pCur += 16;
        }
    }
    pkt_open(0, 1, 0xe);
    pkt_ad(0, 63);
    direct_copy(168, 120, 64, 32, 0);
    pkt_ad(0x1f0003ff, 9);
    pkt_ad(0x00df000001ff0000UL, 65);
    pkt_ad(128UL << 32, 59);
    {
        unsigned int x;
        unsigned int y;
        int ou;
        int ov;

        for (x = 0; x < 256; x += 64) {
            for (y = 0; y < 112; y += 32) {
                ou = rand_u32(&DAT_00544840) & 0x3f;
                ov = rand_u32(&DAT_00544840) & 0x1f;
                pkt_ad(0x00df000001ff0000UL, 65);
                pkt_ad(0x0000790000007000UL, 25);
                pkt_ad(0, 21);
                pkt_ad(0, 70);
                pkt_ad(104 | (128UL << 32), 67);
                pkt_ad((u_long)mClut_adr << 37 | 0x2000000558005500UL, 7);
                pkt_ad(0x0000008080808080UL, 1);
                pkt_ad(0xff00000000010078UL, 77);
                pkt_ad(854, 0);
                pkt_mark();
                pkt_ad((u_long)((ou << 4) + 8) | (u_long)((ov << 4) + 8) << 16, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_mark();
                pkt_ad((u_long)(((ou + 64) << 4) + 9) | (u_long)(((ov + 32) << 4) + 9) << 16, 3);
                pkt_ad(0xffffffff7b007400UL, 5);
                pkt_ad(0, 63);
                pkt_ad((u_long)mClut_adr << 37 | 0x2000000d98204f00UL, 7);
                pkt_ad(0x201007c, 77);
                pkt_ad(790, 0);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007080UL, 13);
                pkt_ad(0x04090409, 3);
                pkt_ad(0xffffffff7d007480UL, 5);
                pkt_ad((u_long)mClut_adr << 37 | 0x2008000d58004f80UL, 7);
                pkt_ad(0x00ffffff00040098UL, 77);
                pkt_ad(0, 21);
                pkt_ad(1, 70);
                pkt_ad(DAT_004ec27c[10], 25);
                pkt_ad(790, 0);
                pkt_ad((u_long)mEnv.scissor_l | (u_long)(mEnv.scissor_r - 1) << 16 | (u_long)mEnv.scissor_t << 32 | (u_long)(mEnv.scissor_b - 1) << 48, 65);
                pkt_ad(0x80008, 3);
                pkt_ad((u_long)((x + 1792) << 4) | (u_long)((y + 1936) << 4) << 16 | 0xffffffff00000000UL, 13);
                pkt_ad(0x02090409, 3);
                pkt_ad((u_long)((x + 1856) << 4) | (u_long)((y + 1968) << 4) << 16 | 0xffffffff00000000UL, 5);
            }
        }
    }
    pkt_ad(1, 70);
    pkt_ad(0x0000790000007000UL, 25);
    pkt_ad(0, 63);
    make_clut(clut, pWk->color, pWk->color_t, pWk->color_num);
    trans_clut(mClut_adr, clut);
    pkt_ad(128UL << 32, 59);
    pkt_ad((u_long)calc_2n(128) << 26 | 0x1b09100 | (u_long)calc_2n(56) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0xff00000000080000UL, 77);
    pkt_ad(0x31000078 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    pkt_ad(790, 0);
    pkt_ad(SCIS, 9);
    {
        unsigned int j;
        for (j = 0; j < mEnv.scissor_r >> 5; j++) {
            pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16)), 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0x0000004079007000UL, 13);
            pkt_ad(0x03890809, 3);
            pkt_ad(0x0000004087009000UL, 5);
        }
    }
    {
        unsigned int i;
        for (i = 0; i < 256; i++) {
            clut[i] = i + (i << 8) + (i << 16) + (i << 24);
        }
    }
    trans_clut(mClut_adr, clut);
    pkt_ad(128UL << 32, 59);
    pkt_ad((u_long)calc_2n(256) << 26 | 0x1b11300 | (u_long)calc_2n(112) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(0xff00000000080000UL, 77);
    pkt_ad(0x31000078 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    pkt_ad((u_long)(pWk->noise >> 24) << 32 | 0x64, 67);
    pkt_ad(854, 0);
    pkt_ad(SCIS, 9);
    {
        unsigned int j;
        for (j = 0; j < mEnv.scissor_r >> 5; j++) {
            pkt_ad((u_long)(mEnv.scissor_b - 1) << 48 | ((u_long)mEnv.scissor_t << 32 | ((u_long)(j * 32) | (u_long)(j * 32 + 31) << 16)), 65);
            pkt_ad(0x80008, 3);
            pkt_ad(0x0000004079007000UL, 13);
            pkt_ad(0x07091009, 3);
            pkt_ad(0x0000004087009000UL, 5);
        }
    }
}

#endif
