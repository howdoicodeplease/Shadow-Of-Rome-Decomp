// Recovered from c_palselect_task.cpp: move_start_menu at 0x32afa0, 460 bytes.
// PAL select start menu, int old cursor

// classPALSELECT_TASK::move_start_menu at 0x32afa0, 460 bytes.

#ifndef RECOVERED_MOVE_START_MENU_CPP
#define RECOVERED_MOVE_START_MENU_CPP

class classFADE_TASK {
public:
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char c, unsigned int col);
    unsigned int fade_check();
};

class classPAD {
public:
    int input_data(int now, unsigned int min, unsigned int max, int a, int b, int c, unsigned char d, unsigned int e);
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;              // +0x00
    unsigned char mRno1;              // +0x01
    unsigned char mRno2;              // +0x02
    unsigned char mRno3;              // +0x03
    char pad4[0x13 - 4];
    signed char mCsr;                 // +0x13
    char pad14[0x20 - 0x14];
    unsigned int mTrg;                // +0x20
    void move_start_menu();
};

extern classFADE_TASK DAT_00503b40;
extern classPAD DAT_004bc400;

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void classPALSELECT_TASK::move_start_menu()
{
    int old;

    switch (mRno2) {
    case 0:
        mRno2++;
        break;
    case 1:
        if (mTrg & 2) {
            se_call(0x6000400, 0xffff, 0, 0, 0, 0);
            mRno0 = 1;
            mRno1 = 1;
            mRno2 = 0;
            mRno3 = 0;
        } else if (mTrg & 1) {
            se_call(0x4000400, 0xffff, 0, 0, 0, 0);
            if (mCsr == 0) {
                mRno2++;
                DAT_00503b40.fade_out(30, 0, 0, 255, 0xfffffd);
            } else {
                mRno0 = 1;
                mRno1 = 2;
                mRno2 = 0;
                mRno3 = 0;
            }
        } else {
            old = mCsr;
            mCsr = DAT_004bc400.input_data(old, 4, 8, 1, 0, 1, 0, 0);
            if (old != mCsr) {
                se_call(0x3000400, 0xffff, 0, 0, 0, 0);
            }
        }
        break;
    case 2:
        if (!DAT_00503b40.fade_check()) {
            mRno0 = 1;
            mRno1 = 4;
            mRno2 = 0;
            mRno3 = 0;
        }
        break;
    }
}

#endif
