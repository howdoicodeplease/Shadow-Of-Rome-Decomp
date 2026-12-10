// Recovered from c_battle_select_task.cpp: move_main at 0x3f6520, 1420 bytes.
// rep/trg/on decl order, !!(ma&8) test, (signed char) casts on both sides of the compare

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// Recovered from c_battle_select_task.cpp: classBATTLE_SELECT_TASK::move_main at 0x3f6520, 1420 bytes.

class classFADE_TASK {
public:
    int fade_check();
};

struct _BATTLE_SELECT_TBL {
    short m0;
    unsigned char _pad_2[8];
    unsigned char ma;
};

struct BATTLE_SEL {
    _BATTLE_SELECT_TBL *pBtbl;     // +0x0
    unsigned char _pad_4[8];
};

class classBATTLE_SELECT_TASK {
public:
    unsigned char mMode;           // +0x0
    unsigned char mStep;           // +0x1
    unsigned char m2;              // +0x2
    unsigned char m3;              // +0x3
    unsigned char _pad_4[4];
    void *mpSpr;                   // +0x8
    signed char mTop;              // +0xc
    signed char mCursor;           // +0xd
    signed char mNum;              // +0xe
    signed char mDisp_top;         // +0xf
    signed char m10;               // +0x10
    unsigned char mArrow;          // +0x11
    unsigned char mBeep;           // +0x12
    signed char mWait_up;          // +0x13
    signed char mWait_dn;          // +0x14
    unsigned char _pad_15[0x1c - 0x15];
    BATTLE_SEL mSel[1];            // +0x1c

    void trans(unsigned char flag);
    void move_main();
};

inline int sel_ok(_BATTLE_SELECT_TBL *p) { return (p->ma & 8) != 0; }
extern classFADE_TASK DAT_00503b40;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004bd310;
extern unsigned int DAT_004bd318;
extern unsigned int DAT_004bd31c;

extern "C" void se_call(unsigned int, void *, float *, unsigned int, signed char, unsigned char);

#define SEL_OK(i) (!!(mSel[i].pBtbl->ma & 8))
#define SE(n) se_call(n, this, 0, 0, 0, 0)

void classBATTLE_SELECT_TASK::move_main()
{
    unsigned int rep;
    unsigned int trg;
    unsigned int on;

    if (!(DAT_004ea170 & 0x800000)) {
        rep = DAT_004bd318;
        trg = DAT_004bd31c;
        on = DAT_004bd310;
        if (DAT_00503b40.fade_check()) {
            on = 0;
            trg = 0;
            rep = 0;
        }
        if (!(on & 0x30)) {
            mBeep = 0;
        }
        mArrow = 0;
        if (mWait_up > 0) {
            mWait_up--;
            if (on & 0x1000000) {
                mArrow |= 2;
            }
        }
        if (mWait_dn > 0) {
            mWait_dn--;
            if (on & 0x10000) {
                mArrow |= 1;
            }
        }
        if (rep & 0x1010000) {
            if (mNum <= 0) {
                SE(0x5000400);
            } else if (rep & 0x1000000) {
                signed char mSel_pos_back = mCursor;
                if (mCursor > 1) {
                    int ii;
                    for (ii = mCursor - 1; ii >= 0; ii--) {
                        if (!SEL_OK(ii)) continue;
                        mSel_pos_back = ii;
                        break;
                    }
                }
                if ((signed char)mSel_pos_back == (signed char)mCursor) {
                    SE(0x5000400);
                } else {
                    SE(0x3000400);
                    mCursor = mSel_pos_back;
                    mDisp_top = mCursor;
                    mTop = 0;
                    mWait_up = 10;
                }
            } else {
                signed char mSel_pos_back = mCursor;
                if (mCursor < mNum - 1) {
                    int ii;
                    for (ii = mCursor + 1; ii < mNum; ii++) {
                        if (!SEL_OK(ii)) continue;
                        mSel_pos_back = ii;
                        break;
                    }
                }
                if ((signed char)mSel_pos_back == (signed char)mCursor) {
                    SE(0x5000400);
                } else {
                    SE(0x3000400);
                    mCursor = mSel_pos_back;
                    mDisp_top = mCursor;
                    mTop = 0;
                    mWait_dn = 10;
                }
            }
        }
        if (trg & 0x20) {
            if (mCursor > 0) {
                SE(0x3000400);
                mCursor--;
                if (mTop > 0) {
                    mTop--;
                } else if (mDisp_top > 0) {
                    mDisp_top--;
                }
                mBeep = 0;
            } else {
                if (!mBeep) {
                    SE(0x5000400);
                }
                mBeep = 1;
            }
        } else if (trg & 0x10) {
            if (mCursor < mNum - 1) {
                SE(0x3000400);
                mCursor++;
                if (mTop < 7) {
                    mTop++;
                } else if (mNum > 8 && mDisp_top < mNum - 8) {
                    mDisp_top++;
                }
                mBeep = 0;
            } else {
                if (!mBeep) {
                    SE(0x5000400);
                }
                mBeep = 1;
            }
        }
        if (trg & 1) {
            if (mNum > 0) {
                SE(0x2000e00);
                mStep = 2;
                m2 = 0;
            } else {
                SE(0x5000400);
            }
        } else if (trg & 2) {
            SE(0x6000400);
            mStep = 3;
            m2 = 0;
        }
        if (mNum > 0) {
            m10 = mSel[mCursor].pBtbl->m0;
        }
    }
    if (DAT_004bd310 & 0x40000) {
        trans(1);
    } else {
        trans(0);
    }
}

#endif
