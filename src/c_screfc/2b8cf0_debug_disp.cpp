// Recovered from c_screfc.cpp: debug_disp at 0x2b8cf0, 892 bytes.
// inline_miner clean C

// classSCREFC::debug_disp at 0x2b8cf0, 892 bytes (c_screfc.cpp).
// Opens an A+D packet and shows one debug view of the frame buffers.

#ifndef RECOVERED_DEBUG_DISP_CPP
#define RECOVERED_DEBUG_DISP_CPP

#include "include/vu0.h"

typedef unsigned long u_long;
typedef __int128 u_long128;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
};

enum SCREFC_REDUCTION_FILTER { SCREFC_REDUCTION_FILTER_0, SCREFC_REDUCTION_FILTER_1, SCREFC_REDUCTION_FILTER_2, SCREFC_REDUCTION_FILTER_3 };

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
    unsigned char pad78d4[0x7a00 - 0x78d4];
    u_long128 mTbl_ls_color[256];   // +0x7a00
    float mTbl_ls_normal[72][4];    // +0x8a00

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    void pkt_ad(u_long data, u_long reg);
    void pkt_mark();
    void trans_clut(unsigned int adr, unsigned int *clut);
    void make_clut(unsigned int *clut, unsigned int *color, unsigned char *color_t, unsigned int color_num, unsigned char *alpha, unsigned char *alpha_t, unsigned int alpha_num);
    void pkt_st(float s, float t);
    void pkt_mark_ad(u_long data, u_long reg);
    unsigned int calc_2n(int n);
    unsigned int za_tbp();
    void pkt_rgba(u_long128 c);
    void pkt_uv(int u, int v);
    void pkt_xyz(int x, int y);
    void pkt_xyz_adc(int x, int y);
    void make_clut(unsigned int *pClut, unsigned char *pA, unsigned char *pT, unsigned int num);
    void make_clut(unsigned int *pClut, unsigned char *pId);
    void reduction(unsigned int fadr_dst, unsigned int fadr_src, unsigned int dw, unsigned int dh, unsigned int sw, unsigned int sh, SCREFC_REDUCTION_FILTER filter, unsigned int fadr_work, unsigned int mask);
    void direct_copy(unsigned int dest, unsigned int src, unsigned int w, unsigned int h, unsigned int mask);
    void pkt_mark_ad2(u_long data, u_long reg);
    void debug_show_rgb(unsigned int fbp, unsigned int w, unsigned int h, unsigned int fmt);
    void debug_show_alpha(unsigned int fbp, unsigned int w, unsigned int h);
    void debug_show_zbuffer();
    void debug_show_objectid(unsigned int fbp, unsigned int w, unsigned int h);
    void debug_show_dynamic_range(unsigned int fbp, unsigned int w, unsigned int h);
    void debug_disp(unsigned int disp_mode);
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



void classSCREFC::debug_disp(unsigned int disp_mode)
{
    pkt_open(0, 1, 0xe);
    switch (disp_mode) {
    case 0:
        break;
    case 1:
        debug_show_zbuffer();
        break;
    case 2:
        debug_show_objectid(0, 512, 224);
        break;
    case 3:
        debug_show_dynamic_range(0, 512, 224);
        break;
    case 4:
        debug_show_rgb(120, 512, 224, 0);
        break;
    case 5:
        debug_show_alpha(120, 512, 224);
        break;
    case 6:
        debug_show_rgb(120, 256, 112, 0);
        break;
    case 7:
        debug_show_alpha(120, 256, 112);
        break;
    case 8:
        debug_show_rgb(136, 256, 112, 0);
        break;
    case 9:
        debug_show_alpha(136, 256, 112);
        break;
    case 10:
        debug_show_rgb(152, 256, 112, 0);
        break;
    case 11:
        debug_show_alpha(152, 256, 112);
        break;
    case 12:
        debug_show_rgb(168, 256, 112, 0);
        break;
    case 13:
        debug_show_alpha(168, 256, 112);
        break;
    case 14:
        debug_show_rgb(120, 128, 56, 0);
        break;
    case 15:
        debug_show_alpha(120, 128, 56);
        break;
    case 16:
        debug_show_rgb(136, 128, 56, 0);
        break;
    case 17:
        debug_show_alpha(136, 128, 56);
        break;
    case 18:
        debug_show_rgb(152, 128, 56, 0);
        break;
    case 19:
        debug_show_alpha(152, 128, 56);
        break;
    case 20:
        debug_show_rgb(168, 128, 56, 0);
        break;
    case 21:
        debug_show_alpha(168, 128, 56);
        break;
    }
}

#endif
