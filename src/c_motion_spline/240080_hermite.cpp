// Recovered from c_motion_spline.cpp: hermite at 0x240080, 988 bytes.
// classMOTION_SPLINE::hermite; group2; basis temp statement order _t2,_T2,_t3_T2,_t2_T,_2t3_T3,_3t2_T2 fixes float const regs

// classMOTION_SPLINE::hermite at 0x240080 (c_motion_spline.cpp).

#ifndef RECOVERED_HERMITE_CPP
#define RECOVERED_HERMITE_CPP

#include "include/vu0.h"

class classMDR_MAN;
class IK_WORK;
class IK_INFO;
class SLOPE_ADJ_WORK;
class FALL_DOWN_WORK;

class MOTION_SE_SEQUENCE {
public:
    unsigned int seq[8];
};

class MOTION_SE_SEQUENCE_TBL {
public:
    unsigned int magic;
    unsigned short tbl_num;
    unsigned short reserved;
    MOTION_SE_SEQUENCE tbl[1];
};

class MOTION_TRACK {
public:
    unsigned short start;
    unsigned short length;
};

class MOTION_TRACK_TBL {
public:
    unsigned int magic;
    unsigned short track_num;
    unsigned short reserved;
    MOTION_TRACK track[1];
};

class SPLINE_MOTION_WORK {
public:
    float Move_last[4];
    float Move_value[4];
    float Move_sub[4];
    float Move_hokan[4];
    void *(pSlope[64]);
    unsigned short Spline_no[64][3];
    IK_WORK *pIk_work;
    void *pMotion;
    unsigned char *pJnt_kind;
    unsigned char *pJnt_no;
    unsigned int *(pSequence[3]);
    unsigned int Attr;
    unsigned int Result;
    signed char Null_trans_no;
    unsigned char Motion_no;
    unsigned char Joint_num;
    unsigned char Play_motion_set;
    unsigned char Track_no;
    unsigned char reserved[3];
    unsigned int Frame_no_old;
    unsigned int Frame_no;
    unsigned int Frame_no_max;
    int Frame_add;
    float Frame_no_max_f;
    unsigned int Frame_no_seq;
    float Hokan_frame_max;
    float Hokan_frame;
    unsigned int Sequence;
    unsigned int Sequence_old;
    void *pLmq;
    void *pLmq2;
    unsigned char Motion_set_id;
    unsigned char Motion_set_id_old;
    unsigned char Motion_set_id2;
    unsigned char Motion_set_id2_old;
    unsigned int Frame_no_start;
    MOTION_SE_SEQUENCE_TBL *pMotion_se_tbl;
    MOTION_TRACK_TBL *pMotion_track_tbl;
    unsigned char _pad1_4[4];
};

struct _JNT_WK {
    sceVu0FMATRIX mMat;            // +0x00
    unsigned char _pad_40[0x80 - 0x40];
    sceVu0FMATRIX mLmat;           // +0x80
    unsigned char _pad_c0[0xd6 - 0xc0];
    unsigned short mFlag;          // +0xd6
    unsigned char _pad_d8[0xe0 - 0xd8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mParts_num;     // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK * mpParts;             // +0x80
};

class classMOTION_BASE {
public:
    unsigned char _pad1_16[16];
    float mPos_old_sub[4];
    float mFloor_normal[4];
    int mFloor_at_no;
    unsigned int mCommon_attr;
    void *mpLmq;
    unsigned char mMotion_set_id;
    unsigned char _pad2_3[3];
    float mJnt_fix_pos[4];
    classMODEL *mpModel;
    classMODEL *mpWep_model;
    SLOPE_ADJ_WORK *mpSlope_adj_work;
    FALL_DOWN_WORK *mpFall_down_work;
    void (*mpMotion_set_own)(float ((*)[4])[4], void *);
    void (*mpMotion_move_own)(float ((*)[4])[4], void *);
    void (*mpMotion_hokan_own)(float ((*)[4])[4], void *, float);
    void *mpMotion_set_own_data;
    void *mpMotion_move_own_data;
    void *mpMotion_hokan_own_data;
    void *mpLmq_now;
    unsigned char *mpMotion_data;
    unsigned char *mpJoint_kind;
    unsigned char *mpJoint_no;
    unsigned int *mpOfs;
    unsigned int *mpSeq;
    float mHokan_frame_max;
    float mHokan_frame;
    unsigned int mAttribute;
    unsigned int mSequence;
    unsigned int mSequence_old;
    unsigned int mSequence_mask;
    unsigned int mResult;
    unsigned int mFrame_no;
    unsigned short mFrame_no_max;
    unsigned char mMotion_no;
    unsigned char mMotion_no_old;
    unsigned char mJoint_num;
    signed char mJnt_fix_no;
    unsigned char mWep_jnt_no_top;
    signed char mMotion_type;
    unsigned char _pad3_8[8];
};

class classMOTION_SPLINE : public classMOTION_BASE {
public:
    float mKoshi_mat[4][4][4];
    unsigned long mUpper_jnt_flg;
    unsigned long mLower_jnt_flg;
    SPLINE_MOTION_WORK *mpSpline_motion_work;
    IK_INFO *mpIk_info;
    SPLINE_MOTION_WORK *mpCurrent_work;
    unsigned int mHermite_frame_no;
    float mHermite_frame_no_f;
    float mIk_foot_height;
    float mIk_foot_range_low;
    float mIk_foot_range_high;
    float mKoshi_height;
    unsigned char mMotion_work_num;
    unsigned char mIk_num;
    unsigned char mKoshi_no;
    signed char mUpper_start_no;
    signed char mMotion_work_no_tbl[4];
    unsigned char _pad4_4[4];

