// Recovered from c_shadow.cpp: shadowmap_init at 0x3c36b0, 10008 bytes.
// fable clean C (3.0b50)

#ifndef RECOVERED_SHADOWMAP_INIT_CPP
#define RECOVERED_SHADOWMAP_INIT_CPP

// shadowmap_init draft
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));

union QWORD {
    unsigned long I64[2];
    unsigned int I32[4];
    unsigned short I16[8];
    unsigned char I8[16];
    u_long128 I128;
} __attribute__((aligned(16)));

class classHEAP;

class classSHADOW {
public:
    void shadowmap_init(void);
};

extern QWORD *DAT_004b1f90 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f94 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f98 __attribute__((section(".sdata")));
extern unsigned int DAT_004b1f9c __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f5c __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f60 __attribute__((section(".sdata")));
extern QWORD *DAT_004b1f64 __attribute__((section(".sdata")));
extern char DAT_004bd6c0[];
extern unsigned int DAT_005669a0[256];
extern unsigned int DAT_00566da0[256];
extern int DAT_005671a0[256];
extern unsigned short DAT_004b1880[2] __attribute__((section(".sdata")));
extern QWORD *DAT_004b1fa0[2] __attribute__((section(".sdata")));
extern QWORD *DAT_00566990[2][2];
struct GS { unsigned int pad[3]; u_long *p; };
extern GS GSYS;

extern "C" QWORD *malloc(classHEAP *, unsigned int, int);
unsigned int calc_2n(int);

