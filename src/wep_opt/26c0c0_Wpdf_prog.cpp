// Recovered from wep_opt.cpp: Wpdf_prog at 0x26c0c0, 892 bytes.
// Wpdf_prog: dead grav if/else keeps retail empty branches

// Recovered from wep_opt.cpp: Wpdf_prog at 0x26c0c0, 892 bytes.
// Weapon df (a chain-like weapon) per-frame program, run while its free work
// count at +0xdc is positive. It rebuilds the root matrix, saves every
// joint's position and swing flag, and with no swing just follows the
// parents. Otherwise joints 0-1 follow their parents and joints 2-11 move by
// their stored velocity (joint 11 takes the weapon's current speed); each
// moved joint gets its new position and an up vector (straight up while its
// swing flag is set, else its parent's). While in mode 2 and the holder's
// motion has sequence bit 30 set, the end joint becomes a hit sphere.
// grav is set but never read: the retail code keeps the branches of those
// dead assignments, so they stay in the source to keep the bytes matching.

#ifndef RECOVERED_WPDF_PROG_CPP
#define RECOVERED_WPDF_PROG_CPP

#include "include/vu0.h"

class classMOTION_SPLINE {
public:
    unsigned char _pad_0[1];
    unsigned int seq_get(unsigned int work_attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x1f4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;             // +0x0
    sceVu0FMATRIX mLmat;            // +0x40
    unsigned char _pad_80[0x50];
    sceVu0FMATRIX *mpParent_mat;    // +0xd0
    unsigned char _pad_d4[0xc];
};

struct WPDF_FREE {
    sceVu0FVECTOR mVec[12];         // +0x0
    signed char mSwing[12];         // +0xc0
    signed char mSwing_old[12];     // +0xcc
    unsigned char _pad_d8[4];
    signed char mNum;               // +0xdc
};

class classHIT {
public:
    unsigned char _pad_0[1];
    void all_param_clear(void);
    void *hit_work_set(int id, int group, int hit_id, float (*pPos0)[4], float (*pPos1)[4],
                       float (*pOld0)[4], float (*pOld1)[4], float rad0, float rad1,
                       int hit_num, float time_div);
};

class classHIT_MAN {
public:
    unsigned char _pad_0[2];
    int hit_entry(classHIT *pHit);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x60];
    sceVu0FMATRIX mRoot_mat;        // +0x60
    unsigned char _pad_a0[0x10];
    short mRot[3];                  // +0xb0
    unsigned char _pad_b6[4];
    unsigned short mJoint_num;      // +0xba
    unsigned char _pad_bc[0x14];
    _JNT_WK *mpJoint;               // +0xd0
    unsigned char _pad_d4[0xc];
    sceVu0FMATRIX *mpWmat;          // +0xe0
    unsigned char _pad_e4[0x15c];
    float mSpd[3];                  // +0x240
    unsigned char _pad_24c[0x138];
    classCHARACTER *mpOwner;        // +0x384
    unsigned char _pad_388[0xd];
    signed char mMode0;             // +0x395
    unsigned char _pad_396;
    signed char mMode;              // +0x397
    unsigned char _pad_398[0x49];
    unsigned char m3e1;             // +0x3e1
    unsigned char _pad_3e2[0xce];
    classHIT mHit;                  // +0x4b0
    unsigned char _pad_4b1[0x7f];
    WPDF_FREE *mpFree;              // +0x530
};

extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

void Vu0_make_matrix_XYZ_ntrans(float (*m)[4], short *sv0);

void Wpdf_prog(classWEAPON *pWep)
{
    WPDF_FREE *pWf = pWep->mpFree;
    classCHARACTER *pParent = pWep->mpOwner;
    sceVu0FVECTOR pos_now[12];
    sceVu0FVECTOR pos_old[12];
    sceVu0FMATRIX *pWmat;
    sceVu0FMATRIX *pWmat_p;
    _JNT_WK *pJnt;
    float grav;
    int count0;

    if (pWf->mNum <= 0) {
        return;
    }
    Vu0_make_matrix_XYZ_ntrans(pWep->mRoot_mat, pWep->mRot);
    pWep->mRoot_mat[3][3] = 1.0f;
    for (count0 = 0; count0 < pWep->mJoint_num; count0++) {
        pWmat = &pWep->mpWmat[count0];
        Vu0CopyVector(pos_old[count0], (*pWmat)[3]);
        pWf->mSwing_old[count0] = pWf->mSwing[count0];
    }
    if (pWf->mNum <= 0) {
        for (count0 = 0; count0 < pWep->mJoint_num; count0++) {
            pJnt = &pWep->mpJoint[count0];
            pWmat = &pWep->mpWmat[count0];
            sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
            Vu0CopyVectorMove(pos_now[count0], (*pWmat)[3]);
        }
        return;
    }
    for (count0 = 0; count0 < 2; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        sceVu0MulMatrix(*pWmat, *pJnt->mpParent_mat, pJnt->mMat);
        Vu0CopyVectorMove(pos_now[count0], (*pWmat)[3]);
    }
    for (count0 = 2; count0 < 12; count0++) {
        if (count0 != 11) {
            if (pWep->mMode0 != 2) { grav = 1.0f; } else { grav = 0.5f; }
        } else {
            if (pParent != 0 && (pParent->mCondition & 0x40000000)) { grav = 0.5f; } else { grav = 1.0f; }
            pWf->mVec[count0][0] = pWep->mSpd[0];
            pWf->mVec[count0][1] = pWep->mSpd[1];
            pWf->mVec[count0][2] = pWep->mSpd[2];
        }
        sceVu0AddVector(pos_now[count0], pos_old[count0], pWf->mVec[count0]);
    }
    for (count0 = 2; count0 < 12; count0++) {
        pJnt = &pWep->mpJoint[count0];
        pWmat = &pWep->mpWmat[count0];
        pWmat_p = pJnt->mpParent_mat;
        Vu0CopyVectorMove((*pWmat)[3], pos_now[count0]);
        if (pWf->mSwing[count0]) {
            (*pWmat)[1][0] = 0.0f;
            (*pWmat)[1][1] = 1.0f;
            (*pWmat)[1][2] = 0.0f;
            (*pWmat)[1][3] = 0.0f;
        } else {
            Vu0CopyVectorMove((*pWmat)[1], (*pWmat_p)[1]);
        }
    }
    pWep->mHit.all_param_clear();
    if (pWep->mMode == 2 && (pParent->mpMotion->seq_get(0) & 0x40000000)) {
        pWep->mHit.hit_work_set(0, 7, (int)pParent, &pos_now[11], &pos_now[11], &pos_old[11], &pos_old[11],
                                30.0f, 30.0f, 1, 4.0f);
        DAT_004b1c08.hit_entry(&pWep->mHit);
    }
    pWep->m3e1 = 0;
}

#endif
