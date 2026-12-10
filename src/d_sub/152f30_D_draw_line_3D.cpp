// Recovered from d_sub.cpp: D_draw_line_3D at 0x152f30, 276 bytes.
// group1 clean C

#ifndef RECOVERED_D_DRAW_LINE_3D_CPP
#define RECOVERED_D_DRAW_LINE_3D_CPP

// Recovered from d_sub.cpp: D_draw_line_3D at 0x152f30, 276 bytes.
// Debug line between two world points: projects both ends and, when both
// are on screen, queues a GS line (alpha-blended unless alpha is 0x80).

struct LINE_PACKET {
    unsigned int mTag[2];           // +0x00
    unsigned int mRgba;             // +0x08
    unsigned int mPad;              // +0x0c
    unsigned int mXy0;              // +0x10
    unsigned int mZ0;               // +0x14
    unsigned int mXy1;              // +0x18
    unsigned int mZ1;               // +0x1c
};

class classSYSTEM {
public:
    LINE_PACKET *packet_malloc(unsigned int);
};

class classPRIM_OT {
public:
    void entry(void *);
};

extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f07f0;

unsigned int Vu0_rot_trans_pers_NClip(int *, float *, float *);

void D_draw_line_3D(float *p, float *q, unsigned int Rgba)
{
    int sxy0[4];
    int sxy1[4];
    float clip;
    unsigned int vis0;
    LINE_PACKET *pPkt;

    vis0 = Vu0_rot_trans_pers_NClip(sxy0, p, &clip);
    vis0 &= Vu0_rot_trans_pers_NClip(sxy1, q, &clip);
    if (vis0 == 0) {
        return;
    }
    pPkt = DAT_004ea140.packet_malloc(0x20);
    if (pPkt == 0) {
        return;
    }
    if (Rgba >> 24 == 0x80) {
        pPkt->mTag[0] = 0x80000000;
        pPkt->mTag[1] = 0x2c180001;
    } else {
        pPkt->mTag[0] = 0x80000000;
        pPkt->mTag[1] = 0x2c180041;
        pPkt->mTag[1] |= 0x34000;
        ((unsigned char *)pPkt)[0xf] = 0x80;
    }
    pPkt->mXy0 = (unsigned short)sxy0[0] | (sxy0[1] << 16);
    pPkt->mZ0 = sxy0[2];
    pPkt->mXy1 = (unsigned short)sxy1[0] | (sxy1[1] << 16);
    pPkt->mZ1 = sxy1[2];
    pPkt->mRgba = Rgba;
    DAT_004f07f0.entry(pPkt);
}

#endif
