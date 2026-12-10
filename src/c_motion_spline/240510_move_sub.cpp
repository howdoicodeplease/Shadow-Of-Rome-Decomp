// Recovered from c_motion_spline.cpp: move_sub at 0x240510, 3400 bytes.
// classMOTION_SPLINE::move_sub; switch (jnt_info - 3), block-scoped pLmat, jnt_no_next temp

// classMOTION_SPLINE::move_sub at 0x240510, 3400 bytes (c_motion_spline.cpp).

#ifndef RECOVERED_MOVE_SUB_CPP
#define RECOVERED_MOVE_SUB_CPP

#include "include/vu0.h"

class classMDR_MAN;
class SLOPE_ADJ_WORK;
class FALL_DOWN_WORK;

class IK_WORK {
public:
    float Upvec[4];
    float Pos[4];
    float Rot_end[4];
    float Rot_end_p1[4];
    unsigned char Pos_work[160];
    unsigned int Attr;
    unsigned int padding[7];
};

class IK_INFO {
public:
    unsigned char _pad_0[104];
    unsigned char Jnt_no_base;
    unsigned char _pad_69[7];
};

class _JNT_WK {
public:
    float L_m[3][4];
    float Pos_x;
    float Pos_y;
    float Pos_z;
    float Pos_w;
    float Inv_mat[4][4];
    float Hokan_mat[4][4];
    short Dir_x;
    short Dir_y;
    short Dir_z;
    short Dir_w;
    float Rot_z;
    unsigned char _pad1_4[4];
    float ((*pOya_mat)[4])[4];
    unsigned char Be_flg;
    unsigned char nOya;
    unsigned short Attr;
    unsigned char _pad2_8[8];
};

class classMODEL {
public:
    unsigned char _pad_0[0x68];
    unsigned short mParts_num;
    unsigned short mJnt_num;
    unsigned char *mpJnt_parent;
    unsigned char *mpJnt_info;
    float (*mpJnt_offset)[4];
    void *mpMod;
    void *mpParts;
    _JNT_WK *mpJnt;
    unsigned char _pad_84[0x100 - 0x84];
    float mScale[4];
};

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

    unsigned int move_sub(SPLINE_MOTION_WORK * pSmw, sceVu0FMATRIX * pLmat_top, float * oya_pos);
    IK_WORK * ik_work_get(SPLINE_MOTION_WORK * pSmw, int jnt_no)
    {
        int k;
        for (k = 0; k < mIk_num; k++) {
            if (jnt_no == mpIk_info[k].Jnt_no_base) {
                return &pSmw->pIk_work[k];
            }
        }
        return 0;
    }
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


extern "C" void hermite(classMOTION_SPLINE *, float *, unsigned int, unsigned int);
extern "C" unsigned int seq_out(classMOTION_SPLINE *, unsigned int, unsigned int *, unsigned int *, unsigned int *, unsigned char);
extern "C" void sceVu0AddVector(float *, float *, float *);
extern "C" void sceVu0SubVector(float *, float *, float *);
extern "C" void sceVu0ScaleVector(float *, float *, float);
extern "C" void sceVu0Normalize(float *, float *);
extern "C" void sceVu0UnitMatrix(sceVu0FMATRIX);
extern "C" void Vu0_make_matrix_XYZF(sceVu0FMATRIX, float *);

static inline void vec_set(float * v, float x, float y, float z, float w)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

