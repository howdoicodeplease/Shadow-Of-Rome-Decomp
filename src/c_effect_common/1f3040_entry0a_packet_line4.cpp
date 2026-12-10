// Recovered from c_effect_common.cpp: entry0a_packet_line4 at 0x1f3040, 764 bytes.
// line4 packet entry; strip pointer is the loop-carried variable, pBase = strip each packet

// Recovered from c_effect_common.cpp: classEFFECT::entry0a_packet_line4 at
// 0x1f3040, 764 bytes.
// Draws a four-segment line effect: for every live packet its five points
// are projected (nothing is drawn unless all are on screen) and a line
// strip with alpha fading from full to zero along it is added to the
// order table. Distance culling as in the other packet entries.

#ifndef RECOVERED_ENTRY0A_PACKET_LINE4_CPP
#define RECOVERED_ENTRY0A_PACKET_LINE4_CPP

#include "include/vu0.h"

class classPRIM_OT;

struct EFC_PCKT_LINE4 {
    short mPrev;                    // +0x0
    short mNext;                    // +0x2
    unsigned char _pad_4[2];
    unsigned char mAlpha;           // +0x6
    unsigned char _pad_7[0x20 - 7];
    sceVu0FVECTOR mPos[5];          // +0x20
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[4];
    unsigned short mSize;           // +0x4
    unsigned char _pad_6[2];
    short mTop;                     // +0x8
    unsigned char _pad_a[6];
    EFC_PCKT_LINE4 mPckt[1];        // +0x10
};

struct LINE_G {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned char _pad_8[7];
    unsigned char mAlpha;           // +0xf
};

struct STRIP_XYZ_RGB {
    short mX;                       // +0x0
    short mY;                       // +0x2
    int mZ;                         // +0x4
    union {
        unsigned int mRgba;         // +0x8
        unsigned char mCol[4];
    } u;
    unsigned char _pad_c[4];
};

struct SPR_WORK {
    unsigned char _pad_0[0x100];
    int mSxyz[5][4];                // 0x70000100
    unsigned char _pad_150[0x2a0 - 0x150];
    float mQ[5];                    // 0x700002a0
    unsigned char _pad_2b4[0x380 - 0x2b4];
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
    unsigned char _pad_13[0x20 - 0x13];
    unsigned int mRgba;             // +0x20
    unsigned char _pad_24[4];
    short mZ_ofs;                   // +0x28
    unsigned char _pad_2a[0xe];
    EFC_PCKT_HEAD *mpData;          // +0x38
    unsigned char _pad_3c[0x14];
    float mPos_x;                   // +0x50
    float mPos_y;                   // +0x54
    float mPos_z;                   // +0x58
    void entry0a_packet_line4(void);
};

extern unsigned int DAT_0043c100[];
extern int DAT_004f07f0;
extern float DAT_004d38b0[4][4];
extern LINE_G *DAT_004ecd3c;
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(classPRIM_OT *, void *, unsigned int);

static inline unsigned char Efc_clip_check(classEFFECT *pEfc)
{
    float dz = pEfc->mPos_z - SPR->mCam_z;
    float dx = pEfc->mPos_x - SPR->mCam_x;

    return SPR->mClip_dist < dx * dx + dz * dz;
}

void classEFFECT::entry0a_packet_line4(void)
{
    EFC_PCKT_LINE4 *pPckt_top;
    EFC_PCKT_LINE4 *pPckt;
    short pckt_no;
    short ctr;
    LINE_G *pBase;
    STRIP_XYZ_RGB *pStrip;

    if (mStatus & 0x400) {
        if (Efc_clip_check(this) != 0) {
            return;
        }
    }
    pPckt_top = mpData->mPckt;
    pStrip = (STRIP_XYZ_RGB *)DAT_004ecd3c;
    pckt_no = mpData->mTop;
    while (pckt_no != -1) {
        pPckt = &pPckt_top[pckt_no];
        for (ctr = 0; ctr < 5; ctr++) {
            if (!Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[ctr], pPckt->mPos[ctr], DAT_004d38b0, &SPR->mQ[ctr], mZ_ofs)) {
                goto next;
            }
        }
        pBase = (LINE_G *)pStrip;
        pBase->mTag0 = 0x80000000;
        pBase->mTag1 = 0x6c28004a;
        pStrip = (STRIP_XYZ_RGB *)(pBase + 1);
        pStrip->mX = SPR->mSxyz[0][0];
        pStrip->mY = SPR->mSxyz[0][1];
        pStrip->mZ = SPR->mSxyz[0][2];
        pStrip->u.mRgba = mRgba;
        pStrip->u.mCol[3] = (pPckt->mAlpha * 4u) >> 2;
        pStrip++;
        pStrip->mX = SPR->mSxyz[1][0];
        pStrip->mY = SPR->mSxyz[1][1];
        pStrip->mZ = SPR->mSxyz[1][2];
        pStrip->u.mRgba = mRgba;
        pStrip->u.mCol[3] = (pPckt->mAlpha * 3u) >> 2;
        pStrip++;
        pStrip->mX = SPR->mSxyz[2][0];
        pStrip->mY = SPR->mSxyz[2][1];
        pStrip->mZ = SPR->mSxyz[2][2];
        pStrip->u.mRgba = mRgba;
        pStrip->u.mCol[3] = (pPckt->mAlpha * 2u) >> 2;
        pStrip++;
        pStrip->mX = SPR->mSxyz[3][0];
        pStrip->mY = SPR->mSxyz[3][1];
        pStrip->mZ = SPR->mSxyz[3][2];
        pStrip->u.mRgba = mRgba;
        pStrip->u.mCol[3] = (pPckt->mAlpha * 1u) >> 2;
        pStrip++;
        pStrip->mX = SPR->mSxyz[4][0];
        pStrip->mY = SPR->mSxyz[4][1];
        pStrip->mZ = SPR->mSxyz[4][2];
        pStrip->u.mRgba = mRgba;
        pStrip->u.mCol[3] = 0;
        pStrip++;
        pBase->mTag1 |= *(unsigned char *)&DAT_0043c100[mAlpha_type] << 11;
        pBase->mAlpha = DAT_0043c100[mAlpha_type] >> 8;
        entry((classPRIM_OT *)&DAT_004f07f0, pBase, SPR->mSxyz[0][2] >> 14);
    next:
        pckt_no = pPckt->mNext;
    }
    DAT_004ecd3c = (LINE_G *)pStrip;
}

#endif
