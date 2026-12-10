// Recovered from c_demo01_task.cpp: move_main at 0x21a010, 1072 bytes.
// classDEMO01_TASK::move_main

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// Recovered from c_demo01_task.cpp: move_main at 0x21a010, 1072 bytes.
// classDEMO01_TASK::move_main: runs the two logo/demo screens. It fades the
// first screen in (with its jingle or music), waits for the time or a
// button, fades over to the second screen, waits again and fades out with
// the music, then draws through demo_trans.

#ifndef RECOVERED_DEMO01_MOVE_MAIN_CPP
#define RECOVERED_DEMO01_MOVE_MAIN_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    unsigned int fade_check();
};

class classBGM_TASK {
public:
    int bgm_play_ck_all();
    void bgm_play_start(unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
    void bgm_play_end(unsigned char no, unsigned char type, float vol);
};

class classDEMO01_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[4];
    unsigned char mMode;            // +0x8
    unsigned char _pad_9;
    unsigned char mCount;           // +0xa
    unsigned char _pad_b;
    short mTimer;                   // +0xc

    void demo_trans(void);
    void move_main(void);
};

extern classFADE_TASK DAT_00503b40;
extern classBGM_TASK DAT_00555680;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004ea170;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classDEMO01_TASK::move_main(void)
{
    unsigned int trg;

    trg = DAT_004bd318;
    switch (mRno2) {
    case 0:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            switch (mMode) {
            case 0:
            case 3:
                se_call(0xe000c00, 0xff00, 0, 0, 0, 0);
                se_call(0xa000c00, 0xff00, 0, 0, 0, 0);
                DAT_00503b40.fade_in(30, 0, 0, 255, 0xfffffd);
                break;
            default:
                DAT_00555680.bgm_play_start(0, 8, 243, 0.0f, 0xe000, 0);
                DAT_00503b40.fade_in(30, 0, 0, 255, 0xfffffd);
                break;
            }
            break;
        case 1:
            if (!DAT_00503b40.fade_check()) {
                mRno2++;
                mRno3 = 0;
            }
            break;
        }
        break;
    case 1:
        if (mTimer > 300) {
            mRno2++;
            mRno3 = 0;
            mTimer = 0;
            break;
        }
        if (DAT_004ea170 & 0xffff8000) {
            break;
        }
        mTimer++;
        mCount++;
        if ((trg & 1) || (trg & 0x40)) {
            mRno2++;
            mRno3 = 0;
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    case 2:
        switch (mRno3) {
        case 0:
            mRno3 = 1;
            mTimer = 0;
            DAT_00503b40.fade_out(30, 0, 0, 255, 0xfffffd);
            break;
        case 1:
            if (!DAT_00503b40.fade_check()) {
                mRno0 = 1;
                mRno1 = 1;
                mRno2 = 3;
                mRno3 = 0;
            }
            break;
        }
        break;
    case 3:
        switch (mRno3) {
        case 0:
            DAT_00503b40.fade_in(30, 0, 0, 255, 0xfffffd);
            mRno3 = 1;
            mMode = 2;
            mTimer = 0;
            break;
        case 1:
            if (!DAT_00503b40.fade_check()) {
                mRno3 = 2;
            }
            break;
        case 2:
            if (DAT_004ea170 & 0xffff8000) {
                break;
            }
            mTimer++;
            if ((trg & 1) || (trg & 0x40) || mTimer > 600) {
                mRno3++;
                mTimer = 0;
            }
            break;
        case 3:
            mRno3++;
            DAT_00503b40.fade_out(30, 0, 0, 255, 0xfffffd);
            DAT_00555680.bgm_play_end(0, 1, 0.5f);
            break;
        case 4:
            if (!DAT_00555680.bgm_play_ck_all() && !DAT_00503b40.fade_check()) {
                mRno0 = 2;
                mRno1 = 0;
                mRno2 = 0;
                mRno3 = 0;
            }
            break;
        }
        break;
    }
    demo_trans();
}

#endif

#endif
