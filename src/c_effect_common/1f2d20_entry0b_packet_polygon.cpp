// Recovered from c_effect_common.cpp: entry0b_packet_polygon at 0x1f2d20, 788 bytes.

// Recovered from c_effect_common.cpp: classEFFECT::entry0b_packet_polygon at 0x1f2d20, 788 bytes.
// Draws a packet polygon effect as one textured sprite per live packet. When
// distance culling is on (status bit 0x400) nothing is drawn if the effect is
// farther in XZ from the camera point than the cull radius. Each visible
// packet projects its position. If it is on screen it gets a 56-byte sprite
// packet: two tag variants (packet flag 0 or not), the packet's texture
// words, the UV entry picked from the effect's UV table, the projected
// point and Q, the alpha mode and the size. The packet is added to the
// order table.

#ifndef RECOVERED_ENTRY0B_PACKET_POLYGON_CPP
#define RECOVERED_ENTRY0B_PACKET_POLYGON_CPP

#include "include/vu0.h"

class classPRIM_OT;

struct EFC_UV {
    unsigned int mUv0;              // +0x0
    unsigned int mUv1;              // +0x4
    unsigned int mUv2;              // +0x8
};

struct EFC_UV_HEAD {
    int mPad;                       // +0x0
    int mOfs;                       // +0x4
};

struct EFC_PCKT_POLYGON {
    short mPrev;                    // +0x0
    short mNext;                    // +0x2
    unsigned char _pad_4[0xc];
    unsigned char mType;            // +0x10
    unsigned char _pad_11;
    unsigned char mAlpha_type;      // +0x12
    unsigned char mSize;            // +0x13
    unsigned short *pUv_no;         // +0x14
    union {
        unsigned int mTex0;         // +0x18
        struct {
            unsigned char _pad_18[3];
            unsigned char mDisp;    // +0x1b
        } s;
    } u;
    unsigned int mCol;              // +0x1c
    sceVu0FVECTOR mPos;             // +0x20
};

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[4];
    unsigned short mSize;           // +0x4
    unsigned char _pad_6[2];
    short mTop;                     // +0x8
    unsigned char _pad_a[6];
    unsigned char mPckt[1];         // +0x10
};

struct SPRITE_PACKET {
    unsigned int mTag0;             // +0x0
    unsigned int mTag1;             // +0x4
    unsigned int mTex0;             // +0x8
    unsigned char _pad_c[3];
    unsigned char mAlpha;           // +0xf
    unsigned int mRgba;             // +0x10
    short m14;                      // +0x14
    short mSize;                    // +0x16
    unsigned int mUv1;              // +0x18
    unsigned int mUv2;              // +0x1c
    unsigned int mUv0;              // +0x20
    unsigned int mCol;              // +0x24
    int mX;                         // +0x28
    int mY;                         // +0x2c
    int mZ;                         // +0x30
    float mQ;                       // +0x34
};

struct SPR_WORK {
    unsigned char _pad_0[0x100];
    int mSxyz[3][4];                // 0x70000100
    unsigned char _pad_130[0x170];
    float mQ[3];                    // 0x700002a0
    unsigned char _pad_2ac[0xd4];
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
    unsigned char _pad_12[2];
    unsigned int mRgba;             // +0x14
    EFC_UV_HEAD *mpUv;              // +0x18
    unsigned char _pad_1c[0xc];
    short mZ_ofs;                   // +0x28
    unsigned char _pad_2a[0xe];
    EFC_PCKT_HEAD *mpData;          // +0x38
    unsigned char _pad_3c[0x14];
    float mPos_x;                   // +0x50
    float mPos_y;                   // +0x54
    float mPos_z;                   // +0x58
    void entry0b_packet_polygon(void);
};

extern unsigned int DAT_0043c100[];
extern int DAT_004f07f0;
extern float DAT_004d38b0[4][4];
extern SPRITE_PACKET *DAT_004ecd3c;
int Vu0_rot_trans_pers_NClip_Zofs(int *, float *, float (*)[4], float *, int);
void entry(classPRIM_OT *, void *, unsigned int);

