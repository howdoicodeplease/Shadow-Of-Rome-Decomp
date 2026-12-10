// Recovered from c_effect_common.cpp: entry08_packet_particle at 0x1f35c0, 556 bytes.

#ifndef RECOVERED_ENTRY08_PACKET_PARTICLE_CPP
#define RECOVERED_ENTRY08_PACKET_PARTICLE_CPP

// Recovered from c_effect_common.cpp: classEFFECT::entry08_packet_particle at 0x1f35c0, 556 bytes.
// Draws a packet particle effect as short shaded lines. When distance culling
// is on (status bit 0x400) nothing is drawn if the effect is farther in XZ
// from the camera point than the cull radius. Each live particle in the
// packet list projects its two points; if both are on screen it gets a
// 40-byte LINE_G2 packet (colour fading to black, particle alpha, alpha mode)
// that is added to the order table.

#include "include/vu0.h"

class classPRIM_OT;

struct EFC_PCKT_PARTICLE {
    short mPrev;                    // +0x0
    short mNext;                    // +0x2
    unsigned char _pad_4[2];
    unsigned char mAlpha;           // +0x6
    unsigned char _pad_7[0x19];
    sceVu0FVECTOR mPos[2];          // +0x20
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[8];
    short mTop;                     // +0x8
    unsigned char _pad_a[6];
    EFC_PCKT_PARTICLE mPckt[1];     // +0x10
};

struct LINE_G2 {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned char _pad_8[7];
    unsigned char mAlpha;           // +0xf
    unsigned int mXy0;              // +0x10
    int mZ0;                        // +0x14
    unsigned int mXy1;              // +0x18
    int mZ1;                        // +0x1c
    unsigned char mRgba0[4];        // +0x20
    unsigned int mRgba1;            // +0x24
};

struct SPR_WORK {
    unsigned char _pad_0[0x100];
    int mSxyz[2][4];                // 0x70000100
    unsigned char _pad_120[0x180];
    float mQ[2];                    // 0x700002a0
    unsigned char _pad_2a8[0xd8];
    float mCam_x;                   // 0x70000380
    float mCam_y;                   // 0x70000384
    float mCam_z;                   // 0x70000388
    float mCam_w;                   // 0x7000038c
    float mClip_dist;               // 0x70000390
};
#define SPR ((SPR_WORK *)0x70000000)

class classEFFECT {
public:
    unsigned char _pad_0[16];
    unsigned short mStatus;         // +0x10
    unsigned char mAlpha_type;      // +0x12
    unsigned char _pad_13[0xd];
    unsigned int mRgba;             // +0x20
    unsigned int mRadius_angle;     // +0x24
    short mZ_ofs;                   // +0x28
    unsigned char _pad_2a[0xe];
    EFC_PCKT_HEAD *mpData;          // +0x38
    unsigned char _pad_3c[0x14];
    float mPos_x;                   // +0x50
    float mPos_y;                   // +0x54
    float mPos_z;                   // +0x58
    void entry08_packet_particle(void);
};

extern unsigned int DAT_0043c100[] __attribute__((section(".data")));
extern int DAT_004f07f0 __attribute__((section(".data")));
extern float DAT_004d38b0[4][4] __attribute__((section(".data")));
extern LINE_G2 *DAT_004ecd3c __attribute__((section(".data")));
extern "C" int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
extern "C" void entry(classPRIM_OT *, void *, unsigned int);

static inline int Efc_clip_check(float x, float z)
{
    return SPR->mClip_dist < (x - SPR->mCam_x) * (x - SPR->mCam_x) + (z - SPR->mCam_z) * (z - SPR->mCam_z);
}

void classEFFECT::entry08_packet_particle(void)
{
    EFC_PCKT_PARTICLE * pPckt_top;
    EFC_PCKT_PARTICLE * pPckt;
    short pckt_no;
    short ctr;
    LINE_G2 * pLine;

    if (mStatus & 0x400) {
        if (Efc_clip_check(mPos_x, mPos_z)) {
            return;
        }
    }
    pPckt_top = mpData->mPckt;
    pckt_no = mpData->mTop;
    pLine = DAT_004ecd3c;
    while (pckt_no != -1) {
        pPckt = &pPckt_top[pckt_no];
        for (ctr = 0; ctr < 2; ctr++) {
            if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[ctr], pPckt->mPos[ctr], DAT_004d38b0, &SPR->mQ[ctr], mZ_ofs) == 0) {
                goto next;
            }
        }
        pLine->mTag0 = 0x80000000;
        pLine->mTag1 = 0x48200049;
        *(unsigned int *)pLine->mRgba0 = mRgba;
        pLine->mRgba1 = 0;
        pLine->mRgba0[3] = pPckt->mAlpha;
        pLine->mXy0 = (unsigned short)SPR->mSxyz[0][0] | (SPR->mSxyz[0][1] << 16);
        pLine->mZ0 = SPR->mSxyz[0][2];
        pLine->mXy1 = (unsigned short)SPR->mSxyz[1][0] | (SPR->mSxyz[1][1] << 16);
        pLine->mZ1 = SPR->mSxyz[1][2];
        pLine->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
        pLine->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
        entry((classPRIM_OT *)&DAT_004f07f0, pLine, SPR->mSxyz[0][2] >> 14);
        pLine++;
    next:
        pckt_no = pPckt->mNext;
    }
    DAT_004ecd3c = pLine;
}

#endif
