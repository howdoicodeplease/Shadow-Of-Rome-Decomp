// Recovered from c_mess_seq.cpp: seq_move at 0x308990, 316 bytes.
// Fable clean C

#ifndef RECOVERED_SEQ_MOVE_CPP
#define RECOVERED_SEQ_MOVE_CPP

struct MESS_SEQ_PARAM {
    unsigned short mCnt;           // +0x0
    short mMess_id;                // +0x2
    unsigned char mFlag;           // +0x4
    unsigned char _pad_5;
};

struct MESS_SEQ_HEAD {
    int m0;
    int mNum;                      // +0x4
    int m8;
    int mOfs;                      // +0xc
};

class classMESS_SEQ {
public:
    MESS_SEQ_HEAD *mpHead[4];      // +0x0
    int mMess_seq_old;             // +0x10
    int mMess_cnt;                 // +0x14
    int seq_move(int seq_id, unsigned short mess_seq_eve_cnt, unsigned char caption_flag);
};

static inline short seq_search(MESS_SEQ_PARAM *pParam, short num, int cnt)
{
    MESS_SEQ_PARAM *p;
    short i;
    for (i = 0, p = pParam; i < num; i++, p++) {
        if (!(p->mCnt < cnt))
            return i;
    }
    return -1;
}

int classMESS_SEQ::seq_move(int seq_id, unsigned short mess_seq_eve_cnt, unsigned char caption_flag)
{
    MESS_SEQ_HEAD *pHead;
    MESS_SEQ_PARAM *pParam;
    int ret;

    ret = -1;
    if (mMess_seq_old > mess_seq_eve_cnt)
        mMess_seq_old = mess_seq_eve_cnt;
    if (seq_id <= 3 && (pHead = mpHead[seq_id]) != 0 && pHead->mNum > 0) {
        pParam = (MESS_SEQ_PARAM *)((char *)pHead + pHead->mOfs);
        if (pParam[pHead->mNum - 1].mCnt < mess_seq_eve_cnt)
            goto over;
        mMess_cnt = seq_search(pParam, pHead->mNum, mess_seq_eve_cnt);
        if (mMess_cnt >= 0) {
            pParam = &pParam[mMess_cnt];
            if (pParam->mCnt >= mMess_seq_old && pParam->mCnt <= mess_seq_eve_cnt) {
                if (caption_flag == 1 || (pParam->mFlag & 1))
                    ret = pParam->mMess_id;
            }
        }
    }
    goto end;
over:
    ret = -2;
end:
    mMess_seq_old = mess_seq_eve_cnt;
    return ret;
}

#endif