unsigned int classMOTION_SPLINE::move_sub(SPLINE_MOTION_WORK * pSmw, sceVu0FMATRIX * pLmat_top, float * oya_pos)
{
    int i;
    _JNT_WK * pJnt;
    classMODEL * pModel_base;
    signed char jnt_no_next;
    signed char jnt_no_base;
    unsigned char jnt_info;
    classMODEL * pModel;
    unsigned int attr;
    unsigned int result;
    unsigned int frame_no;
    unsigned int hermite_attr;
    sceVu0FVECTOR pos_new;
    sceVu0FVECTOR pos_old;
    float scale[3];
    signed char jnt_no;
    unsigned char jnt_kind;
    int frame_add;
    unsigned int frame_no_max;
    unsigned int frame_no_max_100;
    unsigned int frame_no_old;
    unsigned int * pSeq[3];
    unsigned int sequence;
    unsigned short frame_no_seq_old;
    unsigned short frame_no_seq_max;
    int seq_no;

    if (!pSmw->pMotion) {
        return 16;
    }
    pModel = mpModel;
    attr = pSmw->Attr;
    hermite_attr = 0;
    result = pSmw->Result;
    frame_no = pSmw->Frame_no;
    hermite_frame_set(pSmw, frame_no);
    if (attr & 0x80) {
        hermite_attr |= 1;
    }
    if (pSmw->Null_trans_no >= 0) {
        hermite(this, pos_new, pSmw->Null_trans_no, hermite_attr);
        if (attr & 0x20000) {
            attr &= ~0x20000;
            sceVu0CopyVector(oya_pos, pos_new);
            vec_set(pSmw->Move_sub, 0.0f, 0.0f, 0.0f, 0.0f);
        } else {
            sceVu0CopyVector(pos_old, pSmw->Move_value);
            sceVu0CopyVector(pSmw->Move_value, pos_new);
            pSmw->Move_value[3] = 0.0f;
            if (attr & 0x80) {
                if (result == 8) {
                    sceVu0AddVector(pos_old, pos_old, pSmw->Move_last);
                }
            } else {
                if (result == 4) {
                    sceVu0AddVector(pos_new, pos_new, pSmw->Move_last);
                }
            }
            sceVu0SubVector(pSmw->Move_sub, pos_new, pos_old);
            *(int *)&pSmw->Move_sub[3] = 0;
            if (!(mCommon_attr & 0x80000000)) {
                pSmw->Move_sub[0] *= pModel->mScale[0];
                pSmw->Move_sub[1] *= pModel->mScale[1];
                pSmw->Move_sub[2] *= pModel->mScale[2];
                sceVu0AddVector(pos_new, pSmw->Move_sub, pos_old);
            }
        }
    }
    for (i = 0; i < pSmw->Joint_num; i++) {
        jnt_no = pSmw->pJnt_no[i];
        jnt_kind = pSmw->pJnt_kind[i];
        if (jnt_kind & 1) continue;
        jnt_no_base = jnt_no;
        if (jnt_no_base >= pModel->mJnt_num) continue;
        if (jnt_kind & 8) {
            pModel_base = mpWep_model;
            if (!pModel_base) continue;
            jnt_info = pModel_base->mpJnt_info[jnt_no_base];
            pJnt = &pModel_base->mpJnt[jnt_no_base];
            jnt_no = mWep_jnt_no_top + jnt_no_base;
        } else {
            pModel_base = pModel;
            jnt_info = pModel->mpJnt_info[jnt_no_base];
            pJnt = &pModel->mpJnt[jnt_no_base];
        }
        if (pJnt->Attr & 0x10) continue;
        if (attr & 5) {
            if (attr & 4) {
                if (!(pJnt->Attr & 4)) continue;
            } else {
                if (!(pJnt->Attr & 2)) continue;
            }
        }
        if (jnt_kind & 2) {
            sceVu0FMATRIX * pLmat;
            hermite(this, (float *)&pJnt->Dir_x, i, hermite_attr);
            if (jnt_info == 7) {
                sceVu0AddVector((float *)&pJnt->Dir_x, (float *)&pJnt->Dir_x,
                                (float *)&pModel_base->mpJnt[pModel_base->mpJnt_parent[jnt_no_base]].Dir_x);
            }
            pLmat = pLmat_top + jnt_no;
            Vu0_make_matrix_XYZF(*pLmat, (float *)&pJnt->Dir_x);
            (*pLmat)[3][0] = pModel_base->mpJnt_offset[jnt_no_base][0];
            (*pLmat)[3][1] = pModel_base->mpJnt_offset[jnt_no_base][1];
            (*pLmat)[3][2] = pModel_base->mpJnt_offset[jnt_no_base][2];
            (*pLmat)[3][3] = 1.0f;
        } else if (jnt_kind & 0x10) {
            IK_WORK * pIk_work;
            pIk_work = ik_work_get(pSmw, jnt_no);
            if (!pIk_work) {
                do {
                    i++;
                } while (pModel->mpJnt_info[(signed char)pSmw->pJnt_no[i]] == 1 && i < pSmw->Joint_num);
                continue;
            }
            hermite(this, pIk_work->Upvec, i++, hermite_attr);
            // Retail subtracts with addiu, so the source switches on jnt_info - 3
            // (a plain switch on jnt_info makes MWCC emit addi).
            switch (jnt_info - 3) {
            case 0:
            case 1:
            case 14:
            case 15:
                hermite(this, pIk_work->Rot_end_p1, i++, hermite_attr);
                hermite(this, pIk_work->Pos, i++, hermite_attr | 2);
                sceVu0SubVector(pIk_work->Pos, pIk_work->Pos, pSmw->Move_value);
                hermite(this, pIk_work->Rot_end, i, hermite_attr);
                pIk_work->Attr |= 1;
                pModel->mpJnt[jnt_no + 1].Attr |= 8;
                pModel->mpJnt[jnt_no + 2].Attr |= 8;
                pModel->mpJnt[jnt_no + 3].Attr |= 8;
                break;
            case 2:
            case 3:
                jnt_no_next = pSmw->pJnt_no[i];
                if (jnt_no_next == jnt_no) {
                    hermite(this, pIk_work->Rot_end_p1, i++, hermite_attr);
                } else {
                    pIk_work->Rot_end_p1[0] = 0.0f;
                    pIk_work->Rot_end_p1[1] = 0.0f;
                    pIk_work->Rot_end_p1[2] = 0.0f;
                    pIk_work->Rot_end_p1[3] = 1.0f;
                }
                hermite(this, pIk_work->Rot_end, i++, hermite_attr);
                hermite(this, pIk_work->Pos, i, hermite_attr);
                pIk_work->Attr |= 1;
                pModel->mpJnt[jnt_no + 1].Attr |= 8;
                pModel->mpJnt[jnt_no + 2].Attr |= 8;
                break;
            case 10:
            case 11:
                jnt_no_next = pSmw->pJnt_no[i];
                if (jnt_no_next == jnt_no) {
                    hermite(this, pIk_work->Rot_end_p1, i++, hermite_attr);
                } else {
                    pIk_work->Rot_end_p1[0] = 0.0f;
                    pIk_work->Rot_end_p1[1] = 0.0f;
                    pIk_work->Rot_end_p1[2] = 0.0f;
                    pIk_work->Rot_end_p1[3] = 1.0f;
                }
                hermite(this, pIk_work->Rot_end, i++, hermite_attr);
                hermite(this, pIk_work->Pos, i, hermite_attr);
                pIk_work->Attr |= 1;
                pModel->mpJnt[jnt_no + 1].Attr |= 8;
                pModel->mpJnt[jnt_no + 2].Attr |= 8;
                pModel->mpJnt[jnt_no + 3].Attr |= 8;
                break;
            case 6:
            case 7:
            case 12:
            case 13:
                hermite(this, pIk_work->Rot_end, i++, hermite_attr);
                hermite(this, pIk_work->Pos, i, hermite_attr | 2);
                sceVu0SubVector(pIk_work->Pos, pIk_work->Pos, pSmw->Move_value);
                pIk_work->Attr |= 1;
                pModel->mpJnt[jnt_no + 1].Attr |= 8;
                pModel->mpJnt[jnt_no + 2].Attr |= 8;
                break;
            case 8:
            case 9:
                hermite(this, pIk_work->Pos, i, hermite_attr | 2);
                sceVu0SubVector(pIk_work->Pos, pIk_work->Pos, pSmw->Move_value);
                pIk_work->Attr |= 1;
                pModel->mpJnt[jnt_no + 1].Attr |= 8;
                pModel->mpJnt[jnt_no + 2].Attr |= 8;
                break;
            }
        } else if (jnt_kind & 4) {
            sceVu0FMATRIX * pLmat;
            pLmat = pLmat_top + jnt_no;
            if (!(pJnt->Attr & 8)) {
                sceVu0UnitMatrix(*pLmat);
            }
            hermite(this, (*pLmat)[3], i, hermite_attr);
            if (jnt_no == mKoshi_no) {
                (*pLmat)[3][1] += mKoshi_height;
            }
            (*pLmat)[3][3] = 1.0f;
        } else if (jnt_kind & 0x20) {
            sceVu0FMATRIX * pLmat;
            hermite(this, scale, i, hermite_attr);
            pLmat = pLmat_top + jnt_no;
            if (!(pJnt->Attr & 8)) {
                sceVu0UnitMatrix(*pLmat);
                (*pLmat)[3][0] = pModel_base->mpJnt_offset[jnt_no][0];
                (*pLmat)[3][1] = pModel_base->mpJnt_offset[jnt_no][1];
                (*pLmat)[3][2] = pModel_base->mpJnt_offset[jnt_no][2];
                (*pLmat)[3][3] = 1.0f;
            }
            sceVu0Normalize((*pLmat)[0], (*pLmat)[0]);
            sceVu0Normalize((*pLmat)[1], (*pLmat)[1]);
            sceVu0Normalize((*pLmat)[2], (*pLmat)[2]);
            sceVu0ScaleVector((*pLmat)[0], (*pLmat)[0], scale[0]);
            sceVu0ScaleVector((*pLmat)[1], (*pLmat)[1], scale[1]);
            sceVu0ScaleVector((*pLmat)[2], (*pLmat)[2], scale[2]);
        }
        pJnt->Attr |= 8;
    }
    if (mpMotion_move_own) {
        mpMotion_move_own((float (*)[4][4])pLmat_top, mpMotion_move_own_data);
    }
    frame_no_max = pSmw->Frame_no_max;
    frame_add = pSmw->Frame_add;
    frame_no_old = frame_no;
    result = 0;
    frame_no_max_100 = frame_no_max + 256;
    if (attr & 0x80) {
        if (frame_no < pSmw->Frame_no_start + frame_add) {
            result = 8;
            frame_no += frame_no_max_100 - pSmw->Frame_no_start;
            frame_no -= frame_add;
        } else {
            frame_no -= frame_add;
            if (frame_no < pSmw->Frame_no_start + frame_add) {
                result = 2;
            }
        }
        if (result && (attr & 0x40000)) {
            pSmw->Frame_add = 0;
            frame_no = pSmw->Frame_no_start;
        }
        if (!frame_no && (attr & 0x40000)) {
            result = 1;
        }
    } else {
        frame_no += frame_add;
        if (frame_no >= frame_no_max_100) {
            result = 4;
            frame_no -= frame_no_max_100 - pSmw->Frame_no_start;
        } else if (frame_no > frame_no_max - frame_add) {
            result = 1;
        }
        if (result && (attr & 0x40000)) {
            pSmw->Frame_add = 0;
            frame_no = frame_no_max;
        }
        if (frame_no == frame_no_max && (attr & 0x40000)) {
            result = 1;
        }
    }
    frame_no_seq_old = pSmw->Frame_no_seq;
    pSmw->Frame_no_seq = frame_no >> 8;
    pSmw->Sequence_old = pSmw->Sequence;
    pSeq[0] = pSmw->pSequence[0];
    pSeq[1] = pSmw->pSequence[1];
    pSeq[2] = pSmw->pSequence[2];
    if (pSmw->Frame_no_seq == frame_no_seq_old) {
        sequence = seq_out(this, pSmw->Frame_no_seq, pSeq[0], pSeq[1], pSeq[2], pSmw->Play_motion_set);
        if (frame_add) {
            sequence &= ~mSequence_mask;
        }
    } else {
        frame_no_seq_max = frame_no_max >> 8;
        if (attr & 0x80) {
            seq_no = frame_no_seq_old - 1;
            if (seq_no < 0) {
                seq_no = frame_no_seq_max;
            }
            if (frame_no_old < frame_no) {
                frame_add = ((frame_no_old + frame_no_max_100) >> 8) - (frame_no >> 8);
            } else {
                frame_add = (frame_no_old >> 8) - (frame_no >> 8);
            }
            do {
                sequence = seq_out(this, seq_no, pSeq[0], pSeq[1], pSeq[2], pSmw->Play_motion_set);
                if (--seq_no < 0) {
                    seq_no = frame_no_seq_max;
                }
            } while (--frame_add);
        } else {
            seq_no = frame_no_seq_old + 1;
            if (seq_no > frame_no_seq_max) {
                seq_no = 0;
            }
            if (frame_no < frame_no_old) {
                frame_add = ((frame_no + frame_no_max_100) >> 8) - (frame_no_old >> 8);
            } else {
                frame_add = (frame_no >> 8) - (frame_no_old >> 8);
            }
            do {
                sequence = seq_out(this, seq_no, pSeq[0], pSeq[1], pSeq[2], pSmw->Play_motion_set);
                if (++seq_no > frame_no_seq_max) {
                    seq_no = 0;
                }
            } while (--frame_add);
        }
    }
    pSmw->Frame_no = frame_no;
    pSmw->Sequence = sequence;
    return result;
}

#endif
