// Recovered from om04.cpp: om04_open at 0x1e5590, 412 bytes.
// om04 open

// Recovered from om04.cpp: om04_open at 0x1e5590, 412 bytes.
// Opens door object 4 in stages: waits 16 frames, plays the door sound and
// puffs five sand clouds along the door's facing, then swings the door joint
// 16 units a frame, marking it passable at 512 and stopping at 1024. Every
// frame it copies the swing angle to the second joint and rebuilds both
// joint matrices.

#ifndef RECOVERED_OM04_OPEN_CPP
#define RECOVERED_OM04_OPEN_CPP

#include "include/vu0.h"

struct _JNT_WK {
    unsigned char _pad_0[0xc2];
    short mRot_y;                   // +0xc2
    unsigned char _pad_c4[0x2a0 - 0xc4];
    unsigned char mJnt2[0xc2];      // +0x2a0
    short mRot2_y;                  // +0x362
};

class classOM {
public:
    unsigned char _pad_0[23];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x78];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x30];
    _JNT_WK *mpJnt;                 // +0xd0
    unsigned char _pad_d4[0xc];
    float (*mpMat)[4];              // +0xe0
    unsigned char _pad_e4[0x1a8];
    unsigned int mAdj_flag;         // +0x28c
    unsigned char _pad_290[0x23d];
    signed char mMuteki_flag;       // +0x4cd
};

extern unsigned char DAT_004b1c18 __attribute__((section(".sdata")));

void se_call_obj_door(unsigned char no, unsigned int work);
void Set_sandsmoke(float *pos, unsigned int type);
void Om_jnt_make_matrix(_JNT_WK *pJnt);

void om04_open(classOM *pOm)
{
    _JNT_WK *pJnt = pOm->mpJnt;
    int i;

    pOm->mMuteki_flag = 5;
    switch (pOm->mRno3) {
    case 0:
        DAT_004b1c18 = 0;
        pOm->mRno3++;
    case 1:
        DAT_004b1c18++;
        if (DAT_004b1c18 >= 16) {
            pOm->mRno3++;
        }
        break;
    case 2: {
        sceVu0FVECTOR sand_dis = { 40.0f, 10.0f, 0.0f, 0.0f };
        sceVu0FVECTOR sand_pos;

        pOm->mRno3++;
        se_call_obj_door(6, (unsigned int)pOm);
        sceVu0ApplyMatrix(sand_dis, pOm->mpMat, sand_dis);
        sceVu0AddVector(sand_pos, pOm->mPos, sand_dis);
        for (i = 0; i < 5; i++) {
            Set_sandsmoke(sand_pos, 2);
            sceVu0AddVector(sand_pos, sand_pos, sand_dis);
        }
        break;
    }
    case 3:
        pJnt->mRot_y += 16;
        if (pJnt->mRot_y >= 512) {
            pOm->mAdj_flag |= 1;
        }
        if (pJnt->mRot_y >= 1024) {
            pJnt->mRot_y = 1024;
            pOm->mRno3++;
        }
        break;
    case 4:
        break;
    }
    pJnt->mRot2_y = pJnt->mRot_y;
    Om_jnt_make_matrix(pJnt);
    Om_jnt_make_matrix((_JNT_WK *)pJnt->mJnt2);
}

#endif
