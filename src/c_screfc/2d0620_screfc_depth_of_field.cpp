// Recovered from c_screfc.cpp: screfc_depth_of_field at 0x2d0620, 992 bytes.
// tools thread clean C

#ifndef RECOVERED_SCREFC_DEPTH_OF_FIELD_CPP
#define RECOVERED_SCREFC_DEPTH_OF_FIELD_CPP

// classSCREFC::screfc_depth_of_field 0x2d0620 (c_screfc.cpp), written clean from retail.

#include "include/vu0.h"

typedef unsigned long u_long;

class SCREFC_MODULE;

class SCREFC_HDR {
public:
    unsigned char id;
    unsigned char displv;
    unsigned char pri;
    unsigned char active;
    unsigned short attr;
    unsigned short data_size;
    unsigned int hashcode;
    SCREFC_MODULE *pModule;
};

class SCREFC_DEPTH_OF_FIELD : public SCREFC_HDR {
public:
    float start_z;
    float end_z;
    unsigned int power;
    unsigned int color;
};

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

    void pkt_open(unsigned int flg, unsigned int nreg, u_long regs);
    unsigned int z_to_zbuf(float z);
    void direct_copy(unsigned int dest, unsigned int src, unsigned int w, unsigned int h, unsigned int mask);
    void depth_of_field_blur(unsigned int z1, unsigned int z2, unsigned int color);
    void screfc_depth_of_field(SCREFC_DEPTH_OF_FIELD *pWk);
};

extern float DAT_004d3a70[4][4];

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

inline unsigned int classSCREFC::z_to_zbuf(float z)
{
    sceVu0FVECTOR v = {0.0f, 0.0f, 0.0f, 1.0f};
    float d;

    v[2] = z;
    sceVu0ApplyMatrix(v, DAT_004d3a70, v);
    d = v[2] / v[3];
    if (d < 0.0f) {
        d = 0.0f;
    }
    return (unsigned int)d;
}

void classSCREFC::screfc_depth_of_field(SCREFC_DEPTH_OF_FIELD *pWk)
{
    float az;
    unsigned int i;
    float z2;

    if (pWk->power == 0) {
        return;
    }
    pkt_open(0, 1, 0xe);
    direct_copy(120, 0, 512, 224, 0);
    az = (pWk->end_z - pWk->start_z) / (float)(pWk->power * 2 - 1);
    for (i = 0; i < pWk->power; i++) {
        float z1 = pWk->start_z + az * (float)(i * 2 + 1);
        z2 = pWk->start_z + az * (float)(i * 2);
        depth_of_field_blur(z_to_zbuf(z1), z_to_zbuf(z2), pWk->color);
    }
}

#endif
