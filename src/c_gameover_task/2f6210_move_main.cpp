// Recovered from c_gameover_task.cpp: move_main at 0x2f6210, 2800 bytes.
// gameover move_main

// classGAMEOVER_TASK::move_main at 0x2f6210, 2800 bytes.

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

class classANM_SPR;
class classBGM_TASK;
class classFADE_TASK;

class classGAMEOVER_TASK {
public:
    unsigned char m0;               // +0x0
    unsigned char m1;               // +0x1
    unsigned char mRno1;            // +0x2
    unsigned char mRno2;            // +0x3
    unsigned char _pad_4[4];
    classANM_SPR *mpSpr;            // +0x8
    signed char mCursor;            // +0xc
    unsigned char mAlpha;           // +0xd
    short m0e;                      // +0xe
    int mWork0;                     // +0x10
    unsigned int mWork1;            // +0x14
    int mWork2;                     // +0x18
    void move_main(void);
};

extern unsigned int DAT_004bd318;
extern unsigned char DAT_004be2f9;
extern char DAT_00555680;
extern char DAT_00503b40;
extern int DAT_004b1dcc __attribute__((section(".sdata")));
extern int DAT_004b1dd0 __attribute__((section(".sdata")));
extern int DAT_004b1dd4 __attribute__((section(".sdata")));
extern int DAT_004b1dd8 __attribute__((section(".sdata")));

#define BGM ((classBGM_TASK *)&DAT_00555680)
#define FADE ((classFADE_TASK *)&DAT_00503b40)

extern "C" int bgm_play_ck_all(classBGM_TASK *);
extern "C" unsigned int fade_check(classFADE_TASK *);
extern "C" void bgm_play_start(classBGM_TASK *, unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
extern "C" int work_set(classANM_SPR *, int, unsigned int, int, int, int, int, unsigned int, int, int);
extern "C" int set_work_rgba(classANM_SPR *, unsigned char, unsigned int);
extern "C" int fade_in(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" int work_move(classANM_SPR *, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int fade_out(classFADE_TASK *, unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
extern "C" void bgm_play_end_all(classBGM_TASK *, float, int);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int work_trans(classANM_SPR *, int);

void classGAMEOVER_TASK::move_main(void)
{
    unsigned int trg = DAT_004bd318;
    unsigned int rgba;

    switch (mRno1) {
    case 0:
        mAlpha = 0;
        m0e = 0;
        mRno1 = 1;
        break;
    case 1:
        if (bgm_play_ck_all(BGM)) break;
        if (fade_check(FADE)) break;
        bgm_play_start(BGM, 0, 0, 243, 0.0f, 30464, 0);
        switch (DAT_004be2f9 - 6) {
        case 0:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 15, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        case 5:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 11, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        case 6:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 12, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        case 7:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 13, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        case 8:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 8, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        case 9:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            break;
        case 10:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 9, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        case 11:
            mRno1 = 5;
            mWork0 = work_set(mpSpr, 10, 8, 0, 0, 0xfffff9, 3, 0x80808080, 256, 256);
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        case 12:
            mRno1 = 5;
            mWork1 = work_set(mpSpr, 5, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            break;
        default:
            mRno1 = 3;
            mRno2 = 0;
            mWork0 = work_set(mpSpr, 2, 8, 0, 0, 0xfffff6, 3, 0x80808080, 256, 256);
            set_work_rgba(mpSpr, mWork0, 0x80000000);
            break;
        }
        if (mRno1 == 3) {
            fade_in(FADE, 30, 72, 0, 1, 0xfffffd);
        } else {
            fade_in(FADE, 30, 0, 0, 0, 0xfffffd);
        }
        break;
    case 2:
    case 3:
        switch (mRno2) {
        case 0:
            if (fade_check(FADE)) break;
            mRno2++;
            mWork1 = work_set(mpSpr, 0, 8, 0, 0, 0xfffff8, 3, 0x80808080, 256, 256);
            break;
        case 1:
            if (work_move(mpSpr, mWork1)) {
                mRno1 = 4;
                mRno2 = 0;
                mWork2 = work_set(mpSpr, 1, 8, 0, 0, 0xfffff7, 3, 0x80808080, 256, 256);
                set_work_rgba(mpSpr, mWork2, 0x80000000);
            }
            break;
        }
        break;
    case 4:
        work_move(mpSpr, -1);
        switch (mRno2) {
        case 0:
            mAlpha = 0;
            mRno2++;
        case 1:
            if (mAlpha < 128) {
                mAlpha++;
            } else {
                mRno1++;
                mRno2 = 0;
            }
            rgba = 0x80000000 | (mAlpha << 16) | (mAlpha << 8) | mAlpha;
            set_work_rgba(mpSpr, mWork0, rgba);
            set_work_rgba(mpSpr, mWork2, rgba);
            break;
        }
        break;
    case 5:
        work_move(mpSpr, -1);
        if (trg & 1) {
            mRno1++;
            mRno2 = 0;
            se_call(0x04000400, (unsigned int)this, 0, 0, 0, 0);
        } else if (trg & 0x10) {
            se_call(0x04000400, (unsigned int)this, 0, 0, 0, 0);
            mCursor++;
            if (mCursor >= 2) {
                mCursor = 0;
            }
        } else if (trg & 0x20) {
            se_call(0x04000400, (unsigned int)this, 0, 0, 0, 0);
            mCursor--;
            if (mCursor < 0) {
                mCursor = 1;
            }
        }
        break;
    case 6:
        mRno1 = 7;
        fade_out(FADE, 30, 0, 0, 255, 0xfffffd);
        bgm_play_end_all(BGM, 0.5f, 1);
        break;
    case 7:
        if (bgm_play_ck_all(BGM)) break;
        if (fade_check(FADE)) break;
        switch (mCursor) {
        case 0:
            m1 = 3;
            break;
        case 1:
            m1 = 2;
            break;
        }
        mRno1 = 0;
        mRno2 = 0;
        fade_in(FADE, 30, 0, 0, 255, 0xfffffd);
        break;
    }
    if (mRno1 >= 5) {
        switch (DAT_004be2f9) {
        case 0:
            switch (mCursor) {
            case 0:
                spr_gp_disp(mpSpr, 11, 0, DAT_004b1dcc, DAT_004b1dd4, 0xfffff9, 3, 0x80808080, 256, 256, 0);
                break;
            case 1:
                spr_gp_disp(mpSpr, 12, 0, DAT_004b1dd0, DAT_004b1dd8, 0xfffff9, 3, 0x80808080, 256, 256, 0);
                break;
            }
            break;
        default:
            switch (mCursor) {
            case 0:
                spr_gp_disp(mpSpr, 14, 0, DAT_004b1dcc, DAT_004b1dd4, 0xfffff9, 3, 0x80808080, 256, 256, 0);
                break;
            case 1:
                spr_gp_disp(mpSpr, 15, 0, DAT_004b1dd0, DAT_004b1dd8, 0xfffff9, 3, 0x80808080, 256, 256, 0);
                break;
            }
            break;
        }
    }
    work_trans(mpSpr, -1);
}

#endif
