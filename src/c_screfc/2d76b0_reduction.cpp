// Recovered from c_screfc.cpp: reduction at 0x2d76b0, 4952 bytes.
// big10 clean C

// Recovered from c_screfc.cpp: classSCREFC::reduction at 0x2d76b0, 4952 bytes.
// Shrinks the sw x sh image at fadr_src into the dw x dh frame at fadr_dst
// with 32/64-pixel sprite strips. filter 0 is a point-sampled half-texel
// copy, 1 a bilinear copy, 2 a four-tap box (one opaque pass plus three
// blended passes offset by a texel), and 3 a two-pass blur through
// fadr_work. pkt_open/pkt_ad are the inline GIF packet helpers.

#ifndef RECOVERED_REDUCTION_CPP
#define RECOVERED_REDUCTION_CPP

typedef unsigned long u_long;

enum SCREFC_REDUCTION_FILTER { SCREFC_REDUCTION_FILTER_0, SCREFC_REDUCTION_FILTER_1, SCREFC_REDUCTION_FILTER_2, SCREFC_REDUCTION_FILTER_3 };

struct SCREFC_PACKET {
    u_long regs;                // +0x7820
    unsigned int nreg;          // +0x7828
    unsigned int flg;           // +0x782c
    u_long *pTag;               // +0x7830
    unsigned int pad34[2];
    unsigned char *pCur;        // +0x783c
};

class classSCREFC {
public:
    unsigned char pad0000[0x7820];
    SCREFC_PACKET pkt;          // +0x7820
    unsigned char pad7840[0x78d0 - 0x7840];
    unsigned int mClut_adr;     // +0x78d0

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    unsigned int calc_2n(int n);
    void reduction(unsigned int fadr_dst, unsigned int fadr_src, unsigned int dw, unsigned int dh, unsigned int sw, unsigned int sh, SCREFC_REDUCTION_FILTER filter, unsigned int fadr_work, unsigned int mask);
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

inline void classSCREFC::pkt_ad(u_long data, u_long reg)
{
    ((u_long *)pkt.pCur)[0] = data;
    ((u_long *)pkt.pCur)[1] = reg;
    pkt.pCur += 16;
}

#define STRIP(w, sx, h) ((u_long)((h) - 1) << 48 | ((u_long)(i * (w)) | (u_long)(i * (w) + (w) - 1) << 16))
#define FRAME(f) ((u_long)mask << 32 | ((u_long)(f) | (u_long)(dw >> 6) << 16))
#define DXY(z) ((u_long)((dw + 1792) << 4) | (u_long)((dh + 1936) << 4) << 16 | (z))

void classSCREFC::reduction(unsigned int fadr_dst, unsigned int fadr_src, unsigned int dw, unsigned int dh, unsigned int sw, unsigned int sh, SCREFC_REDUCTION_FILTER filter, unsigned int fadr_work, unsigned int mask)
{
    pkt_open(0, 1, 0xe);
    pkt_ad((u_long)(sw >> 6) << 14 | (u_long)(fadr_src << 5) | (u_long)calc_2n(sw) << 26 | (u_long)calc_2n(sh) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
    pkt_ad(FRAME(fadr_dst), 77);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(96, 21);
    pkt_ad((u_long)(sw - 1) << 14 | 0xa | (u_long)(sh - 1) << 34, 9);
    pkt_ad(790, 0);
    switch ((unsigned char)filter) {
    case SCREFC_REDUCTION_FILTER_0:
        pkt_ad(0, 21);
        {
            unsigned int i;
            for (i = 0; i < dw >> 6; i++) {
                pkt_ad(STRIP(64, 0, dh), 65);
                pkt_ad(0x80008, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad((u_long)(sw * 16 + 9) | (u_long)(sh * 16 + 9) << 16, 3);
                pkt_ad(DXY(0xffffffff00000000UL), 5);
            }
        }
        break;
    case SCREFC_REDUCTION_FILTER_1:
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(0, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad((u_long)(sw << 4) | (u_long)(sh << 4) << 16, 3);
                pkt_ad(DXY(0xffffffff00000000UL), 5);
            }
        }
        break;
    case SCREFC_REDUCTION_FILTER_2:
        pkt_ad(790, 0);
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(0, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad((u_long)(sw << 4) | (u_long)(sh << 4) << 16, 3);
                pkt_ad(DXY(0xffffffff00000000UL), 5);
            }
        }
        pkt_ad(100 | (64UL << 32), 67);
        pkt_ad(854, 0);
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(16, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad((u_long)(sw * 16 + 16) | (u_long)(sh * 16) << 16, 3);
                pkt_ad(DXY(0xffffffff00000000UL), 5);
            }
        }
        pkt_ad(100 | (42UL << 32), 67);
        pkt_ad(854, 0);
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(0x100010, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad((u_long)(sw * 16 + 16) | (u_long)(sh * 16 + 16) << 16, 3);
                pkt_ad(DXY(0xffffffff00000000UL), 5);
            }
        }
        pkt_ad(100 | (32UL << 32), 67);
        pkt_ad(854, 0);
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(0x100000, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad((u_long)(sw << 4) | (u_long)(sh * 16 + 16) << 16, 3);
                pkt_ad(DXY(0xffffffff00000000UL), 5);
            }
        }
        break;
    case SCREFC_REDUCTION_FILTER_3:
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(0, 3);
                pkt_ad(0xffffffff79007000UL, 13);
                pkt_ad((u_long)(sw << 4) | (u_long)(sh << 4) << 16, 3);
                pkt_ad(DXY(0xffffffff00000000UL), 5);
            }
        }
        pkt_ad((u_long)(dw - 1) << 14 | 0xa | (u_long)(dh - 1) << 34, 9);
        pkt_ad((u_long)(dw >> 6) << 14 | (u_long)(fadr_dst << 5) | (u_long)calc_2n(dw) << 26 | (u_long)calc_2n(dh) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(FRAME(fadr_work), 77);
        pkt_ad(790, 0);
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(0, 3);
                pkt_ad(0xffff79007000UL, 13);
                pkt_ad((u_long)(dw << 4) | (u_long)(dh << 4) << 16, 3);
                pkt_ad(DXY(0xffff00000000UL), 5);
            }
        }
        pkt_ad((u_long)(dw >> 6) << 14 | (u_long)(fadr_work << 5) | (u_long)calc_2n(dw) << 26 | (u_long)calc_2n(dh) << 30 | 12UL << 32 | (u_long)mClut_adr << 37 | 1UL << 61, 7);
        pkt_ad(FRAME(fadr_dst), 77);
        pkt_ad(790, 0);
        {
            unsigned int i;
            for (i = 0; i < dw >> 5; i++) {
                pkt_ad(STRIP(32, 0, dh), 65);
                pkt_ad(0x100010, 3);
                pkt_ad(0xffff79007000UL, 13);
                pkt_ad((u_long)(dw * 16 + 16) | (u_long)(dh * 16 + 16) << 16, 3);
                pkt_ad(DXY(0xffff00000000UL), 5);
            }
        }
        break;
    }
    pkt_ad(0, 63);
}

#endif
