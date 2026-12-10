// Recovered from c_screfc.cpp: debug_show_dynamic_range at 0x2b7150, 1080 bytes.
// classSCREFC::debug_show_dynamic_range; pkt_open/pkt_ad inlines as in rb_to_alpha; TEX0 macro with th before tw; XYZ cast to u_long128

// Recovered from c_screfc.cpp: debug_show_dynamic_range at 0x2b7150, 1080 bytes.
// classSCREFC::debug_show_dynamic_range: draws 32-pixel columns through the
// CLUT texture to visualise the dynamic range, then calls debug_show_alpha.

#ifndef RECOVERED_DEBUG_SHOW_DYNAMIC_RANGE_CPP
#define RECOVERED_DEBUG_SHOW_DYNAMIC_RANGE_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

struct SCREFC_PACKET {
    u_long regs;                // +0x7820
    unsigned int nreg;          // +0x7828
    unsigned int flg;           // +0x782c
    u_long *pTag;               // +0x7830
    unsigned int pad34[2];
    unsigned char *pCur;        // +0x783c
    unsigned char pad7840[0x78c8 - 0x7840];
    unsigned int mW;            // +0x78c8
    unsigned int pad78cc;
    unsigned int mClut_adr;     // +0x78d0
};

class classSCREFC {
public:
    unsigned char pad0000[0x7820];
    SCREFC_PACKET pkt;          // +0x7820

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    unsigned int calc_2n(int v);
    void debug_show_alpha(unsigned int, unsigned int, unsigned int);
    void debug_show_dynamic_range(unsigned int, unsigned int, unsigned int);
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
        if (pkt.nreg) {
            nloop = qwc / pkt.nreg;
        } else {
            nloop = qwc / 16;
        }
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

#define TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cld) ((((u_long)(th) << 30) | (((u_long)(tw) << 26) | ((u_long)(tbp) | ((u_long)(tbw) << 14) | ((u_long)(psm) << 20)))) | (((u_long)(tcc) << 34) | ((u_long)(tfx) << 35)) | ((u_long)(cbp) << 37) | ((u_long)(cld) << 61))
#define XYZ(x, y, z) ((u_long128)(((x) << 4) | (((y) << 4) << 16) | ((u_long)(z) << 32)))

void classSCREFC::debug_show_dynamic_range(unsigned int, unsigned int, unsigned int)
{
    unsigned int j;

    pkt_open(0, 1, 14);
    pkt_ad(0x310000b0 | (1UL << 32), 79);
    pkt_ad(0x30000, 72);
    pkt_ad(0, 21);
    pkt_ad(255UL << 32, 59);
    pkt_ad(0x7fc00a | (1792UL << 32), 9);
    pkt_ad(TEX0(0, 8, 2, calc_2n(512), calc_2n(448), 1, 1, pkt.mClut_adr, 1), 7);
    pkt_ad(0x2080078, 77);
    pkt_ad(790, 0);
    for (j = 0; j < (pkt.mW >> 5); j++) {
        pkt_ad((u_long)(j * 32) | ((u_long)(j * 32 + 31) << 16) | (448UL << 48), 65);
        pkt_ad(0x80008, 3);
        pkt_ad(XYZ(1800, 1936, -1), 13);
        pkt_ad(0x1c092009, 3);
        pkt_ad(XYZ(2312, 2384, 0), 5);
    }
    pkt_ad(0, 63);
    debug_show_alpha(120, 512, 224);
}

#endif
