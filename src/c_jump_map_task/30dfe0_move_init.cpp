// Recovered from c_jump_map_task.cpp: move_init at 0x30dfe0, 480 bytes.
// group2: classJUMP_MAP_TASK::move_init

// classJUMP_MAP_TASK::move_init at 0x30dfe0, 480 bytes.

#ifndef RECOVERED_MOVE_INIT_CPP
#define RECOVERED_MOVE_INIT_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    unsigned int fade_check(void);
};

class classBGM_TASK {
public:
    void bgm_play_start(unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
};

struct JMP_AREA {
    unsigned short mArea_no;            // +0x0
    unsigned char _pad_2[6];
};

struct JMP_SET_LIST {
    unsigned int mProgress;             // +0x0
    JMP_AREA *mpArea;                   // +0x4
    unsigned char mSel0;                // +0x8
    unsigned char mSel1;                // +0x9
    unsigned char _pad_a[2];
};

class classJUMP_MAP_TASK {
public:
    unsigned char mRno0;                // +0x0
    unsigned char mRno1;                // +0x1
    unsigned char _pad_2[14];
    JMP_AREA *mpArea;                   // +0x10
    signed char mSel0;                  // +0x14
    signed char mSel1;                  // +0x15
    short m16;                          // +0x16
    unsigned char _pad_18[2];
    short mCur;                         // +0x1a
    short mArea_num;                    // +0x1c
    short m1e;                          // +0x1e
    short m20;                          // +0x20
    short m22;                          // +0x22
    void move_init(void);
};

extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern JMP_SET_LIST DAT_00469df0[];
extern unsigned char DAT_004ea14b;
extern unsigned short DAT_00552b30;
extern unsigned short DAT_004be2e8;

void classJUMP_MAP_TASK::move_init(void)
{
    JMP_SET_LIST *pSl;
    JMP_SET_LIST *pSel_sl;
    int i;

    if (DAT_00503b40.fade_check())
        return;
    DAT_004ea14b = 0;
    DAT_00503b40.fade_in(60, 0, 0, 255, 0xfffffd);
    mRno1 = 1;
    m1e = 0;
    m16 = 0;
    m20 = 64;
    m22 = 1;
    pSl = DAT_00469df0;
    pSel_sl = pSl;
    for (; pSl->mpArea; pSl++) {
        if (pSl->mProgress > DAT_00552b30)
            break;
        pSel_sl = pSl;
    }
    mpArea = pSel_sl->mpArea;
    mSel0 = pSel_sl->mSel0;
    mSel1 = pSel_sl->mSel1;
    if (mSel0 < 0) {
        if (DAT_004be2e8 == pSel_sl->mpArea[mSel1].mArea_no) {
            mSel1 = pSel_sl->mSel0;
            mSel0 = pSel_sl->mSel1;
        }
    }
    mArea_num = 0;
    for (i = 0; mpArea[i].mArea_no != 4095; i++)
        mArea_num++;
    mCur = 0;
    if (mSel0 < 0) {
        for (i = 0; i < mArea_num; i++) {
            if (DAT_004be2e8 == mpArea[i].mArea_no) {
                mCur = i;
                break;
            }
        }
    }
    DAT_00555680.bgm_play_start(0, 8, 263, 0.0f, 0x9500, 0);
}

#endif
