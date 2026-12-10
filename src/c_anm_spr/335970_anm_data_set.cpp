// Recovered from c_anm_spr.cpp: anm_data_set at 0x335970, 336 bytes.
// Fable clean C

// classANM_SPR::anm_data_set at 0x335970, 336 bytes.

#ifndef RECOVERED_ANM_DATA_SET_CPP
#define RECOVERED_ANM_DATA_SET_CPP

struct ANM_HEADER {
    unsigned char _pad_0[4];
    unsigned short mPattern_num;    // +0x4
    unsigned short mSequence_num;   // +0x6
};

class classTEX_HANDLE;

struct ANM_SEQUENCE {
    unsigned short mSpr_gp;
    unsigned char mTimer;
    unsigned char mAttr;
    unsigned char _pad_4[4];
};

struct TSQ_HEADER;

class ANM_SUB_SEQ_INFO {
public:
    short m_sub_seq_num;
    unsigned short m_frame_top[32];
    unsigned short m_frame_num[32];
    unsigned char m_attribute[32];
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

    int anm_data_set(void *pPtn);
};

int classANM_SPR::anm_data_set(void *pPtn)
{
    int ret;
    int i;
    ANM_SEQUENCE *pAs;
    int frame_old;
    int cnt;

    ret = 0;
    if (pPtn) {
        mpAnm_head = (ANM_HEADER *)pPtn;
        mSequence_num = mpAnm_head->mSequence_num;
        (ANM_HEADER *)pPtn += 1;
        if (mSequence_num)
            mpSequence = (ANM_SEQUENCE *)pPtn;
        (ANM_SEQUENCE *)pPtn += mSequence_num;
        mPattern_num = mpAnm_head->mPattern_num;
        if (mPattern_num > 310)
            mPattern_num = 310;
        for (i = 0; i < mPattern_num; i++) {
            mpPattern_list[i] = (unsigned int *)pPtn;
            (unsigned int *)pPtn += 1;
            (unsigned char *)pPtn += *mpPattern_list[i] * 20;
        }
        if (mSequence_num) {
            pAs = mpSequence;
            frame_old = 0;
            cnt = 0;
            mAnm_sub_seq_info.m_sub_seq_num = 0;
            for (i = 0; i < mSequence_num; i++, pAs++) {
                if (((pAs->mAttr >> 4) & 0xf) || i == mSequence_num - 1) {
                    mAnm_sub_seq_info.m_frame_top[cnt] = frame_old;
                    mAnm_sub_seq_info.m_frame_num[cnt] = i - frame_old + 1;
                    frame_old = i + 1;
                    mAnm_sub_seq_info.m_attribute[cnt] = pAs->mAttr;
                    cnt++;
                }
            }
            mAnm_sub_seq_info.m_sub_seq_num = cnt;
        }
        ret = 1;
    }
    return ret;
}

#endif
