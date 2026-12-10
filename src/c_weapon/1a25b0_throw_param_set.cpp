// Recovered from c_weapon.cpp: throw_param_set at 0x1a25b0, 1924 bytes.
// throw_param_set

// throw_param_set at 0x1a25b0, 1924 bytes.

#ifndef RECOVERED_THROW_PARAM_SET_CPP
#define RECOVERED_THROW_PARAM_SET_CPP

#include "include/vu0.h"

struct WEP_OFFSET_TBL {
    unsigned char jnt0;
    unsigned char jnt1;
};

struct HIT_WORK {
    unsigned char pad0[0x64];
    unsigned short m64;             // +0x64
    unsigned char pad66[0x70 - 0x66];
    unsigned long m70;              // +0x70
    unsigned char pad78[0x80 - 0x78];
    unsigned char m80;              // +0x80
    unsigned char pad81[0x8c - 0x81];
    short m8c;                      // +0x8c
    unsigned char pad8e[0xb0 - 0x8e];
    unsigned long mb0;              // +0xb0
};

struct WEP_DATA {
    unsigned char pad0[0xc];
    short m0c;                      // +0x0c
    unsigned char pade[0x10 - 0xe];
    unsigned long m10;              // +0x10
    unsigned long m18;              // +0x18
    unsigned char pad20[0x28 - 0x20];
};

class classHIT {
public:
    unsigned char pad0[4];
};

class classOBJ_MODEL {
public:
    unsigned char pad0[0x90];
    sceVu0FVECTOR mPos;             // +0x90
};

class classCHARACTER {
public:
    unsigned char mBe_flag;         // +0x00
    unsigned char mGroup;           // +0x01
    unsigned char pad2[6];
    unsigned char m8;               // +0x08
    unsigned char m9;               // +0x09
    unsigned char pada[0x20 - 0xa];
    unsigned long mCondition;       // +0x20
    unsigned char pad28[0x90 - 0x28];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char pada0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char padb4[0xe0 - 0xb4];
    sceVu0FMATRIX *mpJnt;           // +0xe0
    unsigned char pade4[0x504 - 0xe4];
    float m504;                     // +0x504
    float m508;                     // +0x508
};

class classWEAPON {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[18];
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x90 - 0x16];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mOfs;             // +0xa0
    unsigned char _pad_b0[2];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0xe0 - 0xb4];
    sceVu0FMATRIX *mpJnt;           // +0xe0
    unsigned char _pad_e4[0x244 - 0xe4];
    float mSpd_y;                   // +0x244
    float mSpd_z;                   // +0x248
    unsigned char _pad_24c[8];
    float mRate_y;                  // +0x254
    float mRate_z;                  // +0x258
    unsigned char _pad_25c[20];
    int mTimer0;                    // +0x270
    unsigned char _pad_274[0x384 - 0x274];
    classCHARACTER *mpParent;       // +0x384
    unsigned char _pad_388[15];
    signed char mParent_jnt_status; // +0x397
    unsigned char _pad_398[72];
    signed char mWep_hit_cancel_flag; // +0x3e0
    unsigned char _pad_3e1[0x4b0 - 0x3e1];
    classHIT mHit;                  // +0x4b0
    unsigned char _pad_4b4[0x4e1 - 0x4b4];
    signed char mJump_flag;         // +0x4e1
    unsigned char _pad_4e2[6];
    unsigned long mWep_flag;        // +0x4e8
    unsigned long mWep_throw_flag;  // +0x4f0
    unsigned char mWep_throw_group; // +0x4f8
    int throw_param_set(int flag, classOBJ_MODEL * pObj);
};

extern WEP_OFFSET_TBL **DAT_00432c40[];
extern float DAT_004232f0[];
extern unsigned long DAT_00434570[];
extern WEP_DATA DAT_00451fc0[];
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)
#define ABS(x) ((x) < 0 ? -(x) : (x))
static inline float SinF(short a) { return DAT_004232f0[(short)a & 0xfff]; }
static inline float CosF(short a) { return DAT_004232f0[((short)a + 0x400) & 0xfff]; }

extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" int Dir_move(short *, short, short);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void jnt_param_set(classWEAPON *, int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" void Vu0_make_matrix_Y(void *, short);
extern "C" int fall_pos_set(classWEAPON *, int);

