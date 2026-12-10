// Recovered from c_status.cpp: init at 0x2ff5e0, 432 bytes.
// exact; classSTATUS::exit sibling

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

// classSTATUS::init (0x2ff5e0): counts the careers to show in each
// status page and lists the pages that have any.

struct STA_DISP_TBL {
    unsigned int m0;
    short mCareer_no;                   // +0x4
    unsigned short mAttr;               // +0x6
};

class CAREERNUM {
public:
    unsigned int num : 31;
    unsigned int seen : 1;
};

class classSAVEDATA {
public:
    unsigned char _pad_0[0x1134];
    CAREERNUM Career[138];

    int get_career(int);
};

class classSTATUS {
public:
    unsigned char mSub_rno0;
    unsigned char mSub_rno1;
    unsigned char mSub_rno2;
    unsigned char mCount;
    signed char mCursor_no;
    signed char mDetail_no;
    signed char mDetail_num;
    unsigned char mDetail_cnt;
    int mDetail_pos_x;
    int mDetail_pos_y;
    signed char mDisp_num[9];
    unsigned char mNormal_no[9];
    unsigned char mDetail_flg[9];
    unsigned char mNormal_num;

    void init();
};

extern STA_DISP_TBL *DAT_004696f0[9];
extern unsigned char DAT_00469718[9];
extern classSAVEDATA Savedata;

class classFADE_TASK {
public:
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

extern classFADE_TASK Fade_task;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSTATUS::init()
{
    STA_DISP_TBL *pDisp;
    int i;
    int j;
    int n;

    mSub_rno0 = 0;
    mSub_rno1 = 0;
    mSub_rno2 = 0;
    mCount = 0;
    mCursor_no = 0;
    mDetail_no = 0;
    mDetail_cnt = 0;
    mDetail_pos_x = 78;
    mDetail_pos_y = -88;
    for (i = 0; i < 9; i++) {
        mDetail_flg[i] = 0;
        mDisp_num[i] = 0;
        n = DAT_00469718[i];
        for (j = 0; j < n; j++) {
            pDisp = &DAT_004696f0[i][j];
            if (Savedata.get_career(pDisp->mCareer_no) > 0 || (pDisp->mAttr & 1))
                mDisp_num[i]++;
        }
    }
    mNormal_num = 0;
    for (i = 0; i < 9; i++) {
        if (mDisp_num[i] > 0) {
            mNormal_no[mNormal_num] = i;
            mNormal_num++;
        }
    }
    Fade_task.fade_in(10, 0, 0, 255, 0xfffffd);
    se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
}

#endif