static inline unsigned char Efc_clip_check(classEFFECT *pEfc)
{
    float dz = pEfc->mPos_z - SPR->mCam_z;
    float dx = pEfc->mPos_x - SPR->mCam_x;

    return SPR->mClip_dist < dx * dx + dz * dz;
}

void classEFFECT::entry0b_packet_polygon(void)
{
    unsigned char * pPckt_top;
    EFC_PCKT_POLYGON * pPckt;
    short pckt_no;
    int size;
    EFC_UV * pUv;
    SPRITE_PACKET * pSp;

    if (mStatus & 0x400) {
        if (Efc_clip_check(this) != 0) {
            return;
        }
    }
    pSp = DAT_004ecd3c;
    pckt_no = mpData->mTop;
    size = mpData->mSize;
    pPckt_top = mpData->mPckt;
    while (pckt_no != -1) {
        pPckt = (EFC_PCKT_POLYGON *)(pPckt_top + (short)pckt_no * size);
        if (pPckt->u.s.mDisp != 0) {
            pUv = (EFC_UV *)((int *)mpUv + mpUv->mOfs) + *pPckt->pUv_no;
            if (Vu0_rot_trans_pers_NClip_Zofs(SPR->mSxyz[0], pPckt->mPos, DAT_004d38b0, &SPR->mQ[0], mZ_ofs) != 0) {
                if (pPckt->mType == 0) {
                    pSp->mTag0 = 0x80000000;
                    pSp->mTag1 = 0x24380156;
                    pSp->mTex0 = pPckt->u.mTex0;
                    pSp->mUv1 = pUv->mUv1;
                    pSp->mUv2 = pUv->mUv2;
                    pSp->mUv0 = pUv->mUv0;
                    pSp->mCol = pPckt->mCol;
                    pSp->mX = SPR->mSxyz[0][0];
                    pSp->mY = SPR->mSxyz[0][1];
                    pSp->mZ = SPR->mSxyz[0][2];
                    pSp->mQ = SPR->mQ[0];
                    pSp->mTag1 |= *(unsigned char *)&DAT_0043c100[pPckt->mAlpha_type] << 11;
                    pSp->mAlpha = DAT_0043c100[pPckt->mAlpha_type] >> 8;
                    pSp->mRgba = mRgba;
                    pSp->m14 = 0;
                    pSp->mSize = pPckt->mSize;
                    entry((classPRIM_OT *)&DAT_004f07f0, pSp, SPR->mSxyz[0][2] >> 14);
                    pSp++;
                } else {
                    pSp->mTag0 = 0x80000000;
                    pSp->mTag1 = 0x28380154;
                    pSp->mTex0 = pPckt->u.mTex0;
                    pSp->mUv1 = pUv->mUv1;
                    pSp->mUv2 = pUv->mUv2;
                    pSp->mUv0 = pUv->mUv0;
                    pSp->mCol = pPckt->mCol;
                    pSp->mX = SPR->mSxyz[0][0];
                    pSp->mY = SPR->mSxyz[0][1];
                    pSp->mZ = SPR->mSxyz[0][2];
                    pSp->mQ = SPR->mQ[0];
                    pSp->mTag1 |= *(unsigned char *)&DAT_0043c100[pPckt->mAlpha_type] << 11;
                    pSp->mAlpha = DAT_0043c100[pPckt->mAlpha_type] >> 8;
                    pSp->mRgba = mRgba;
                    pSp->m14 = 0;
                    pSp->mSize = pPckt->mSize;
                    entry((classPRIM_OT *)&DAT_004f07f0, pSp, SPR->mSxyz[0][2] >> 14);
                    pSp++;
                }
            }
        }
        pckt_no = pPckt->mNext;
    }
    DAT_004ecd3c = pSp;
}

#endif
