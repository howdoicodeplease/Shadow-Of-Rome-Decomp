// Recovered from c_palselect_task.cpp: move_pos_adjust at 0x32acd0, 712 bytes.
// group3 clean C

#ifndef RECOVERED_MOVE_POS_ADJUST_CPP
#define RECOVERED_MOVE_POS_ADJUST_CPP

// classPALSELECT_TASK::move_pos_adjust at 0x32acd0, 712 bytes.
// Screen-position adjust page of the 50/60 Hz select screen: confirm keeps
// the new offsets, cancel restores them, reset zeroes them, and the
// directions move the picture by 2 within -8..8.

class classCONFIGDATA {
public:
    char pad0[5];
    signed char mPos_x;               // +0x05
    signed char mPos_y;               // +0x06
    void config_update();
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;              // +0x00
    unsigned char mRno1;              // +0x01
    unsigned char mRno2;              // +0x02
    unsigned char mRno3;              // +0x03
    char pad4[0x14 - 4];
    signed char mPos_x;               // +0x14
    signed char mPos_y;               // +0x15
    char pad16[0x20 - 0x16];
    unsigned int mTrg;                // +0x20
    void move_pos_adjust();
};

extern classCONFIGDATA DAT_00551400;

void se_call(unsigned int id, unsigned int obj, float *pos, unsigned int a, signed char b, unsigned char c);

void classPALSELECT_TASK::move_pos_adjust()
{
    switch (mRno2) {
    case 0:
        mRno2++;
        break;
    case 1:
        if (mTrg & 1) {
            mRno0 = 1;
            mRno1 = 2;
            mRno2 = 0;
            mRno3 = 0;
            se_call(0x4000400, 0xffff, 0, 0, 0, 0);
            mPos_x = DAT_00551400.mPos_x;
            mPos_y = DAT_00551400.mPos_y;
            break;
        }
        if (mTrg & 2) {
            mRno0 = 1;
            mRno1 = 2;
            mRno2 = 0;
            mRno3 = 0;
            se_call(0x6000400, 0xffff, 0, 0, 0, 0);
            DAT_00551400.mPos_x = mPos_x;
            DAT_00551400.mPos_y = mPos_y;
            DAT_00551400.config_update();
            break;
        }
        if (mTrg & 0x40000) {
            DAT_00551400.mPos_x = 0;
            DAT_00551400.mPos_y = 0;
            break;
        }
        if (mTrg & 0x30) {
            if (mTrg & 0x20) {
                if (DAT_00551400.mPos_y > -8) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    DAT_00551400.mPos_y -= 2;
                }
            } else {
                if (DAT_00551400.mPos_y < 8) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    DAT_00551400.mPos_y += 2;
                }
            }
            DAT_00551400.mPos_y &= ~1;
        }
        if (mTrg & 0xc) {
            if (mTrg & 8) {
                if (DAT_00551400.mPos_x > -8) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    DAT_00551400.mPos_x -= 2;
                }
            } else {
                if (DAT_00551400.mPos_x < 8) {
                    se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
                    DAT_00551400.mPos_x += 2;
                }
            }
            DAT_00551400.mPos_x &= ~1;
        }
        DAT_00551400.config_update();
        break;
    }
}

#endif
