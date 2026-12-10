// Recovered from c_palselect_task.cpp: move_freq_test at 0x32b490, 360 bytes.
// classPALSELECT_TASK::move_freq_test: volatile freq global

#ifndef RECOVERED_MOVE_FREQ_TEST_CPP
#define RECOVERED_MOVE_FREQ_TEST_CPP

class classSYSTEM {
public:
    void change_display_mode(int);
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad4[0x16 - 4];
    unsigned char mFreq;
    char pad17[0x1a - 0x17];
    unsigned char m1a;
    char pad1b;
    short mTimer;
    char pad1e[2];
    unsigned int mTrg;
    void move_freq_test();
};

extern classSYSTEM DAT_004ea140;
extern volatile unsigned char DAT_00551402;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classPALSELECT_TASK::move_freq_test()
{
    switch (mRno2) {
    case 0:
        mRno2++;
        mTimer = 900;
        m1a = 0;
        DAT_00551402 = 1;
        DAT_004ea140.change_display_mode(DAT_00551402);
        break;
    case 1:
        if (mTimer-- <= 0 || (mTrg & 2)) {
            mRno2++;
            se_call(0x6000400, 0xffff, 0, 0, 0, 0);
            m1a = 0;
            mFreq = 2;
        } else if (mTrg & 1) {
            mRno2++;
            se_call(0x4000400, 0xffff, 0, 0, 0, 0);
            m1a = 0;
            mFreq = 1;
        }
        break;
    case 2:
        mRno0 = 1;
        mRno1 = 2;
        mRno2 = 0;
        mRno3 = 0;
        DAT_00551402 = mFreq;
        DAT_004ea140.change_display_mode(DAT_00551402);
        m1a = 0;
        break;
    }
}

#endif
