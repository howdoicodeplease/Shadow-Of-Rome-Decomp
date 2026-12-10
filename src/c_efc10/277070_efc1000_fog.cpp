// Recovered from c_efc10.cpp: efc1000_fog at 0x277070, 836 bytes.

// Recovered from c_efc10.cpp: classEFC10::efc1000_fog at 0x277070, 836 bytes.
// Fog effect. On the first frame it allocates four fog polygons, each with
// a random offset, alternating tint and a depth step. Every frame it moves
// the polygons by how far the camera moved and turned since the last frame,
// then stores the camera position and angles for next time. It ends when
// the packets run out and the end flag (m2d) is set.

#ifndef RECOVERED_EFC1000_FOG_CPP
#define RECOVERED_EFC1000_FOG_CPP

#include "include/vu0.h"

class classEFC_PCKT_SYS;
class classEFFECT;

struct EFC_PCKT_POLYGON {
    unsigned char _pad_0[7];
    unsigned char m7;              // +0x07
    unsigned char _pad_8[9];
    unsigned char m11;             // +0x11
    unsigned char m12;             // +0x12
    unsigned char _pad_13;
    unsigned int * m14;            // +0x14
    unsigned int m18;              // +0x18
    unsigned int m1c;              // +0x1c
    float m20;                     // +0x20
    float m24;                     // +0x24
    float m28;                     // +0x28
    unsigned char _pad_2c[4];
    float m30;                     // +0x30
    float m34;                     // +0x34
    unsigned char _pad_38[4];
    float m3c;                     // +0x3c
};

class classEFC10 {
public:
    unsigned char _pad_0[0x10];
    unsigned short mStatus;        // +0x10
    unsigned char _pad_12[0x18 - 0x12];
    unsigned int * mpEfd;          // +0x18
    unsigned char _pad_1c[4];
    unsigned int mRgba;            // +0x20
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char mRno0;           // +0x2c
    unsigned char mEnd;            // +0x2d
    unsigned char _pad_2e[0x38 - 0x2e];
    classEFC_PCKT_SYS * mpData;    // +0x38
    unsigned char _pad_3c[0x50 - 0x3c];
    sceVu0FVECTOR mPos;            // +0x50
    sceVu0FVECTOR mPos_old;        // +0x60
    unsigned char _pad_70[0x90 - 0x70];
    sceVu0FVECTOR mCam_pos;        // +0x90
    short mCam_ang[2];             // +0xa0
    void efc1000_fog(void);
};

struct CAMERA_WORK {
    sceVu0FVECTOR mPos;            // +0x00
    unsigned char _pad_10[0x10];
    short mAng[2];                 // +0x20
};

extern CAMERA_WORK DAT_004c8b40;
extern sceVu0FMATRIX DAT_004d39b0;

extern "C" unsigned int packet_malloc(classEFFECT *, unsigned char, unsigned short, unsigned int);
extern "C" EFC_PCKT_POLYGON * call(classEFC_PCKT_SYS *);
extern "C" int Dir_diff_get(int, int);
extern "C" unsigned int move(classEFC_PCKT_SYS *, void *);
extern "C" unsigned int efc1000_pckt_fog_move(EFC_PCKT_POLYGON *);

#define RAND_STEP() (*(unsigned int *)0x4ec270 = \
    ((*(unsigned int *)0x4ec270 << 1) + (*(unsigned int *)0x4ec270 >> 31) + 1) ^ 0x873ca9e5u)

void classEFC10::efc1000_fog(void)
{
    classEFC_PCKT_SYS * pSys;
    EFC_PCKT_POLYGON * pPckt;
    unsigned int i;
    unsigned int result;
    unsigned int zofs;

    sceVu0CopyVector(mPos_old, mPos);
    switch (mRno0) {
    case 0:
        if (!packet_malloc((classEFFECT *)this, 4, 4, 0)) {
            mStatus |= 0x8000;
            return;
        }
        pSys = mpData;
        zofs = 0xffff;
        i = 4;
        while (i--) {
            pPckt = call(pSys);
            if (pPckt) {
                pPckt->m7 = 0;
                pPckt->m12 = 1;
                pPckt->m14 = mpEfd + mpEfd[RAND_STEP() % 1 + 2];
                pPckt->m11 = ((unsigned char *)pPckt->m14)[2];
                pPckt->m18 = mRgba;
                pPckt->m1c = zofs;
                pPckt->m20 = RAND_STEP() & 0x1f;
                pPckt->m24 = RAND_STEP() & 0x1f;
                if (i & 1) {
                    pPckt->m30 = 0.64f;
                    pPckt->m34 = 0.0f;
                } else {
                    pPckt->m30 = 0.0f;
                    pPckt->m34 = 0.32f;
                }
                pPckt->m28 = (float)i / 4.0f;
                pPckt->m3c = 1.0f;
            }
            zofs -= 0x3fff;
        }
        mRno0++;
    case 1:
        sceVu0SubVector((float *)0x70000000, DAT_004c8b40.mPos, mCam_pos);
        sceVu0ApplyMatrix((float *)0x70000010, DAT_004d39b0, (float *)0x70000000);
        *(int *)0x70000100 = (Dir_diff_get(DAT_004c8b40.mAng[0], mCam_ang[0]) << 5) >> 9;
        *(int *)0x70000104 = (Dir_diff_get(DAT_004c8b40.mAng[1], mCam_ang[1]) << 5) >> 9;
        pSys = mpData;
        result = move(pSys, (void *)efc1000_pckt_fog_move);
        if (!result && mEnd == 1) {
            mStatus |= 0x8000;
            return;
        }
        break;
    }
    sceVu0CopyVector(mCam_pos, DAT_004c8b40.mPos);
    mCam_ang[0] = DAT_004c8b40.mAng[0];
    mCam_ang[1] = DAT_004c8b40.mAng[1];
}

#endif
