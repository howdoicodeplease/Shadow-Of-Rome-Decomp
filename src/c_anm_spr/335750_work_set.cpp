// Recovered from c_anm_spr.cpp: work_set at 0x335750, 504 bytes.
// classANM_SPR::work_set: tsq sequences start 4 bytes into the header

#ifndef RECOVERED_WORK_SET_CPP
#define RECOVERED_WORK_SET_CPP

// classANM_SPR::work_set (0x335750): starts an animation in the first free
// work slot. The animation comes from the sprite's own sequence table, or
// (attr bit 1) from tsq table attr >> 8. Returns the slot, or -1.

class ANM_HEADER;
class classTEX_HANDLE;

struct ANM_SEQUENCE {
    unsigned short mSpr_gp;
    unsigned char mTimer;
    unsigned char _pad_3[5];
};

struct TSQ_HEADER {
    unsigned short _pad_0;
    unsigned short mSeq_num;
    ANM_SEQUENCE mSeq[1];
};

class ANM_SUB_SEQ_INFO {
public:
    short m_sub_seq_num;
    unsigned short m_frame_top[32];
    unsigned short m_frame_num[32];
    unsigned char m_attribute[32];
};

class ANM_WORK {
public:
    unsigned char mBe_flag;
    unsigned char pad;
    unsigned short mRot_y;
    short mPos_x;
    short mPos_y;
    int mPos_z;
    unsigned int mAttr;
    short mCenter_x;
    short mCenter_y;
    int mPrio;
    unsigned int mRgba;
    int mScale_x;
    int mScale_y;
    unsigned short mSeq_num;
    unsigned char _pad2_2[2];
    int mUse_sub_seq;
    unsigned short mFrame_top;
    unsigned short mFrame_num;
    unsigned short mNow_frame;
    unsigned short mNow_spr_gp;
    int mTimer;
    ANM_SEQUENCE *pSeq;
};

class classANM_SPR {
public:
    ANM_HEADER *mpAnm_head;
    ANM_SEQUENCE *mpSequence;
    classTEX_HANDLE *mpAnm_tex_handle;
    TSQ_HEADER *(mpTsq_head[4]);
    unsigned int mPattern_num;
    unsigned int mSequence_num;
    unsigned int *(mpPattern_list[310]);
    unsigned int *mppPtn_list;
    ANM_SUB_SEQ_INFO mAnm_sub_seq_info;
    ANM_SUB_SEQ_INFO mTsq_sub_seq_info[4];
    unsigned char _pad1_2[2];
    ANM_WORK mAnm_work[32];

    int work_set(int, unsigned int, int, int, int, int, unsigned int, int, int);
};

int classANM_SPR::work_set(int sub_seq_no, unsigned int attr, int pos_x, int pos_y, int pos_z, int ot,
                           unsigned int rgba, int scale_x, int scale_y)
{
    int ret;
    int seq_no;
    int work_no;
    ANM_WORK *pAnm_w;

    ret = -1;
    for (work_no = 0; work_no < 32; work_no++) {
        if (!mAnm_work[work_no].mBe_flag) {
            pAnm_w = &mAnm_work[work_no];
            break;
        }
    }
    if (work_no < 32) {
        seq_no = -1;
        if (attr & 2) {
            seq_no = attr >> 8;
        }
        if (seq_no < 0) {
            if (mpSequence) {
                if (sub_seq_no < mAnm_sub_seq_info.m_sub_seq_num) {
                    ret = work_no;
                    pAnm_w->mBe_flag = 1;
                    pAnm_w->mFrame_top = mAnm_sub_seq_info.m_frame_top[sub_seq_no];
                    pAnm_w->mFrame_num = mAnm_sub_seq_info.m_frame_num[sub_seq_no];
                    pAnm_w->mNow_frame = pAnm_w->mFrame_top;
                    pAnm_w->mAttr = attr;
                    pAnm_w->pSeq = mpSequence + pAnm_w->mFrame_top;
                    pAnm_w->mSeq_num = mSequence_num;
                    pAnm_w->mNow_spr_gp = pAnm_w->pSeq->mSpr_gp;
                }
            } else {
                pAnm_w->mBe_flag = 1;
                ret = work_no;
                pAnm_w->mAttr = attr;
                pAnm_w->mNow_spr_gp = sub_seq_no;
            }
        } else if (seq_no < 4 && sub_seq_no < mTsq_sub_seq_info[seq_no].m_sub_seq_num && mpTsq_head[seq_no]) {
            ret = work_no;
            pAnm_w->mBe_flag = 1;
            pAnm_w->mFrame_top = mTsq_sub_seq_info[seq_no].m_frame_top[sub_seq_no];
            pAnm_w->mFrame_num = mTsq_sub_seq_info[seq_no].m_frame_num[sub_seq_no];
            pAnm_w->mNow_frame = pAnm_w->mFrame_top;
            pAnm_w->mAttr = attr;
            pAnm_w->pSeq = (ANM_SEQUENCE *)((char *)mpTsq_head[seq_no] + 4) + pAnm_w->mFrame_top;
            pAnm_w->mSeq_num = mpTsq_head[seq_no]->mSeq_num;
            pAnm_w->mNow_spr_gp = pAnm_w->pSeq->mSpr_gp;
        }
        if (ret >= 0) {
            if (pAnm_w->mAttr & 1) {
                pAnm_w->mTimer = 0;
            } else {
                pAnm_w->mTimer = pAnm_w->pSeq->mTimer;
            }
            pAnm_w->mPos_x = pos_x;
            pAnm_w->mPos_y = pos_y;
            pAnm_w->mPos_z = pos_z;
            pAnm_w->mPrio = ot;
            pAnm_w->mRgba = rgba;
            pAnm_w->mScale_x = scale_x;
            pAnm_w->mScale_y = scale_y;
        }
    }
    return ret;
}

#endif
