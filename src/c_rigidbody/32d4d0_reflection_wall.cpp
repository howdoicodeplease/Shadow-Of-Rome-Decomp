// Recovered from c_rigidbody.cpp: reflection_wall at 0x32d4d0, 744 bytes.
// big10 clean C

#ifndef RECOVERED_REFLECTION_WALL_CPP
#define RECOVERED_REFLECTION_WALL_CPP

// classRIGIDBODY::reflection_wall at 0x32d4d0 (c_rigidbody.cpp). Contact of
// the body with a wall: works out the contact velocity along the wall
// normal, turns the penetration and the bounce into a normal force (none if
// the body is already leaving), adds it and its torque, keeps the largest
// impulse, and with friction applies the friction force from calc_friction
// straight to the velocity and the body-frame angular velocity.

#include "include/vu0.h"

class classRIGIDBODY {
public:
    float mMass;             // +0x0
    unsigned char _pad_4[0xc];
    sceVu0FVECTOR mInertia;  // +0x10
    sceVu0FVECTOR mPos;      // +0x20
    sceVu0FMATRIX mRot;      // +0x30
    sceVu0FVECTOR mVel;      // +0x70
    sceVu0FVECTOR mOmega;    // +0x80
    sceVu0FVECTOR mOmega_b;  // +0x90
    sceVu0FVECTOR mForce;    // +0xa0
    sceVu0FVECTOR mTorque;   // +0xb0
    sceVu0FMATRIX mCoord;    // +0xc0
    float mImpulse_old;      // +0x100
    float mImpulse;          // +0x104
    void reflection_wall(float *point, float *world_normal, float e, float mue, float distance);
};

extern "C" void calc_friction(float *out_f, float mass, float *Ig, float *p, float *vel, float maxf, float *unused);

void classRIGIDBODY::reflection_wall(float *point, float *world_normal, float e, float mue, float distance)
{
    float m;
    sceVu0FMATRIX inv_rot;
    sceVu0FVECTOR nrm;
    sceVu0FVECTOR ra;
    sceVu0FMATRIX inv_coord;
    sceVu0FVECTOR v;
    sceVu0FVECTOR v_add;
    float N;
    sceVu0FVECTOR force_vec;
    sceVu0FVECTOR vr;
    sceVu0FVECTOR f_vec;
    float dot;
    sceVu0FVECTOR tq;
    sceVu0FVECTOR trans;
    float inv_mass;

    m = mMass;
    sceVu0TransposeMatrix(inv_rot, mRot);
    sceVu0ApplyMatrix(nrm, inv_rot, world_normal);
    sceVu0SubVector(ra, point, mCoord[3]);
    ra[3] = 0.0f;
    sceVu0TransposeMatrix(inv_coord, mCoord);
    sceVu0ApplyMatrix(ra, inv_coord, ra);
    sceVu0ApplyMatrix(v, inv_rot, mVel);
    sceVu0OuterProduct(v_add, mOmega_b, ra);
    sceVu0AddVector(v, v, v_add);
    N = 147.0f * m * distance - 4.9f * (1.0f - e) * m * sceVu0InnerProduct(v, nrm);
    if (N < 0.0f) {
        return;
    }
    sceVu0ScaleVector(force_vec, nrm, N);
    sceVu0ApplyMatrix(force_vec, mRot, force_vec);
    {
        sceVu0FVECTOR r;

        sceVu0SubVector(r, point, mPos);
        sceVu0OuterProduct(r, r, force_vec);
        sceVu0AddVector(mForce, mForce, force_vec);
        sceVu0AddVector(mTorque, mTorque, r);
    }
    mImpulse = N > mImpulse ? N : mImpulse;
    if (mue > 0.0f) {
        dot = sceVu0InnerProduct(v, nrm);
        sceVu0ScaleVector(vr, nrm, -1.0f * dot);
        sceVu0AddVector(vr, vr, v);
        calc_friction(f_vec, mMass, mInertia, ra, vr, 0.03f * (mue * N), nrm);
        sceVu0OuterProduct(tq, ra, f_vec);
        sceVu0ApplyMatrix(trans, mRot, f_vec);
        inv_mass = 1.0f / mMass;
        mVel[0] += trans[0] * inv_mass;
        mVel[1] += trans[1] * inv_mass;
        mVel[2] += trans[2] * inv_mass;
        mOmega_b[0] += tq[0] / mInertia[0];
        mOmega_b[1] += tq[1] / mInertia[1];
        mOmega_b[2] += tq[2] / mInertia[2];
    }
    sceVu0ApplyMatrix(mOmega, mRot, mOmega_b);
}

#endif
