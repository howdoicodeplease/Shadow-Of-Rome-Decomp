// Recovered from om0a.cpp: Om0a_hit_work_set at 0x293740, 444 bytes.
// Om0a wheel hits; static ofs_l/ofs_r tables placed with --data 0x459da0

// Om0a_hit_work_set  0x293740  (444 bytes)
// Om0a (wheeled object) hit setup: arms hit work 0 (left wheel, joint 4) or
// 1 (right wheel, joint 5) with a 40-unit sphere; on the type-3 model the
// second offset slot is pushed out by the wheel radius first.

#ifndef RECOVERED_OM0A_HIT_WORK_SET_CPP
#define RECOVERED_OM0A_HIT_WORK_SET_CPP

#include "include/vu0.h"

struct HIT_WORK {
    unsigned char _pad_0[0x68];
    unsigned short mPower;          // +0x68
    unsigned char _pad_6a[2];
    unsigned short m6c;             // +0x6c
    unsigned char _pad_6e[2];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0x80 - 0x78];
    unsigned char mType;            // +0x80
};

class classHIT {
public:
    int mNum;
    HIT_WORK *get_hit_work_adr(int id);
    void hit_work_set(int no, int type, int owner, float (*mtx)[4][4], float (*ofs0)[4],
                      float (*ofs1)[4], float r0, float r1, int flag, float scale);
};

class classOM {
public:
    unsigned char _pad_0[0x1a];
    unsigned char mType;            // +0x1a
    unsigned char _pad_1b[0xe0 - 0x1b];
    sceVu0FMATRIX *mpJoint;         // +0xe0
    unsigned char _pad_e4[0x430 - 0xe4];
    classHIT mHit;                  // +0x430
};

void Om0a_hit_work_set(classOM *pOm, int no, float wheel_r)
{
    unsigned int flg;
    static sceVu0FVECTOR ofs_l[2] = { { 24.0f, 0.0f, 0.0f, 1.0f }, { 5.0f, 0.0f, 0.0f, 1.0f } };
    static sceVu0FVECTOR ofs_r[2] = { { -24.0f, 0.0f, 0.0f, 1.0f }, { -5.0f, 0.0f, 0.0f, 1.0f } };

    flg = pOm->mType == 3;
    if (no == 0) {
        if (flg) {
            ofs_l[1][0] = 4.0f + wheel_r;
        }
        pOm->mHit.hit_work_set(0, 14, (int)pOm, &pOm->mpJoint[4], &ofs_l[flg], &ofs_l[flg],
                               40.0f, 40.0f, 1, 1.0f);
        pOm->mHit.get_hit_work_adr(0)->mAttr = 0x14000000002UL;
        pOm->mHit.get_hit_work_adr(0)->mPower = 4;
        pOm->mHit.get_hit_work_adr(0)->m6c = 0;
        pOm->mHit.get_hit_work_adr(0)->mType = 5;
    } else {
        if (flg) {
            ofs_r[1][0] = 1.0f - wheel_r;
        }
        pOm->mHit.hit_work_set(1, 14, (int)pOm, &pOm->mpJoint[5], &ofs_r[flg], &ofs_r[flg],
                               40.0f, 40.0f, 1, 1.0f);
        pOm->mHit.get_hit_work_adr(1)->mAttr = 0x14000000002UL;
        pOm->mHit.get_hit_work_adr(1)->mPower = 4;
        pOm->mHit.get_hit_work_adr(1)->m6c = 0;
        pOm->mHit.get_hit_work_adr(1)->mType = 5;
    }
}

#endif