inline void gif_close(QWORD *p, int eop)
{
    unsigned short nloop;
    QWORD *tag = DAT_004b1f64;
    unsigned int nreg = tag->I32[1] >> 28 & 0xf;
    unsigned int flg = tag->I32[1] >> 26 & 3;

    switch (flg) {
    case 0:
    case 2:
        nloop = (p - tag) - 1;
        break;
    case 1:
        nloop = ((p - tag) - 1) * 2 / nreg;
        break;
    }
    tag->I16[0] = nloop | (eop << 15);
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
    p--;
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

#define OFS (2048 - (image_size >> 1))
#define AD(d, r) (p->I64[0] = (d), p->I64[1] = (r), p++)

void classSHADOW::shadowmap_init(void)
{
    QWORD *p;
    classHEAP *pHeap = (classHEAP *)DAT_004bd6c0;

    {
        unsigned int u;
        for (u = 0; u < 256; u++) {
            DAT_005669a0[u] = u + (u << 8) + (u << 16) + (u << 24);
        }
    }
    {
        unsigned int u;
        for (u = 0; u < 256; u++) {
            DAT_00566da0[u] = (u << 16) + 0x8080 + (u << 24);
        }
    }
    {
        int u;
        for (u = 0; u < 256; u++) {
            DAT_005671a0[u] = 0x80000000;
        }
    }
    DAT_005671a0[0] = 0;
    {
        int u;
        for (u = 1; u < 20; u++) {
            DAT_005671a0[u] = 0;
        }
    }
    {
        int u;
        for (u = 20; u < 32; u++) {
            DAT_005671a0[u] = ((u - 20) * 11 > 128 ? 128 : (u - 20) * 11) << 24;
        }
    }

    p = malloc(pHeap, 240, 16);
    DAT_004b1f90 = p;
    dma_open(p, 0x60000000);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(1, 26);
    AD(0x80078, 76);
    AD(0x31001, 71);
    AD(0x790000007000UL, 24);
    AD(0x109, 0);
    AD(0, 1);
    AD(0x79007000, 13);
    AD(0xffffffffUL, 1);
    AD(0x79008000, 5);
    AD(GSYS.p[4], 76);
    AD(0xdf000001ff0000UL, 64);
    AD(0x517fd, 71);
    AD(GSYS.p[8], 24);
    gif_close(p, 1);
    vif_close(p);
    dma_close(p);

    DAT_004b1f9c = 257;
    p = malloc(pHeap, 4112, 16);
    DAT_004b1f98 = p;
    gif_open(p, 0x4400000000000000UL, 0x53d3);
    {
        unsigned int y;
        unsigned int x;
        for (y = 0; y < 16; y++) {
            for (x = 0; x < 8; x++) {
                if (y & 1) {
                    p->I64[0] = (u_long)(((x * 16 + 4) << 4) + 8) | (u_long)(((y * 4) << 4) + 8) << 16;
                    p->I64[1] = (u_long)((1792 + x * 8) * 16) | (u_long)((1936 + y * 2) * 16) << 16;
                    p++;
                    p->I64[0] = (u_long)((x * 16 + 12) * 16 + 8) | (u_long)((y * 4 + 2) * 16 + 8) << 16;
                    p->I64[1] = (u_long)((1800 + x * 8) * 16) | (u_long)((1938 + y * 2) * 16) << 16;
                    p++;
                } else {
                    p->I64[0] = (u_long)(((x * 16) << 4) + 8) | (u_long)(((y * 4) << 4) + 8) << 16;
                    p->I64[1] = (u_long)((1792 + x * 8) * 16) | (u_long)((1936 + y * 2) * 16) << 16;
                    p++;
                    p->I64[0] = (u_long)((x * 16 + 8) * 16 + 8) | (u_long)((y * 4 + 2) * 16 + 8) << 16;
                    p->I64[1] = (u_long)((1800 + x * 8) * 16) | (u_long)((1938 + y * 2) * 16) << 16;
                    p++;
                }
            }
        }
    }
    gif_close(p, 1);

    p = DAT_004b1f94 = malloc(pHeap, 5952, 16);
    dma_open(p, 0x10000000);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(0x41efc00000000UL, 80);
    AD(0, 81);
    AD(0x1000000010UL, 82);
    AD(0, 83);
    gif_close(p, 0);
    gif_open(p, 0x1800000000000000UL, 0xe);
    {
        u_long128 *clut128 = (u_long128 *)DAT_005669a0;
        unsigned int cc;
        unsigned int n;
        for (cc = 0; cc < 64; cc++) {
            n = (cc ^ (cc >> 1)) & 2;
            p->I128 = clut128[cc ^ (n | (n << 1))];
            p++;
        }
    }
    gif_close(p, 0);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(0, 63);
    AD(1, 26);
    AD(0x31001, 71);
    AD(0xffffff00080078UL, 76);
    AD((u_long)calc_2n(1024) << 26 | 0x1340f00 | (u_long)calc_2n(448) << 30 | 0x2003df8cUL << 32, 6);
    AD(0, 20);
    AD(278, 0);
    AD(0xdf000001ff0000UL, 64);
    AD(0x3fd023f7fUL, 8);
    AD(0x790000007000UL, 24);
    gif_close(p, 1);
    vif_close(p);
    dma_close(p);
    {
        unsigned int frame_offset;
        unsigned int tex_offset;
        unsigned int bx;
        frame_offset = 0;
        tex_offset = 0;
        for (bx = 0; bx < 56; bx++) {
            dma_open(p, 0x10000000);
            gif_open(p, 0x1000000000000000UL, 0xe);
            AD((u_long)(frame_offset + 120) | 0xffffff00080000UL, 76);
            AD((u_long)calc_2n(1024) << 26 | ((u_long)(tex_offset + 3840) | 0x1340000) | (u_long)calc_2n(448) << 30 | 0x2003df8cUL << 32, 6);
            gif_close(p, 1);
            vif_close(p);
            dma_close(p);
            p->I32[0] = DAT_004b1f9c | 0x30000000;
            p->I32[1] = (unsigned int)DAT_004b1f98;
            p->I32[2] = 0;
            p->I32[3] = DAT_004b1f9c | 0x50000000;
            p++;
            frame_offset++;
            tex_offset += 32;
        }
    }
    dma_open(p, 0x60000000);
    gif_open(p, 0x1000000000000000UL, 0xe);
    AD(0, 63);
    AD(0, 26);
    AD(0x517fd, 71);
    AD(GSYS.p[4], 76);
    AD(GSYS.p[8], 24);
    AD(97, 20);
    AD(0xdf000001ff0000UL, 64);
    AD(0, 8);
    gif_close(p, 1);
    vif_close(p);
    dma_close(p);
    {
        unsigned int r;
        for (r = 0; r < 2; r++) {
            unsigned int image_size = DAT_004b1880[r];
            unsigned int sc;

            p = malloc(pHeap, ((image_size * 3 >> 5) + 86) << 4, 16);
            DAT_00566990[r][0] = p;
            dma_open(p, 0x60000000);
            gif_open(p, 0x1000000000000000UL, 0xe);
            AD(0, 26);
            AD(97, 21);
            AD((u_long)(OFS << 4) | (u_long)(OFS << 4) << 32, 25);
            sc = image_size >> 6;
            AD((u_long)sc << 16 | 0x7c, 77);
            AD((u_long)((image_size * image_size >> 11) + 124) | 0x3a000000, 79);
            AD(0x30000, 72);
            AD(6, 0);
            AD(512, 27);
            AD(0, 1);
            {
                unsigned int j;
                for (j = 0; j < image_size; j += 32) {
                    AD((u_long)j | (u_long)(j + 31) << 16 | (u_long)(image_size - 1) << 48, 65);
                    AD((u_long)(OFS << 4) | (u_long)(OFS << 4) << 16, 13);
                    AD((u_long)((OFS + image_size) << 4) | (u_long)((OFS + image_size) << 4) << 16, 5);
                }
            }
            AD(0xdf000001ff0000UL, 65);
            AD(5, 9);
            AD(528, 27);
            AD(0x50000, 72);
            AD(0x41efc00000000UL, 80);
            AD(0, 81);
            AD(0x1000000010UL, 82);
            AD(0, 83);
            gif_close(p, 0);
            gif_open(p, 0x1800000000000000UL, 0xe);
            {
                u_long128 *clut128 = (u_long128 *)DAT_005669a0;
                unsigned int cc;
                unsigned int n;
                for (cc = 0; cc < 64; cc++) {
                    n = (cc ^ (cc >> 1)) & 2;
                    p->I128 = clut128[cc ^ (n | (n << 1))];
                    p++;
                }
            }
            gif_close(p, 0);
            gif_open(p, 0x1000000000000000UL, 0xe);
            AD(0, 63);
            gif_close(p, 1);
            vif_close(p);
            dma_close(p);

            p = malloc(pHeap, ((image_size * 3 >> 5) + 86) << 4, 16);
            DAT_00566990[r][1] = p;
            dma_open(p, 0x60000000);
            gif_open(p, 0x1000000000000000UL, 0xe);
            AD(0, 26);
            AD(97, 21);
            AD((u_long)(OFS << 4) | (u_long)(OFS << 4) << 32, 25);
            AD((u_long)sc << 16 | 0x7c, 77);
            AD((u_long)((image_size * image_size >> 11) + 124) | 0x3a000000, 79);
            AD(0x30000, 72);
            AD(6, 0);
            AD(512, 27);
            AD(0xffffffffUL, 1);
            {
                unsigned int j;
                for (j = 0; j < image_size; j += 32) {
                    AD((u_long)j | (u_long)(j + 31) << 16 | (u_long)(image_size - 1) << 48, 65);
                    AD((u_long)(OFS << 4) | (u_long)(OFS << 4) << 16, 13);
                    AD((u_long)((OFS + image_size) << 4) | (u_long)((OFS + image_size) << 4) << 16, 5);
                }
            }
            AD(0xdf000001ff0000UL, 65);
            AD(5, 9);
            AD(528, 27);
            AD(0x50000, 72);
            AD(0x41efc00000000UL, 80);
            AD(0, 81);
            AD(0x1000000010UL, 82);
            AD(0, 83);
            gif_close(p, 0);
            gif_open(p, 0x1800000000000000UL, 0xe);
            {
                u_long128 *clut128 = (u_long128 *)DAT_00566da0;
                unsigned int cc;
                unsigned int n;
                for (cc = 0; cc < 64; cc++) {
                    n = (cc ^ (cc >> 1)) & 2;
                    p->I128 = clut128[cc ^ (n | (n << 1))];
                    p++;
                }
            }
            gif_close(p, 0);
            gif_open(p, 0x1000000000000000UL, 0xe);
            AD(0, 63);
            gif_close(p, 1);
            vif_close(p);
            dma_close(p);

            p = DAT_004b1fa0[r] = malloc(pHeap, ((image_size * 25 >> 5) + 23) << 4, 16);
            dma_open(p, 0x60000000);
            gif_open(p, 0x1000000000000000UL, 0xe);
            AD(1, 26);
            AD((u_long)sc << 16 | 0xff0000000000007cUL, 76);
            AD((u_long)sc << 14 | 0xf80 | (u_long)calc_2n(image_size) << 26 | (u_long)calc_2n(image_size) << 30 | 0x2003df8cUL << 32, 6);
            AD(0x31001, 71);
            AD(0x790000007000UL, 24);
            AD(5, 8);
            AD(278, 0);
            {
                unsigned int j;
                for (j = 0; j < image_size; j += 32) {
                    AD((u_long)j | (u_long)(j + 31) << 16 | (u_long)(image_size - 1) << 48, 64);
                    AD(0, 3);
                    AD(0xffffffff79007000UL, 13);
                    AD((u_long)(image_size << 4) | (u_long)(image_size << 4) << 16, 3);
                    AD((u_long)((image_size + 1792) << 4) | (u_long)((image_size + 1936) << 4) << 16 | 0xffffffff00000000UL, 5);
                }
            }
            AD(0x4000000064UL, 66);
            AD(342, 0);
            {
                unsigned int j;
                for (j = 0; j < image_size; j += 32) {
                    AD((u_long)j | (u_long)(j + 31) << 16 | (u_long)(image_size - 1) << 48, 64);
                    AD(16, 3);
                    AD(0xffffffff79007000UL, 13);
                    AD((u_long)((image_size << 4) + 16) | (u_long)(image_size << 4) << 16, 3);
                    AD((u_long)((image_size + 1792) << 4) | (u_long)((image_size + 1936) << 4) << 16 | 0xffffffff00000000UL, 5);
                }
            }
            AD(0x2a00000064UL, 66);
            {
                unsigned int j;
                for (j = 0; j < image_size; j += 32) {
                    AD((u_long)j | (u_long)(j + 31) << 16 | (u_long)(image_size - 1) << 48, 64);
                    AD(0x100010, 3);
                    AD(0xffffffff79007000UL, 13);
                    AD((u_long)((image_size << 4) + 16) | (u_long)((image_size << 4) + 16) << 16, 3);
                    AD((u_long)((image_size + 1792) << 4) | (u_long)((image_size + 1936) << 4) << 16 | 0xffffffff00000000UL, 5);
                }
            }
            AD(0x2000000064UL, 66);
            {
                unsigned int j;
                for (j = 0; j < image_size; j += 32) {
                    AD((u_long)j | (u_long)(j + 31) << 16 | (u_long)(image_size - 1) << 48, 64);
                    AD(0x100000, 3);
                    AD(0xffffffff79007000UL, 13);
                    AD((u_long)(image_size << 4) | (u_long)((image_size << 4) + 16) << 16, 3);
                    AD((u_long)((image_size + 1792) << 4) | (u_long)((image_size + 1936) << 4) << 16 | 0xffffffff00000000UL, 5);
                }
            }
            AD(0, 20);
            AD(0xff00000000UL, 59);
            AD((u_long)sc << 14 | 0x200f80 | (u_long)calc_2n(image_size) << 26 | (u_long)(calc_2n(image_size) + 1) << 30 | 12UL << 32, 6);
            AD((u_long)sc << 16 | 0x200007c, 76);
            AD(278, 0);
            {
                unsigned int j;
                for (j = 0; j < image_size; j += 32) {
                    AD((u_long)j | (u_long)(j + 31) << 16 | (u_long)(image_size * 2 - 1) << 48, 64);
                    AD(0x80008, 3);
                    AD(0x79007080, 13);
                    AD((u_long)((image_size << 4) + 8) | (u_long)((image_size << 5) + 8) << 16, 3);
                    AD((u_long)((image_size + 1800) << 4) | (u_long)((image_size * 2 + 1936) << 4) << 16, 5);
                }
            }
            AD(97, 20);
            AD(0xdf000001ff0000UL, 64);
            AD(GSYS.p[4], 76);
            AD(0, 26);
            gif_close(p, 1);
            vif_close(p);
            dma_close(p);
        }
    }
}

#endif
