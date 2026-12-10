// Recovered from c_anm_spr.cpp: work_move at 0x335580, 460 bytes.
// group2: classANM_SPR::work_move (loop-end branch first)

// classANM_SPR::work_move at 0x335580, 460 bytes.

#ifndef RECOVERED_WORK_MOVE_CPP
#define RECOVERED_WORK_MOVE_CPP

struct ANM_PTN {
    unsigned short mSpr_no;             // +0x0
    unsigned char mTime;                // +0x2
    unsigned char mAttr;                // +0x3
    unsigned char pad4[4];
};

struct ANM_WORK {
    unsigned char mBe_flag;
    char pad1[3];
    short m4;
    short m6;
    int m8;
    unsigned int mc;
    char pad10[0x2c - 0x10];
    unsigned short mLoop_top;           // +0x2c
    unsigned short mLoop_num;           // +0x2e
    unsigned short mPtn_no;             // +0x30
    unsigned short m32;                 // +0x32
    int mTimer;                         // +0x34
    ANM_PTN *mpPtn;                     // +0x38
};

class classANM_SPR {
public:
    char pad0[0x82c];
    ANM_WORK mAnm_work[32];

    int work_move(int work_no);
};

int classANM_SPR::work_move(int work_no)
{
    int eos;
    int i;
    int stt_i;
    int end_i;
    int cnt;
    ANM_WORK *pAnm_w;

    eos = 0;
    cnt = 0;
    if (work_no < 0) {
        stt_i = 0;
        end_i = 32;
    } else if (work_no < 32) {
        stt_i = work_no;
        end_i = work_no + 1;
    } else {
        stt_i = end_i = -1;
    }
    if (stt_i >= 0) {
        for (i = stt_i; i < end_i; i++) {
            pAnm_w = &mAnm_work[i];
            if (!pAnm_w->mBe_flag)
                continue;
            if (!(pAnm_w->mc & 1) && --pAnm_w->mTimer < 0) {
                pAnm_w->mPtn_no++;
                if (pAnm_w->mPtn_no >= pAnm_w->mLoop_top + pAnm_w->mLoop_num) {
                    if (pAnm_w->mc & 1) {
                        pAnm_w->mTimer++;
                        pAnm_w->mPtn_no--;
                    } else {
                        switch ((pAnm_w->mpPtn->mAttr >> 4) & 0xf) {
                        case 4:
                            pAnm_w->mPtn_no = pAnm_w->mLoop_top;
                            pAnm_w->mpPtn -= pAnm_w->mLoop_num;
                            pAnm_w->mTimer = pAnm_w->mpPtn->mTime;
                            break;
                        case 8:
                            pAnm_w->mBe_flag = 0;
                            break;
                        case 12:
                            pAnm_w->mTimer++;
                            pAnm_w->mPtn_no--;
                            break;
                        }
                    }
                    eos = (pAnm_w->mpPtn->mAttr >> 4) & 0xf;
                } else {
                    pAnm_w->mpPtn++;
                    pAnm_w->mTimer = pAnm_w->mpPtn->mTime;
                    pAnm_w->m32 = pAnm_w->mpPtn->mSpr_no;
                }
            }
            cnt++;
        }
    }
    if (work_no < 0)
        return cnt;
    return eos;
}

#endif
