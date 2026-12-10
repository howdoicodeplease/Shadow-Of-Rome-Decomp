// Recovered from c_rigidbody.cpp: calc_velocity at 0x32e230, 1108 bytes.
// calc_velocity

#ifndef RECOVERED_CALC_VELOCITY_CPP
#define RECOVERED_CALC_VELOCITY_CPP

#include "include/vu0.h"

class classRIGIDBODY {
public:
    float mMass;             // +0x0
    unsigned char _pad_4[0xc];
    sceVu0FVECTOR mIg;       // +0x10
    sceVu0FVECTOR mPos;      // +0x20
    sceVu0FMATRIX mRot;      // +0x30
    sceVu0FVECTOR mVel;      // +0x70
    sceVu0FVECTOR mOmega;    // +0x80
    sceVu0FVECTOR mMom;      // +0x90
    sceVu0FVECTOR mForce;    // +0xa0
    sceVu0FVECTOR mTorque;   // +0xb0
    void calc_velocity(float dt);
};

void classRIGIDBODY::calc_velocity(float dt)
{
    sceVu0FVECTOR ft;
    sceVu0FVECTOR tq;
    sceVu0FMATRIX inv_rot;
    sceVu0FVECTOR dwdt1;
    sceVu0FVECTOR dwdt2;
    sceVu0FVECTOR dwdt3;
    sceVu0FVECTOR dwdt4;
    sceVu0FVECTOR wg_work;
    sceVu0FVECTOR k1;
    sceVu0FVECTOR k2;
    sceVu0FVECTOR k3;
    sceVu0FVECTOR k4;
    sceVu0FVECTOR wg_add;

    sceVu0ScaleVector(ft, mForce, dt / mMass);
    ft[3] = 0.0f;
    sceVu0AddVector(mVel, mVel, ft);
    sceVu0TransposeMatrix(inv_rot, mRot);
    sceVu0ApplyMatrix(tq, inv_rot, mTorque);

    dwdt1[0] = (tq[0] + mMom[2] * (mMom[1] * (mIg[1] - mIg[2]))) / mIg[0];
    dwdt1[1] = (tq[1] + mMom[0] * (mMom[2] * (mIg[2] - mIg[0]))) / mIg[1];
    dwdt1[2] = (tq[2] + mMom[1] * (mMom[0] * (mIg[0] - mIg[1]))) / mIg[2];
    dwdt1[3] = 0.0f;
    sceVu0ScaleVector(k1, dwdt1, dt);
    sceVu0ScaleVector(wg_work, k1, 0.5f);
    sceVu0AddVector(wg_work, wg_work, mMom);

    dwdt2[0] = (tq[0] + wg_work[2] * (wg_work[1] * (mIg[1] - mIg[2]))) / mIg[0];
    dwdt2[1] = (tq[1] + wg_work[0] * (wg_work[2] * (mIg[2] - mIg[0]))) / mIg[1];
    dwdt2[2] = (tq[2] + wg_work[1] * (wg_work[0] * (mIg[0] - mIg[1]))) / mIg[2];
    dwdt2[3] = 0.0f;
    sceVu0ScaleVector(k2, dwdt2, dt);
    sceVu0ScaleVector(wg_work, k2, 0.5f);
    sceVu0AddVector(wg_work, wg_work, mMom);

    dwdt3[0] = (tq[0] + wg_work[2] * (wg_work[1] * (mIg[1] - mIg[2]))) / mIg[0];
    dwdt3[1] = (tq[1] + wg_work[0] * (wg_work[2] * (mIg[2] - mIg[0]))) / mIg[1];
    dwdt3[2] = (tq[2] + wg_work[1] * (wg_work[0] * (mIg[0] - mIg[1]))) / mIg[2];
    dwdt3[3] = 0.0f;
    sceVu0ScaleVector(k3, dwdt3, dt);
    sceVu0AddVector(wg_work, k3, mMom);

    dwdt4[0] = (tq[0] + wg_work[2] * (wg_work[1] * (mIg[1] - mIg[2]))) / mIg[0];
    dwdt4[1] = (tq[1] + wg_work[0] * (wg_work[2] * (mIg[2] - mIg[0]))) / mIg[1];
    dwdt4[2] = (tq[2] + wg_work[1] * (wg_work[0] * (mIg[0] - mIg[1]))) / mIg[2];
    dwdt4[3] = 0.0f;
    sceVu0ScaleVector(k4, dwdt4, dt);

    sceVu0ScaleVector(k1, k1, 1.0f / 6.0f);
    sceVu0ScaleVector(k2, k2, 1.0f / 3.0f);
    sceVu0ScaleVector(k3, k3, 1.0f / 3.0f);
    sceVu0ScaleVector(k4, k4, 1.0f / 6.0f);
    sceVu0AddVector(wg_add, k1, k2);
    sceVu0AddVector(wg_add, wg_add, k3);
    sceVu0AddVector(wg_add, wg_add, k4);
    sceVu0AddVector(mMom, mMom, wg_add);
    sceVu0ApplyMatrix(mOmega, mRot, mMom);
    sceVu0FVECTOR clear_vec = {0.0f, 0.0f, 0.0f, 0.0f};
    sceVu0CopyVector(mForce, clear_vec);
    sceVu0CopyVector(mTorque, clear_vec);
}

#endif