    void hermite(float * answer, unsigned int data_no, unsigned int attr);
    void hermite_frame_set(SPLINE_MOTION_WORK * pSmw, unsigned int frame)
    {
        mpCurrent_work = pSmw;
        mHermite_frame_no = frame;
        mHermite_frame_no_f = frame / 256.0f;
    }
    SPLINE_MOTION_WORK * work_get(unsigned int type)
    {
        int idx = mMotion_work_no_tbl[type];
        SPLINE_MOTION_WORK * p;
        if (idx < 0) {
            p = 0;
        } else {
            p = &mpSpline_motion_work[idx];
        }
        return p;
    }
};


class SLOPE_DATA {
public:
    float Value;
    float L_slope;
    float R_slope;
};

void classMOTION_SPLINE::hermite(float * answer, unsigned int data_no, unsigned int attr)
{
    int axis;
    int use_no;
    int n;
    int found_flg;
    unsigned short * pData;
    unsigned short * pKey_frame;
    SLOPE_DATA * pSd;
    float frame_no_f;
    unsigned int frame_no;
    int n_max;
    unsigned char jnt_kind;
    float ans;
    float start_frame;
    float end_frame;
    float v0;
    float v1;
    float d0;
    float d1;
    unsigned int prev_frame;
    unsigned int next_frame;
    float t;
    float _t2;
    float _T;
    float _T2;
    float _2t3_T3;
    float _3t2_T2;
    float _t3_T2;
    float _t2_T;

    pData = (unsigned short *)mpCurrent_work->pSlope[data_no];
    frame_no_f = mHermite_frame_no_f;
    frame_no = mHermite_frame_no;
    jnt_kind = mpCurrent_work->pJnt_kind[data_no];
    for (axis = 0; axis < 3; axis++) {
        n = *pData;
        pKey_frame = pData + 1;
        found_flg = 0;
        n_max = n - 1;
        pSd = (SLOPE_DATA *)(((unsigned int)(pKey_frame + n) + 3) & ~3);
        pData = (unsigned short *)(pSd + n);
        use_no = mpCurrent_work->Spline_no[data_no][axis];
        if (mpCurrent_work->Frame_no_max_f < frame_no_f) {
            start_frame = pKey_frame[n_max];
            v1 = pSd[0].Value;
            d1 = pSd[0].L_slope;
            v0 = pSd[n_max].Value;
            d0 = pSd[n_max].R_slope;
            end_frame = 1.0f + start_frame;
            if (jnt_kind & 1) {
                v1 += v0;
            }
            if (attr & 2) {
                v1 += mpCurrent_work->Move_last[axis];
            }
            mpCurrent_work->Spline_no[data_no][axis] = n_max;
        } else {
            do {
                prev_frame = pKey_frame[use_no] << 8;
                if (prev_frame == frame_no) {
                    ans = pSd[use_no].Value;
                    found_flg = 1;
                    break;
                }
                if (prev_frame < frame_no && frame_no < (next_frame = pKey_frame[use_no + 1] << 8)) {
                    start_frame = prev_frame >> 8;
                    end_frame = next_frame >> 8;
                    v0 = pSd[use_no].Value;
                    v1 = pSd[use_no + 1].Value;
                    d0 = pSd[use_no].R_slope;
                    d1 = pSd[use_no + 1].L_slope;
                    break;
                }
                if (attr & 1) {
                    if (--use_no < 0) {
                        use_no = n_max;
                    }
                } else {
                    if (++use_no > n_max) {
                        use_no = 0;
                    }
                }
            } while (n--);
        }
        mpCurrent_work->Spline_no[data_no][axis] = use_no;
        if (!found_flg) {
            t = frame_no_f - start_frame;
            _T = 1.0f / (end_frame - start_frame);
            _t2 = t * t;
            _T2 = _T * _T;
            _t3_T2 = _t2 * t * _T2;
            _t2_T = _t2 * _T;
            _2t3_T3 = 2.0f * _t3_T2 * _T;
            _3t2_T2 = 3.0f * _t2 * _T2;
            ans = v0 * (1.0f + (_2t3_T3 - _3t2_T2)) + v1 * (-_2t3_T3 + _3t2_T2)
                + d0 * (t + (_t3_T2 - _t2_T - _t2_T)) + d1 * (_t3_T2 - _t2_T);
        }
        if (jnt_kind & 2) {
            if (ans > 3.1415927f) {
                ans -= 6.2831855f * (float)(int)(ans / 6.2831855f);
                if (ans > 3.1415927f) {
                    ans -= 6.2831855f;
                }
            } else if (ans < -3.1415927f) {
                ans -= 6.2831855f * (float)(int)(ans / 6.2831855f);
                if (ans < -3.1415927f) {
                    ans += 6.2831855f;
                }
            }
        }
        answer[axis] = ans;
    }
}

#endif
