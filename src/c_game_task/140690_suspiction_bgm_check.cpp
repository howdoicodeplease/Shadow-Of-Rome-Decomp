// Recovered from c_game_task.cpp: suspiction_bgm_check at 0x140690, 1012 bytes.
// if (!rno) vs == 0 changes the andi on the following == 1 test

#ifndef RECOVERED_SUSPICTION_BGM_CHECK_CPP
#define RECOVERED_SUSPICTION_BGM_CHECK_CPP

class classBGM_TASK;
class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mAttr;                    // +0x30
};

class classGAME_TASK {
public:
    unsigned char _pad_0[0x449a];
    unsigned char mBgm_rno0;                // +0x449a
    unsigned char mBgm_rno1;                // +0x449b
    unsigned char _pad_449c;
    unsigned char mBgm_timer;               // +0x449d
    void suspiction_bgm_check(void);
};

struct ENEMY_MAN_SUS {
    unsigned char _pad_0[0x14];
    short mSuspicion;                       // +0x14
};

extern classWORK_MAN DAT_004e69e0;
extern classBGM_TASK DAT_00555680;
extern ENEMY_MAN_SUS DAT_004e7ce0;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_005556b0;
extern short DAT_00552678;
extern unsigned short DAT_00552680;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void bgm_pause(classBGM_TASK *, unsigned char, unsigned char, float);
extern "C" void bgm_resume(classBGM_TASK *, unsigned char, unsigned char, float);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void bgm_play_end(classBGM_TASK *, unsigned char, unsigned char, float);
extern "C" void bgm_play_start(classBGM_TASK *, unsigned char, unsigned char, unsigned short, float, unsigned short, char *);

void classGAME_TASK::suspiction_bgm_check(void)
{
    classPLAYER * pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!mBgm_rno0) {
        switch (mBgm_rno1) {
        case 0:
            mBgm_rno1++;
            mBgm_timer = 0;
            break;
        case 1:
            if (DAT_004e7ce0.mSuspicion >= 2) {
                if (++mBgm_timer == 15) {
                    mBgm_rno0++;
                    mBgm_timer = 0;
                    if (DAT_004be2e8 != 36) {
                        bgm_pause(&DAT_00555680, 0, 1, 3.0f);
                    }
                }
            } else {
                mBgm_timer = 0;
            }
            break;
        }
    } else if (mBgm_rno0 == 1) {
        switch (mBgm_rno1) {
        case 0:
            if (DAT_004e7ce0.mSuspicion < 2) {
                mBgm_rno1 = 1;
                mBgm_timer = 15;
                bgm_resume(&DAT_00555680, 0, 1, 3.0f);
            } else if (DAT_004e7ce0.mSuspicion == 3) {
                mBgm_rno1 = 2;
                mBgm_timer = 15;
            }
            break;
        case 1:
            if (DAT_004e7ce0.mSuspicion < 2) {
                if (--mBgm_timer == 0) {
                    mBgm_rno0 = 0;
                    mBgm_rno1 = 0;
                    bgm_resume(&DAT_00555680, 0, 1, 3.0f);
                }
            } else {
                mBgm_rno1 = 0;
            }
            break;
        case 2:
            if (DAT_004e7ce0.mSuspicion == 3) {
                if (--mBgm_timer == 0) {
                    if (DAT_004be2e8 != 36) {
                        se_call(0x2170c00, DAT_004be2e8, 0, 0, 0, 0);
                        bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
                        mBgm_rno0++;
                        mBgm_rno1 = 0;
                    } else {
                        mBgm_rno1++;
                    }
                }
            } else {
                mBgm_rno1 = 0;
            }
            break;
        case 3:
            break;
        }
    } else {
        if (!mBgm_rno1) {
            if (DAT_005556b0 == 0) {
                mBgm_rno1++;
                mBgm_timer = 0;
                bgm_play_start(&DAT_00555680, 0, 8, 235, 0.0f, 0xa000, 0);
            }
        } else if (mBgm_rno1 == 1) {
            if (DAT_004e7ce0.mSuspicion != 3) {
                if (++mBgm_timer == 15) {
                    mBgm_rno1++;
                    mBgm_timer = 0;
                    bgm_play_end(&DAT_00555680, 0, 1, 0.5f);
                    if (!(pPl->mAttr & 0x400000000)) {
                        se_call(0x3170c00, DAT_004be2e8, 0, 0, 0, 0);
                    }
                }
            } else {
                mBgm_timer = 0;
            }
        } else {
            if (DAT_005556b0 == 0) {
                mBgm_rno0 = 0;
                mBgm_rno1 = 0;
                if (!(pPl->mAttr & 0x400000000) && DAT_00552678 >= 0) {
                    bgm_play_start(&DAT_00555680, 0, 8, DAT_00552678, 0.0f, DAT_00552680, 0);
                }
            }
        }
    }
}

#endif
