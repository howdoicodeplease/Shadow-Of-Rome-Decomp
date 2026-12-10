// Recovered from c_screfc.cpp: call_module at 0x2e2ae0, 460 bytes.
// group3 clean C

#ifndef RECOVERED_CALL_MODULE_CPP
#define RECOVERED_CALL_MODULE_CPP

typedef unsigned long u_long;
typedef __int128 u_long128;

struct SCREFC_PACKET {
    u_long regs;                // +0x7820
    unsigned int nreg;          // +0x7828
    unsigned int flg;           // +0x782c
    u_long *pTag;               // +0x7830
    unsigned char *pCall;       // +0x7834
    unsigned char *pCall_top;   // +0x7838
    unsigned char *pCur;        // +0x783c
};

struct SCREFC_MODULE {
    unsigned char *mpTag[1];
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
    unsigned char pad7840[0x7848 - 0x7840];
    int mBuff_no;               // +0x7848
    unsigned char pad784c[0x78b4 - 0x784c];
    SCREFC_ENV mEnv;            // +0x78b4
    unsigned int mClut_adr;     // +0x78d0

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    void rgb_to_alpha(unsigned int fadr_dst, unsigned int fadr_src, unsigned int w, unsigned int h, unsigned int mode);
    void trans_clut(unsigned int adr, unsigned int *clut);
    unsigned int calc_2n(int n);
    void screen_capture();
    void call_module(SCREFC_MODULE *pMod);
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

extern "C" u_long *end_packet(classSCREFC *, int);

void classSCREFC::call_module(SCREFC_MODULE *pMod)
{
    unsigned char *p;

    if (pMod) {
        if (pMod->mpTag[mBuff_no]) {
            end_packet(this, -1);
            ((u_long *)pkt.pCur)[0] = ((u_long)pMod->mpTag[mBuff_no] & 0xfffffff) << 32 | 0x50000000;
            ((unsigned int *)pkt.pCur)[2] = 0;
            ((unsigned int *)pkt.pCur)[3] = 0;
            pkt.pCur += 16;
            p = pkt.pCur;
            pkt.pCur = p + 16;
            pkt.pCall = p;
            if (!pkt.pCall_top) {
                pkt.pCall_top = pkt.pCall;
            }
            pkt_open(0, 1, 0xe);
        }
    }
}

#endif