int classWEAPON::throw_param_set(int flag, classOBJ_MODEL * pObj)
{
    WEP_OFFSET_TBL * pOfs_tbl;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR vec;
    float spd;
    int jnt_no;
    short ang;
    short dir_y;

    if (mWep_flag & 0x4000000000UL) return 0;
    switch (flag) {
    case 0:
    case 1:
    case 6:
        if (flag < 2) {
            if (pObj) {
                if (mpParent->mCondition & 0x8000000) {
                    dir_y = Dir_get(mpParent->mPos[0], mpParent->mPos[2], pObj->mPos[0], pObj->mPos[2]);
                } else {
                    if (flag == 0) {
                        pOfs_tbl = DAT_00432c40[mpParent->m8][mpParent->m9];
                        jnt_no = pOfs_tbl->jnt0;
                    } else {
                        pOfs_tbl = DAT_00432c40[mpParent->m8][mpParent->m9];
                        jnt_no = pOfs_tbl->jnt1;
                    }
                    dir_y = Dir_get(mpParent->mpJnt[jnt_no][3][0], mpParent->mpJnt[jnt_no][3][2], pObj->mPos[0], pObj->mPos[2]);
                }
            } else {
                dir_y = mpParent->mDir_y;
            }
            mDir_y = mpParent->mDir_y;
            if (ABS(Dir_diff_get(mpParent->mDir_y, dir_y)) < 128)
                Dir_move(&mDir_y, dir_y, 128);
        }
        mSpd_y = mpParent->m504;
        mSpd_z = mpParent->m508;
        mWep_throw_flag = mWep_flag & 0x7000;
        if (!mpParent->mGroup) {
            mWep_throw_group = 2;
            se_call_setid_com(0xd000600, (unsigned int)this, mGroup, mId, mPos, 0, 0, 0);
        } else {
            mWep_throw_group = 7;
            se_call_setid_com(0x2b000600, (unsigned int)this, mGroup, mId, mPos, 0, 0, 0);
        }
        vec[1] = 0.0f;
        break;
    case 2:
        mDir_y = (mpParent->mDir_y + (RAND_STEP() & 0x3ff) - 0xa00) & 0xfff;
        switch (mWep_flag & 0xc00) {
        case 0: spd = 20.0f; break;
        case 0x400: spd = 16.0f; break;
        case 0x800: spd = 12.0f; break;
        }
        ang = RAND_STEP() & 0x3ff;
        mSpd_y = spd * SinF(ang);
        mSpd_z = spd * CosF(ang);
        mRate_y = 0.8f;
        mRate_z = 0.0f;
        mWep_throw_flag = 0x2000;
        mWep_throw_group = 15;
        vec[1] = 0.0f;
        break;
    case 3:
    case 4:
        if (flag == 3) mDir_y = (mpParent->mDir_y - 1024) & 0xfff;
        else mDir_y = (mpParent->mDir_y + 1024) & 0xfff;
        mSpd_y = -5.0f;
        mSpd_z = 5.0f;
        mRate_y = 0.8f;
        mRate_z = 0.0f;
        mWep_throw_flag = mWep_flag & 0x7000;
        mWep_throw_group = 15;
        jnt_param_set(this, 0);
        vec[1] = mpJnt[0][3][1] - mpJnt[8][3][1];
        break;
    case 5:
        if (mpParent) mDir_y = mpParent->mDir_y;
        mSpd_y = 0.0f;
        mSpd_z = 0.0f;
        mRate_y = 0.8f;
        mRate_z = 0.0f;
        mWep_throw_flag = (DAT_00434570[mId] & 0x7000) | 0x60000;
        mWep_throw_group = 15;
        vec[1] = 0.0f;
        break;
    default:
        if (mpParent) mDir_y = mpParent->mDir_y;
        mSpd_y = 0.0f;
        mSpd_z = 0.0f;
        mRate_y = 0.8f;
        mRate_z = 0.0f;
        mWep_throw_flag = 0x1000;
        mWep_throw_group = 15;
        vec[1] = 0.0f;
        break;
    }
    if (mWep_throw_group != 15) {
        switch (mWep_flag & 0xc00) {
        case 0: mRate_y = 0.8f; mRate_z = 0.4f; break;
        case 0x400: mRate_y = 0.8f; mRate_z = 0.0f; break;
        case 0x800: mRate_y = 0.8f; mRate_z = 0.0f; break;
        }
        get_hit_work_adr(&mHit, 0)->m70 = DAT_00451fc0[mId].m10;
        get_hit_work_adr(&mHit, 0)->mb0 = DAT_00451fc0[mId].m18;
        get_hit_work_adr(&mHit, 0)->m8c = DAT_00451fc0[mId].m0c;
        get_hit_work_adr(&mHit, 0)->m80 = 8;
        if (mWep_flag & 0x2000000000000UL) get_hit_work_adr(&mHit, 0)->m64 = mDir_y;
        else get_hit_work_adr(&mHit, 0)->m64 = (unsigned short)(mDir_y + 2048);
        mWep_hit_cancel_flag = 1;
    }
    if (mBe_flag & 4) {
        vec[0] = 0.0f;
        vec[2] = 50.0f;
        vec[3] = 1.0f;
        Vu0_make_matrix_Y(mat, mDir_y);
        sceVu0ApplyMatrix(vec, mat, vec);
        if (mpParent) {
            sceVu0SubVector(mOfs, mpParent->mPos, vec);
            mOfs[1] = mpJnt[0][3][1];
        } else {
            sceVu0SubVector(mOfs, mpJnt[0][3], vec);
        }
        sceVu0CopyVector(mPos, mpJnt[0][3]);
        if (fall_pos_set(this, 0)) {
            if (mParent_jnt_status != 4) {
                mParent_jnt_status = 4;
                mRno1 = 0;
            }
        } else {
            mJump_flag = 1;
            mTimer0 = 0;
            if (mParent_jnt_status != 6) {
                mParent_jnt_status = 6;
                mRno1 = 0;
            }
        }
        return 1;
    }
    return 0;
}

#endif
