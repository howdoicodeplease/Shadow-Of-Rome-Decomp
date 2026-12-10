// Recovered from c_motion_spline.cpp: set at 0x241b30, 3224 bytes.
// classMOTION_SPLINE::set; hermite_frame_set inline, dead pDat advance keeps TRCK branch

// classMOTION_SPLINE::set at 0x241b30, 3224 bytes (c_motion_spline.cpp).

#ifndef RECOVERED_SET_CPP
#define RECOVERED_SET_CPP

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

    unsigned int set(unsigned int data, unsigned int attr);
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

extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));
extern sceVu0FMATRIX * DAT_004b0d70 __attribute__((section(".sdata")));
#define MOT_MAT_TBL (&DAT_004b0d70)
extern char DAT_0049f9e0[];
extern signed char DAT_004ea10b;

extern "C" void * info_get_mot(classMDR_MAN *, unsigned char);
extern "C" void FUN_00126f60(char *);
extern "C" unsigned int seq_out(classMOTION_SPLINE *, unsigned int, unsigned int *, unsigned int *, unsigned int *, unsigned char);
extern "C" void hermite(classMOTION_SPLINE *, float *, unsigned int, unsigned int);

unsigned int classMOTION_SPLINE::set(unsigned int data, unsigned int attr)
{
    SPLINE_MOTION_WORK * pSmw;
    classMODEL * pModel;
    _JNT_WK * pJnt;
    unsigned char * pMot[3];
    unsigned char * pKind[3];
    unsigned char * pNo[3];
    unsigned int * pOfs[3];
    unsigned int * pSeq[3];
    unsigned char mot_no;
    unsigned char hokan_frame;
    unsigned short start_frame;
    unsigned short end_frame;
    unsigned int mot_ofs[3];
    unsigned char jnt_num[3];
    unsigned char jnt_num_max;
    signed char null_trans_no;
    unsigned char track_no;
    int i;
    int j;
    int k;
    unsigned int * pLmq[3];
    unsigned char Lmq_id[3];
    int sel_no;
    int max_no;
    MOTION_SE_SEQUENCE_TBL * pSe_tbl[3];
    MOTION_TRACK_TBL * pTrack_tbl[3];
    unsigned int wkno;
    unsigned char * pDat;
    MOTION_TRACK * ptrack;
    int move_flag;
    unsigned int type;

    pModel = mpModel;
    mot_no = data & 0xff;
    hokan_frame = (data >> 8) & 0xff;
    start_frame = (data >> 16) & 0xfff;
    track_no = (data >> 28) & 0xf;
    pSmw = work_get(attr & 3);
    if (!pSmw) {
        return 0;
    }
    if (pSmw->Motion_set_id_old != pSmw->Motion_set_id) {
        pSmw->Motion_set_id_old = pSmw->Motion_set_id;
        pSmw->pLmq = info_get_mot(&DAT_004b1bf8, pSmw->Motion_set_id);
    }
    if (pSmw->Motion_set_id2_old != pSmw->Motion_set_id2) {
        pSmw->Motion_set_id2_old = pSmw->Motion_set_id2;
        pSmw->pLmq2 = info_get_mot(&DAT_004b1bf8, pSmw->Motion_set_id2);
    }
    pLmq[0] = (unsigned int *)mpLmq;
    Lmq_id[0] = mMotion_set_id;
    pLmq[1] = (unsigned int *)pSmw->pLmq;
    Lmq_id[1] = pSmw->Motion_set_id;
    pLmq[2] = (unsigned int *)pSmw->pLmq2;
    Lmq_id[2] = pSmw->Motion_set_id2;
    sel_no = -1;
    for (i = 0; i < 3; i++) {
        pMot[i] = 0;
        if (pLmq[i] && mot_no < pLmq[i][0]) {
            if ((mot_ofs[i] = pLmq[i][mot_no + 1])) {
                sel_no = i;
                pMot[i] = (unsigned char *)pLmq[i] + mot_ofs[i];
            }
        }
    }
    if (sel_no < 0) {
        pSmw->pMotion = 0;
        return 0;
    }
    if ((attr & 0x10) && pSmw->Motion_no == mot_no && pSmw->pMotion == pMot[sel_no]
        && (attr & 0x80) == (pSmw->Attr & 0x80)) {
        return 0;
    }
    max_no = 0;
    jnt_num_max = 0;
    end_frame = *(unsigned short *)pMot[sel_no] - 1;
    for (i = 0; i < 3; i++) {
        if (pMot[i]) {
            jnt_num[i] = pMot[i][2];
            pKind[i] = pMot[i] + 3;
            pNo[i] = pKind[i] + jnt_num[i];
            pOfs[i] = (unsigned int *)((jnt_num[i] + (unsigned int)pNo[i] + 3) & ~3);
            pSeq[i] = (unsigned int *)(pMot[i] + *pOfs[i]);
            pDat = (unsigned char *)(&pSeq[i][end_frame] + 1);
            pSe_tbl[i] = (MOTION_SE_SEQUENCE_TBL *)pDat;
            if (pSe_tbl[i]->magic == 0x44534553) {
                pDat += (pSe_tbl[i]->tbl_num - 1) * sizeof(MOTION_SE_SEQUENCE) + sizeof(MOTION_SE_SEQUENCE_TBL);
            } else {
                pSe_tbl[i] = 0;
            }
            pTrack_tbl[i] = (MOTION_TRACK_TBL *)pDat;
            if (pTrack_tbl[i]->magic == 0x4b435254) {
                pDat += (pTrack_tbl[i]->track_num - 1) * sizeof(MOTION_TRACK) + sizeof(MOTION_TRACK_TBL);
            } else {
                pTrack_tbl[i] = 0;
            }
            pOfs[i]++;
            if (jnt_num[i] >= jnt_num_max) {
                jnt_num_max = jnt_num[i];
                max_no = i;
            }
        } else {
            jnt_num[i] = 0;
            pKind[i] = 0;
            pNo[i] = 0;
            pOfs[i] = 0;
            pSeq[i] = 0;
            pTrack_tbl[i] = 0;
            pSe_tbl[i] = 0;
        }
    }
    pSmw->Play_motion_set = 0;
    null_trans_no = -1;
    for (i = 0; i < jnt_num_max; i++) {
        pSmw->pSlope[i] = 0;
        for (j = 2; j >= 0; j--) {
            if (pMot[j]) {
                pSmw->Play_motion_set |= 1 << j;
                if (j != max_no) {
                    for (k = 0; k < jnt_num[j]; k++) {
                        if (pKind[max_no][i] == pKind[j][k] && pNo[max_no][i] == pNo[j][k]) {
                            pSmw->pSlope[i] = pMot[j] + pOfs[j][k];
                            break;
                        }
                    }
                    if (pSmw->pSlope[i]) {
                        break;
                    }
                } else {
                    pSmw->pSlope[i] = pMot[max_no] + pOfs[max_no][i];
                    break;
                }
            }
        }
        pSmw->Spline_no[i][2] = 0;
        pSmw->Spline_no[i][1] = 0;
        pSmw->Spline_no[i][0] = 0;
        if ((pKind[max_no][i] & 1) && (pKind[max_no][i] & 4)) {
            null_trans_no = i;
        }
    }
    for (i = 0; i < pModel->mParts_num; i++) {
        pJnt = &pModel->mpParts[i];
        pJnt->mFlag &= 0xfff7;
    }
    if (mCommon_attr & 1) {
        hokan_frame = 0;
        mCommon_attr &= ~1;
    }
    if (!(attr & 0x20)) {
        if (hokan_frame && !(attr & 2)) {
            pSmw->Hokan_frame_max = hokan_frame;
            pSmw->Hokan_frame = hokan_frame - 1;
            if (attr & 0x100) {
                sceVu0CopyVector(pSmw->Move_hokan, pSmw->Move_sub);
            }
            for (i = 0; i < pModel->mParts_num; i++) {
                pJnt = &pModel->mpParts[i];
                if (attr & 5) {
                    if (attr & 4) {
                        if (!(pJnt->mFlag & 4)) continue;
                    } else {
                        if (!(pJnt->mFlag & 2)) continue;
                    }
                }
                Vu0CopyMatrixMoveW(pJnt->mLmat, pJnt->mMat);
            }
            if (mpWep_model) {
                for (i = 0; i < mpWep_model->mParts_num; i++) {
                    pJnt = &mpWep_model->mpParts[i];
                    if (attr & 5) {
                        if (attr & 4) {
                            if (!(pJnt->mFlag & 4)) continue;
                        } else {
                            if (!(pJnt->mFlag & 2)) continue;
                        }
                    }
                    Vu0CopyMatrixMoveW(pJnt->mLmat, pJnt->mMat);
                }
            }
        } else {
            pSmw->Hokan_frame_max = 0;
            pSmw->Hokan_frame = 0;
        }
    }
    pSmw->pMotion_track_tbl = pTrack_tbl[sel_no];
    pSmw->Track_no = track_no;
    if (pSmw->pMotion_track_tbl) {
        if (track_no >= pSmw->pMotion_track_tbl->track_num) {
            track_no = 0;
            FUN_00126f60(DAT_0049f9e0);
        }
        ptrack = &pSmw->pMotion_track_tbl->track[track_no];
        end_frame = ptrack->start + ptrack->length - 1;
        pSmw->Frame_no_start = ptrack->start << 8;
        if (start_frame == 0xfff) {
            start_frame = end_frame;
        } else {
            start_frame += ptrack->start;
        }
    } else {
        pSmw->Frame_no_start = 0;
        if (start_frame == 0xfff) {
            start_frame = end_frame;
        }
    }
    pSmw->Attr = attr | 8;
    pSmw->pMotion = pMot[sel_no];
    pSmw->pJnt_kind = pKind[max_no];
    pSmw->pJnt_no = pNo[max_no];
    pSmw->pMotion_se_tbl = pSe_tbl[sel_no];
    pSmw->pSequence[0] = pSeq[0];
    pSmw->pSequence[1] = pSeq[1];
    pSmw->pSequence[2] = pSeq[2];
    pSmw->Null_trans_no = null_trans_no;
    pSmw->Motion_no = mot_no;
    pSmw->Joint_num = jnt_num_max;
    pSmw->Frame_no = start_frame << 8;
    pSmw->Frame_no_max = end_frame << 8;
    if (pSmw->Frame_no > pSmw->Frame_no_max) {
        pSmw->Frame_no = pSmw->Frame_no_max;
    }
    pSmw->Frame_add = 256;
    pSmw->Frame_no_max_f = end_frame;
    pSmw->Frame_no_seq = start_frame;
    pSmw->Sequence = seq_out(this, pSmw->Frame_no_seq, pSeq[0], pSeq[1], pSeq[2], pSmw->Play_motion_set);
    pSmw->Sequence_old = 0;
    if (!(attr & 0x4000)) {
        pSmw->Result = 0;
    }
    if (attr & 0x10000) {
        pSmw->Attr |= 0x20000;
    }
    if (null_trans_no >= 0) {
        hermite_frame_set(pSmw, pSmw->Frame_no_max);
        hermite(this, pSmw->Move_last, null_trans_no, 0);
        if (attr & 0x800) {
            move_flag = 0;
        } else if (attr & 0x1000) {
            move_flag = 1;
        } else if (!start_frame || (attr & 0x2000)) {
            move_flag = 2;
        } else {
            move_flag = 0;
        }
        switch (move_flag) {
        case 0:
            hermite_frame_set(pSmw, pSmw->Frame_no);
            hermite(this, pSmw->Move_value, null_trans_no, 0);
            break;
        case 1:
            if (pSmw->Frame_no < pSmw->Frame_add) {
                wkno = pSmw->Frame_no_max + 256 - pSmw->Frame_add;
                pSmw->Result = 4;
            } else {
                wkno = pSmw->Frame_no - pSmw->Frame_add;
            }
            hermite_frame_set(pSmw, wkno);
            hermite(this, pSmw->Move_value, null_trans_no, 0);
            break;
        case 2:
            pSmw->Move_value[0] = 0;
            pSmw->Move_value[1] = 0;
            pSmw->Move_value[2] = 0;
            pSmw->Move_value[3] = 0;
            break;
        }
    }
    if (mpMotion_set_own) {
        mpMotion_set_own(MOT_MAT_TBL[(pSmw->Attr & 2) >> 1], mpMotion_set_own_data);
    }
    type = 0;
    if (pSmw == work_get(type)) {
        mResult = pSmw->Result;
        mMotion_no_old = mMotion_no;
        mMotion_no = pSmw->Motion_no;
        mFrame_no = pSmw->Frame_no >> 8;
        mFrame_no_max = pSmw->Frame_no_max >> 8;
        mSequence = pSmw->Sequence;
        mSequence_old = pSmw->Sequence_old;
        mpSeq = pSmw->pSequence[0];
        mHokan_frame = pSmw->Hokan_frame;
        mHokan_frame_max = pSmw->Hokan_frame_max;
        mAttribute = pSmw->Attr;
    }
    mCommon_attr &= ~8;
    if (DAT_004ea10b) {
        mCommon_attr |= 8;
    }
    return 1;
}

#endif
