// Recovered from c_weapon.cpp: fall_pos_set at 0x1a2fe0, 3380 bytes.
// classWEAPON::fall_pos_set; float ABS macro compares with 0.0f (ABS(mSpd_y < 2.0f) typo in original), table mask 0x3000UL gives lwu

// classWEAPON::fall_pos_set at 0x1a2fe0, 3380 bytes (c_weapon.cpp).

#ifndef RECOVERED_FALL_POS_SET_CPP
#define RECOVERED_FALL_POS_SET_CPP

#include "include/vu0.h"

class classADJ_SCR_LINE;
class classADJ_SCR_MAN;
class classWEAPON_MAN;

struct _JNT_WK { unsigned char _pad[0xc0]; short mRot_x; };
struct HIT_WORK { unsigned char _pad[0x60]; void * mpOwner; };
class classHIT { public: int mWork_num; HIT_WORK * mpWork_adr; void * mpParent; };
struct WEP_OFFSET_TBL { float f[4]; };
struct WEP_DATA_TBL { short mLife; unsigned char _pad[38]; };

class classWEAPON {
public:
    unsigned char mBe_flag;
    unsigned char mGroup;                   // +0x001
    unsigned char mId;                      // +0x002
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                          // +0x090
    float mOld[4];                          // +0x0a0
    short mDir_x;                           // +0x0b0
    short mDir_y;                           // +0x0b2
    unsigned char _pad_b4[0xd0 - 0xb4];
    _JNT_WK * mpJnt;                        // +0x0d0
    unsigned char _pad_d4[0xe0 - 0xd4];
    float (*mpWmat)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x240 - 0xe4];
    float mSpd_x;                           // +0x240
    float mSpd_y;                           // +0x244
    float mSpd_z;                           // +0x248
    float mSpd_w;
    unsigned char _pad_250[0x388 - 0x250];
    void * mpParent_throw;                  // +0x388
    unsigned char _pad_38c[0x3d8 - 0x38c];
    float mCenter_pos_y;                    // +0x3d8
    unsigned char _pad_3dc[0x3f0 - 0x3dc];
    unsigned char mAdj_line[0xa0];          // +0x3f0
    float mAdj_pos0[4];                     // +0x490
    float mAdj_pos1[4];                     // +0x4a0
    classHIT mHit;                          // +0x4b0
    int mScr_adj_flag;                      // +0x4bc
    float mScr_adj_wall_norm[4];            // +0x4c0
    float mScr_adj_floor_norm[4];           // +0x4d0
    unsigned char _pad_4e0[8];
    unsigned long mWep_equip_flag;          // +0x4e8
    unsigned long mWep_throw_flag;          // +0x4f0
    unsigned char _pad_4f8[0x510 - 0x4f8];
    WEP_OFFSET_TBL * mpOfs_tbl;             // +0x510
    float * pExplode_tbl;
    signed char mThrow_out_flag;            // +0x518
    signed char mMotion_use_flag;
    signed char mReflect_flag;              // +0x51a
    int fall_pos_set(int init_flag);
};

extern unsigned char DAT_004c8a60[];
extern unsigned char DAT_004c8ad0[];
extern float DAT_004232f0[];
extern WEP_DATA_TBL DAT_00451fc6[];
extern unsigned int DAT_00434d70[];
extern unsigned char DAT_005558d0[];
extern void * DAT_004e6e60;
extern classWEAPON * DAT_00560754;

