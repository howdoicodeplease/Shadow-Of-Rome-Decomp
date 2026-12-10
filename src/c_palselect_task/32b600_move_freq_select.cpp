// Recovered from c_palselect_task.cpp: move_freq_select at 0x32b600, 452 bytes.
// group2: classPALSELECT_TASK::move_freq_select

// classPALSELECT_TASK::move_freq_select at 0x32b600, 452 bytes.

#ifndef RECOVERED_MOVE_FREQ_SELECT_CPP
#define RECOVERED_MOVE_FREQ_SELECT_CPP

class classPAD {
public:
    int input_data(int no, unsigned int max, unsigned int dir, int type, int a, int b, unsigned char c, unsigned int d);
};

class classSYSTEM {
public:
    void change_display_mode(int mode);
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;                // +0x0
    unsigned char mRno1;                // +0x1
    unsigned char mRno2;                // +0x2
    unsigned char mRno3;                // +0x3
    unsigned char _pad_4[0x12 - 4];
    signed char mSel;                   // +0x12
    unsigned char _pad_13[3];
    unsigned char mFreq;                // +0x16
    unsigned char _pad_17[0x20 - 0x17];
    unsigned int mTrg;                  // +0x20
    void move_freq_select(void);
};

extern classPAD DAT_004bc400;
extern classSYSTEM DAT_004ea140;
extern unsigned char DAT_00551402;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classPALSELECT_TASK::move_freq_select(void)
{
    int old;

    switch (mRno2) {
    case 0:
        mRno2++;
        mFreq = DAT_00551402;
        break;
    case 1:
        if (mTrg & 1) {
            se_call(0x4000400, 0xffff, 0, 0, 0, 0);
            if (mSel == 0) {
                mRno0 = 1;
                mRno1 = 3;
                mRno2 = 0;
                mRno3 = 0;
            } else if (mSel == 3) {
                mRno0 = 1;
                mRno1 = 7;
                mRno2 = 0;
                mRno3 = 0;
            } else {
                DAT_00551402 = mSel == 1 ? 2 : 1;
                mFreq = DAT_00551402;
                DAT_004ea140.change_display_mode(DAT_00551402);
            }
        } else if (mTrg & 2) {
            se_call(0x6000400, 0xffff, 0, 0, 0, 0);
            mRno0 = 1;
            mRno1 = 6;
            mRno2 = 0;
            mRno3 = 0;
        } else {
            old = mSel;
            mSel = DAT_004bc400.input_data(old, 4, 8, 3, 0, 1, 0, 0);
            if (old != mSel)
                se_call(0x3000400, 0xffff, 0, 0, 0, 0);
        }
        break;
    }
}

#endif
