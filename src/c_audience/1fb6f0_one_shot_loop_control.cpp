// Recovered from c_audience.cpp: one_shot_loop_control at 0x1fb6f0, 468 bytes.
// group2: guarded do-while over call table hoists invariants

// classAUDIENCE::one_shot_loop_control at 0x1fb6f0, 444 bytes.

#ifndef RECOVERED_ONE_SHOT_LOOP_CONTROL_CPP
#define RECOVERED_ONE_SHOT_LOOP_CONTROL_CPP

struct AUD_CALL_TBL {
    unsigned char mType;            // +0x0
    unsigned char mLevel;           // +0x1
    short mTime;                    // +0x2
    unsigned char mRate;            // +0x4
    unsigned char mCnt0;            // +0x5
    unsigned char mCnt1;            // +0x6
    unsigned char _pad_7[2];
    unsigned char mWait;            // +0x9
    unsigned char _pad_a[6];
    unsigned long mSe;              // +0x10
};

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc48];
    AUD_CALL_TBL *mpCall_tbl;       // +0xc48
    unsigned char _pad_c4c[4];
    unsigned char mLevel;           // +0xc50
    unsigned char mLevel_max;       // +0xc51
    unsigned char _pad_c52[0xcd8 - 0xc52];
    unsigned char mOne_shot_flag;   // +0xcd8
    unsigned char mOne_shot_cnt0;   // +0xcd9
    unsigned char mOne_shot_cnt1;   // +0xcda
    unsigned char mOne_shot_wait;   // +0xcdb
    short mOne_shot_time;           // +0xcdc
    short mOne_shot_timer;          // +0xcde
    unsigned long mOne_shot_se;     // +0xce0
    int one_shot_loop_control(void);
};

extern unsigned int DAT_004ec270;

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);

int classAUDIENCE::one_shot_loop_control(void)
{
    AUD_CALL_TBL * pAc;

    if (mLevel > mLevel_max) {
        mOne_shot_time = 0;
        mOne_shot_flag = 0;
    } else if (mOne_shot_time < 32766) {
        mOne_shot_time++;
    }
    if (!mOne_shot_flag) {
        pAc = mpCall_tbl;
        if (!pAc)
            return 0;
        if (pAc->mType) do {
            if (pAc->mLevel == mLevel + 1) {
                if (pAc->mRate > (RAND_STEP() & 0x1f)) {
                    if ((pAc->mType == 1 && !mOne_shot_time) || (pAc->mType == 2 && mOne_shot_time > pAc->mTime)) {
                        mOne_shot_time = 1;
                        mOne_shot_timer = 0;
                        mOne_shot_flag = 1;
                        mOne_shot_cnt0 = pAc->mCnt0;
                        mOne_shot_cnt1 = pAc->mCnt1;
                        mOne_shot_wait = pAc->mWait;
                        mOne_shot_se = pAc->mSe;
                        break;
                    }
                }
            }
        } while ((++pAc)->mType);
    } else if (mOne_shot_timer) {
        mOne_shot_timer--;
    } else {
        if (mOne_shot_cnt0 > 0)
            mOne_shot_cnt0--;
        if (mOne_shot_cnt1 > 0) {
            mOne_shot_cnt1--;
        } else {
            mOne_shot_flag = 0;
            mOne_shot_time = 1;
        }
        mOne_shot_timer = mOne_shot_wait;
        se_call(mOne_shot_se, (unsigned int)this, 0, 0, 0, 0);
    }
    return 0;
}

#endif
