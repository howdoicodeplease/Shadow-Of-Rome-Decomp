// Recovered from c_result_task.cpp: free_view at 0x3dc570, 1136 bytes.
// classRESULT_TASK::free_view

#ifndef RECOVERED_FREE_VIEW_CPP
#define RECOVERED_FREE_VIEW_CPP

// Recovered from c_result_task.cpp: free_view at 0x3dc570, 1136 bytes.
// classRESULT_TASK::free_view: lets the player look through the result
// papers. Left and right turn to the next or previous paper (with a turning
// sprite), holding the look button slides the papers down for a clear view,
// and the decide button leaves.

#ifndef RECOVERED_RESULT_FREE_VIEW_CPP
#define RECOVERED_RESULT_FREE_VIEW_CPP

class classANM_SPR {
public:
    int work_set(int, unsigned int, int, int, int, int, unsigned int, int, int);
    void work_kill(int);
};

class classPAPER {
public:
    unsigned char _pad_0[0x31];
    unsigned char mMove;            // +0x31
    unsigned char _pad_32[2];

    void next_paper(unsigned char, unsigned char, unsigned short);
    void prev_paper(unsigned char, unsigned char, unsigned short);
};

class classRESULT_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;               // +0x02
    unsigned char m3;               // +0x03
    unsigned char mTimer;           // +0x04
    char pad5[0x10 - 0x5];
    classANM_SPR *mpSpr;            // +0x10
    classPAPER mPaper[3];           // +0x14
    char padb0[0xbc - 0xb0];
    int mTurn_spr;                  // +0xbc
    char padc0[0xd0 - 0xc0];
    short mPaper_y;                 // +0xd0
    unsigned short mPaper_data[43]; // +0xd2
    signed char mPaper_no;          // +0x128
    unsigned char mPaper_max;       // +0x129
    unsigned char mTop_no;          // +0x12a
    unsigned char mPaper_num;       // +0x12b
    unsigned char mTurn_dir;        // +0x12c
    unsigned char mLook_alpha;      // +0x12d
    unsigned char mFlag;            // +0x12e

    void free_view();
};

extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd2ec;
extern unsigned char DAT_004be2fe;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classRESULT_TASK::free_view()
{
    unsigned int trg;
    unsigned int on;
    int i;

    trg = DAT_004bd318;
    on = DAT_004bd2ec;
    switch (m3) {
    case 0:
        m3++;
    case 1:
        mTimer = 4;
        if (trg & 1) {
            m3 = 5;
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        }
        if ((on & 0x800) && mPaper_num > 1) {
            mPaper_no++;
            mTurn_spr = mpSpr->work_set(11, 0, 0, 0, 14, 1, 0x80808080, 256, 256);
            if (mPaper_no >= mPaper_max) {
                mPaper_no = 0;
            }
            for (i = 0; i < mPaper_max && i < 3; i++) {
                mPaper[i].next_paper(mPaper_no, mPaper_num, mPaper_data[mPaper_no]);
            }
            mTop_no = 0;
            mTurn_dir = 0;
            m3++;
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        }
        if ((on & 0x400) && mPaper_num > 1) {
            mPaper_no--;
            mTurn_spr = mpSpr->work_set(10, 0, 0, 0, 14, 1, 0x80808080, 256, 256);
            if (mPaper_no < 0) {
                mPaper_no = mPaper_max - 1;
            }
            for (i = 0; i < mPaper_max && i < 3; i++) {
                mPaper[i].prev_paper(mPaper_no, mPaper_num, mPaper_data[mPaper_no]);
            }
            mTop_no = mPaper_num - 1;
            mTurn_dir = 1;
            m3++;
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        }
        if ((on & 0x8000) && DAT_004be2fe < 34) {
            mFlag |= 0x20;
            mLook_alpha = 0;
            mPaper_y = 520;
            m3 = 16;
            se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 2:
        if (--mTimer == 0) {
            mpSpr->work_kill(mTurn_spr);
            m3++;
        }
        break;
    case 3: {
        classPAPER *pPaper = &mPaper[mTop_no];

        if (!pPaper->mMove) {
            mTimer = 5;
            m3++;
        }
        break;
    }
    case 4:
        if (--mTimer == 0) {
            m3 = 1;
        }
        break;
    case 5:
        m2++;
        m3 = 0;
        break;
    case 16:
        if (on & 0x8000) {
            mLook_alpha = 64;
            mPaper_y -= 10;
            if (mPaper_y < 392) {
                mPaper_y = 392;
            }
        } else {
            mFlag &= ~0x20;
            mLook_alpha = 0;
            m3 = 1;
        }
        break;
    default:
        if (trg & 1) {
            m3 = 5;
        }
        break;
    }
}

#endif

#endif
