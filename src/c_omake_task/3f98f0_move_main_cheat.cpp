// Recovered from c_omake_task.cpp: move_main_cheat at 0x3f98f0, 1080 bytes.
// fable2 clean C

// Recovered from c_omake_task.cpp: move_main_cheat at 0x3f98f0, 1080 bytes.
// classOMAKE_TASK::move_main_cheat: the cheat page of the extras menu. The
// cursor picks one of six cheats, the two buttons switch an unlocked cheat on
// or off in mCheat_bit, and leaving the page writes the bits to the game flags.

#ifndef RECOVERED_MOVE_MAIN_CHEAT_CPP
#define RECOVERED_MOVE_MAIN_CHEAT_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    unsigned int fade_check();
};

struct CHEAT_TBL {
    short mFlag_no;                 // +0x0
    short mName;                    // +0x2
    short mMess;                    // +0x4
    short mMess_lock;               // +0x6
};

class classGAME {
public:
    unsigned char _p0[0x364];
    unsigned int mFlag[8];          // +0x364

    void flag_on(unsigned int no) { mFlag[no >> 5] |= 1 << (no & 0x1f); }
    void flag_off(unsigned int no) { mFlag[no >> 5] &= ~(1 << (no & 0x1f)); }
};

class classOMAKE_TASK {
public:
    unsigned char mRno0;            // +0x0
    unsigned char mRno1;            // +0x1
    unsigned char mRno2;            // +0x2
    unsigned char mRno3;            // +0x3
    unsigned char _pad_4[0xfbd - 4];
    signed char mCursor;            // +0xfbd
    unsigned short mCheat_bit;      // +0xfbe
    unsigned char _pad_fc0[7];
    unsigned char mTimer;           // +0xfc7
    void trans_top();
    void trans_cheat();
    void move_main_cheat();
};

extern CHEAT_TBL DAT_00494bb0[];
extern classFADE_TASK DAT_00503b40;
extern classGAME DAT_004be200;
extern unsigned int DAT_00551418[];
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;
extern unsigned char DAT_004ea14b;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

// Set once the cheat has been unlocked in the save data.
static inline int cheat_open(unsigned int no)
{
    unsigned int *p = &DAT_00551418[no >> 5];
    return *p & (1 << (no & 0x1f));
}

void classOMAKE_TASK::move_main_cheat()
{
    unsigned int trg;
    unsigned int rep;
    short i;

    trg = DAT_004bd318;
    rep = DAT_004bd31c;
    switch (mRno3) {
    case 0:
        if (!DAT_00503b40.fade_check()) {
            DAT_004ea14b = 0;
            DAT_00503b40.fade_in(15, 0, 0, 255, 0xfffffd);
            mRno3 = 1;
        }
        trans_top();
        break;
    case 1:
        if (trg & 2) {
            for (i = 0; i < 6; i++) {
                if (mCheat_bit & (1 << i)) {
                    DAT_004be200.flag_on(DAT_00494bb0[i].mFlag_no);
                } else {
                    DAT_004be200.flag_off(DAT_00494bb0[i].mFlag_no);
                }
            }
            se_call(0x4000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            mRno3 = 3;
        } else if (rep & 0x20) {
            mCursor--;
            if (mCursor < 0) {
                mCursor = 5;
            }
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        } else if (rep & 0x10) {
            mCursor++;
            if (mCursor >= 6) {
                mCursor = 0;
            }
            se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
        } else if (trg & 8) {
            if (cheat_open(DAT_00494bb0[mCursor].mFlag_no) && !(mCheat_bit & (1 << mCursor))) {
                mCheat_bit |= 1 << mCursor;
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            }
        } else if (trg & 4) {
            if (cheat_open(DAT_00494bb0[mCursor].mFlag_no) && (mCheat_bit & (1 << mCursor))) {
                mCheat_bit &= ~(1 << mCursor);
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            }
        }
        trans_cheat();
        break;
    case 2:
        if (--mTimer == 0) {
            DAT_00503b40.fade_out(15, 0, 0, 255, 0xfffffd);
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            mRno3 = 3;
        }
        trans_cheat();
        break;
    case 3:
        if (!DAT_00503b40.fade_check()) {
            mRno0 = 1;
            mRno1 = 0;
            mRno2 = 0;
            mRno3 = 1;
        }
        trans_cheat();
        break;
    }
}

#endif
