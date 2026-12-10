// Recovered from c_result_task.cpp: task_init at 0x3dd7f0, 660 bytes.
// exact; Global/Salvo_check structs, for (i = 0, cnt = 1;...)

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

// classRESULT_TASK::task_init (0x3dd7f0): clears the task, resets the
// papers, builds the page index table and loads the result screen.

class classTEX_HANDLE;
class classMESSAGE { public: int init(unsigned char, unsigned int); };
class classSCREFC { public: void init(); };
class classEFFANIM { public: void reset(); };
class classRESOURCE {
public:
    void init(unsigned char);
    void demo_data_load(unsigned char, unsigned char);
};
class classHEAP { public: unsigned int *malloc(unsigned int, int); };
class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};
class classANM_SPR { public: int init(); };
class classFADE_TASK {
public:
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

class classTASK_MODULE {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mCnt0;
    unsigned char mCnt1;
    unsigned char mCnt2;
    unsigned char mCnt3;
};

class classPAPER {
public:
    int mPos_x;
    int mPos_y;
    int mTgt_x;
    int mTgt_y;
    int mSpd_x;
    int mSpd_y;
    int mOfs_x;
    int mOfs_y;
    float mCircle;
    float mCircle_spd;
    unsigned short mMove_time;
    unsigned short mTop_salvo;
    unsigned char mRno;
    unsigned char mNo;
    unsigned char mZ_no;
    unsigned char mMove_type;
    unsigned char mPage;
    unsigned char mStatus;
};

class classRESULT_TASK : public classTASK_MODULE {
public:
    unsigned short mMess_no;
    short mTimer16;
    classTEX_HANDLE *mphImg_tex;
    classANM_SPR *mpAnm_spr;
    classPAPER mPaper[3];
    int mTotal_salvo;
    int mDigit;
    int mCup_scale;
    int mCursor_anm_no;
    int mLevel_anm_no;
    unsigned int mLevel_no;
    unsigned int mReturn;
    unsigned int mHiscore_flag;
    short mRank_x;
    unsigned short mPage_idx[43];
    signed char mPage;
    unsigned char mPage_num;
    unsigned char mPaper_no;
    unsigned char mPaper_num;
    unsigned char mPaper_dir;
    unsigned char mRank_alpha;
    unsigned char mTrans;
    unsigned char mSkip;
    unsigned char mCheck_cheat;

    void task_init();
    unsigned int minigame_hiscore_check();
};

void Clear_mem(unsigned int *, unsigned int *);
void secall_clear(unsigned char);

extern unsigned short DAT_004af048[][5];
extern unsigned char DAT_004af1d0[];
class classGLOBAL {
public:
    unsigned char _pad[0xfe];
    unsigned char m2fe;
    unsigned char m2ff;
    unsigned char _pad100[0x118 - 0x100];
    unsigned char m318;
    unsigned char m319;
};
extern classGLOBAL Global;
class classSALVO_CHECK { public: unsigned char _pad[0x730]; unsigned char m730[256]; };
extern classSALVO_CHECK Salvo_check;
extern unsigned char DAT_004ea14b;
extern classMESSAGE DAT_004f0830;
extern classSCREFC DAT_00547280;
extern classEFFANIM DAT_00568840;
extern classRESOURCE DAT_004bf9c0;
extern classHEAP DAT_004bd6c0;
extern classVRAM DAT_004ecd50;
extern classFADE_TASK Fade_task;

void classRESULT_TASK::task_init()
{
    int i;
    int cnt;

    Clear_mem((unsigned int *)this, (unsigned int *)(this + 1));
    secall_clear(1);
    for (i = 0; i < 3; i++) {
        mPaper[i].mNo = 255;
        mPaper[i].mZ_no = 255;
        mPaper[i].mRno = 255;
    }
    mPaper_no = 255;
    Global.m2ff = DAT_004af1d0[Global.m2fe];
    if (Global.m318 == 6) {
        mReturn = 0;
    } else {
        mReturn = DAT_004af048[Global.m2fe][0];
    }
    if (Global.m2fe >= 34) {
        cnt = 0;
        mPage_num = 1;
    } else {
        mPage_num = 0;
        for (i = 0, cnt = 1; i < 256; i++) {
            if (Salvo_check.m730[i]) {
                if (--cnt == 0) {
                    mPage_idx[mPage_num] = i;
                    mPage_num++;
                    cnt = 6;
                }
            }
        }
    }
    if (mPage_num == 0) {
        mPage_idx[mPage_num] = 0;
        mPage_num++;
        cnt = 6;
    }
    if (cnt == 1) {
        mPage_idx[mPage_num] = 0xffff;
        mPage_num++;
    }
    mTrans = 1;
    mRno0 = 1;
    DAT_004ea14b = 0;
    DAT_004f0830.init(1, 3);
    DAT_00547280.init();
    DAT_00568840.reset();
    DAT_004bf9c0.init(1);
    mpAnm_spr = (classANM_SPR *)DAT_004bd6c0.malloc(4012, 16);
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    mpAnm_spr->init();
    DAT_004bf9c0.demo_data_load(7, 0);
    mphImg_tex = DAT_004ecd50.get_tex_handle(3, 0x8010);
    if (Global.m319 && minigame_hiscore_check()) {
        mHiscore_flag = 1;
    }
    Fade_task.fade_in(60, 0, 0, 255, 0xfffffd);
}

#endif