extern "C" void Vu0_make_matrix_XYZ(float (*)[4], short *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, float *, float *);
extern "C" float atan2f(float, float);
extern "C" float sqrtf(float);
extern "C" float sinf(float);
extern "C" int Dir_value_get(int);
extern "C" int wall_adj(classADJ_SCR_LINE *, float *, int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" unsigned int Set_punch_smoke(float *, unsigned int);
extern "C" void se_call_setid_com(unsigned int, classWEAPON *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" int life_set(classWEAPON *, int, int);
extern "C" int floor_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" int wall_check_pos(classADJ_SCR_LINE *, float *, float *);
extern "C" float Vu0_vector_length(float *);
extern "C" int wep_break_area_in_check(classWEAPON_MAN *, float *);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define IABS(x) ((x) < 0 ? -(x) : (x))
#define SIN(a) DAT_004232f0[(a) & 0xfff]
#define COS(a) DAT_004232f0[((a) + 1024) & 0xfff]
#define ADJ ((classADJ_SCR_LINE *)mAdj_line)
#define PI 3.1415927f

int classWEAPON::fall_pos_set(int init_flag)
{
    WEP_OFFSET_TBL * pOfs_tbl;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR vec;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR pos0;
    float height0;
    float height1;
    float length;
    float rad;
    float spd_y;
    float spd_z;
    short dir_x0;
    short dir_y0;
    short dir_y1;
    int destory;
    int flag0;
    int flag1;
    short dir[4];

    pOfs_tbl = &mpOfs_tbl[15];
    if ((mWep_throw_flag & 0x7000) == 0x4000) {
        dir[0] = mpJnt->mRot_x;
    } else if ((mWep_throw_flag & 0x7000) == 0x2000) {
        dir[0] = 1024;
    } else {
        dir[0] = 0;
    }
    dir[1] = mDir_y;
    dir[2] = 0;
    dir[3] = 0;
    Vu0_make_matrix_XYZ(mat, dir);
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = pOfs_tbl->f[0] > pOfs_tbl->f[3] ? pOfs_tbl->f[0] : pOfs_tbl->f[3];
    offset[3] = 0.0f;
    sceVu0ApplyMatrix(offset, mat, offset);
    sceVu0CopyVector(mAdj_pos0, mPos);
    sceVu0CopyVector(mAdj_pos1, mOld);
    sceVu0AddVector(mAdj_pos0, mAdj_pos0, offset);
    if ((mWep_throw_flag & 0x7000) == 0x4000) {
        sceVu0ScaleVector(offset, offset, 0.25f);
        sceVu0SubVector(mAdj_pos1, mAdj_pos1, offset);
    } else {
        sceVu0AddVector(mAdj_pos1, mAdj_pos1, offset);
        sceVu0SubVector(offset, mAdj_pos1, mAdj_pos0);
        sceVu0ScaleVector(offset, offset, 0.25f);
        sceVu0AddVector(mAdj_pos1, mAdj_pos1, offset);
    }
    if (mpParent_throw == DAT_004e6e60 && !mThrow_out_flag && !(mWep_equip_flag & 0x80000000000000UL)) {
        if (Adj_scr_line_check((classADJ_SCR_MAN *)DAT_004c8a60, 17, mAdj_pos0, mAdj_pos1, 0, 0)) {
            DAT_00560754 = this;
            mThrow_out_flag = 1;
        }
    }
    if ((mScr_adj_flag = Adj_scr_line_check((classADJ_SCR_MAN *)DAT_004c8ad0, 261, mAdj_pos0, mAdj_pos1, is_pos, mScr_adj_wall_norm))) {
        if (mScr_adj_flag & 1) {
            dir_x0 = (int)(atan2f(sqrtf(mScr_adj_wall_norm[0] * mScr_adj_wall_norm[0] + mScr_adj_wall_norm[2] * mScr_adj_wall_norm[2]), mScr_adj_wall_norm[1]) * 651.8986f) & 0xfff;
            dir_y0 = (int)(atan2f(mScr_adj_wall_norm[0], mScr_adj_wall_norm[2]) * 651.8986f) & 0xfff;
            dir_y1 = Dir_value_get(dir_y0 - mDir_y);
            if (mWep_equip_flag & 0x40000000) {
                mSpd_z *= 0.2f;
            } else {
                mSpd_z *= 0.7f;
            }
            spd_y = mSpd_y;
            spd_z = mSpd_z;
            mSpd_y = spd_y * ABS(COS((short)(dir_x0 * 2))) + spd_z * ABS(SIN((short)(dir_x0 * 2)));
            mSpd_z = ABS(spd_y * ABS(SIN((short)(dir_x0 * 2))) + spd_z * ABS(COS((short)(dir_x0 * 2))));
            if (IABS(dir_y1) < 1024) {
                mDir_y = (dir_y0 + dir_y1) & 0xfff;
            } else {
                mDir_y = (dir_y0 + dir_y1 + 2048) & 0xfff;
            }
            if (ABS(mSpd_y < 2.0f) && ABS(mSpd_z) < 2.0f) {
                sceVu0Normalize(vec, mScr_adj_wall_norm);
                sceVu0ScaleVector(vec, vec, 10.0f);
                sceVu0AddVector(mPos, is_pos, vec);
            }
            mReflect_flag = 1;
        }
        if (mScr_adj_flag & 4) {
            sceVu0Normalize(vec, mScr_adj_wall_norm);
            sceVu0ScaleVector(vec, vec, 10.0f);
            sceVu0AddVector(mPos, is_pos, vec);
            mSpd_y = -mSpd_y;
            mReflect_flag = 1;
        }
        if ((mWep_throw_flag & 0x7000) != 0x4000) {
            wall_adj(ADJ, mScr_adj_wall_norm, 4);
        }
        if (mHit.mpWork_adr && this != get_hit_work_adr(&mHit, 0)->mpOwner) {
            get_hit_work_adr(&mHit, 0)->mpOwner = this;
        }
        Set_punch_smoke(is_pos, 0);
        se_call_setid_com(0x11000600, this, mGroup, mId, mPos, 0, 0, 0);
        if (!(mWep_throw_flag & 0x20000)) {
            destory = DAT_00451fc6[mId].mLife;
            if (destory < 0) {
                life_set(this, 1, 0);
            } else {
                life_set(this, 0, -destory / 8);
            }
        }
    }
    if (!init_flag || Adj_scr_line_check((classADJ_SCR_MAN *)DAT_004c8ad0, 262, mAdj_pos0, mAdj_pos1, is_pos, mScr_adj_wall_norm)) {
        sceVu0CopyVector(pos0, mPos);
        pos0[1] += 50.0f + mCenter_pos_y;
        if ((mWep_throw_flag & 0x7000) != 0x4000) {
            rad = PI * (float)mpJnt->mRot_x / 2048.0f;
            length = sinf(rad);
            flag0 = floor_check_pos(ADJ, pos0, &height0);
            if (mScr_adj_flag & 1) {
                if ((flag1 = wall_check_pos(ADJ, pos0, &height1))) {
                    flag0 |= flag1;
                    if (height0 < height1) height0 = height1;
                }
            } else {
                flag1 = 0;
            }
            height0 += mCenter_pos_y;
        } else {
            if (!init_flag) {
                flag0 = floor_check_pos(ADJ, pos0, &height0);
                height0 += mCenter_pos_y;
            } else {
                flag0 = -1;
                rad = PI * (float)mpJnt->mRot_x / 2048.0f;
                height0 = is_pos[1] + 20.0f * sinf(rad);
            }
            flag1 = 0;
        }
        height1 = ABS(30.0f + (mCenter_pos_y + (mPos[1] - mOld[1])));
        if (init_flag
            || (flag0 > 0 && mPos[1] <= height0 + height1 && !(mPos[1] <= height0 - height1))
            || (flag0 < 0 && mpWmat[3][3][1] <= height0 + height1 && !(mpWmat[3][3][1] <= height0 - height1))) {
            if (flag0 > 0) mPos[1] = height0;
            if (!(mWep_throw_flag & 0x20000)) {
                destory = DAT_00451fc6[mId].mLife;
                if (destory < 0) {
                    life_set(this, 1, 0);
                } else if (destory > 0) {
                    length = Vu0_vector_length(&mSpd_x);
                    if (length > 30.0f) {
                        life_set(this, 0, -(destory + (int)(length - 30.0f) * 5));
                    } else if (length > 15.0f) {
                        life_set(this, 0, -destory);
                    }
                }
            }
            if ((DAT_00434d70[mId] & 0x3000UL) == 0x1000) {
                sceVu0FVECTOR pos1;
                sceVu0CopyVector(pos1, mPos);
                pos1[1] -= mCenter_pos_y;
                if (mThrow_out_flag || wep_break_area_in_check((classWEAPON_MAN *)DAT_005558d0, pos1)) {
                    mWep_equip_flag &= ~0x3000000000UL;
                    life_set(this, 1, 0);
                }
                if (mWep_equip_flag & 0x4000000000000UL) {
                    sceVu0SubVector(pos1, mpWmat[3][3], mPos);
                    sceVu0AddVector(pos1, pos1, mpWmat[3][3]);
                    if (wep_break_area_in_check((classWEAPON_MAN *)DAT_005558d0, pos1)) {
                        mWep_equip_flag &= ~0x3000000000UL;
                        life_set(this, 1, 0);
                    }
                }
            }
            if (!flag1) {
                mReflect_flag = 0;
                return 1;
            }
            mSpd_y = -mSpd_y / 2.0f;
        }
    }
    return 0;
}

#endif
