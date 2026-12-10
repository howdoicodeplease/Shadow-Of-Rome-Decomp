// Recovered from c_saveload.cpp: result_error_check at 0x33f360, 392 bytes.
// exact; ternary written (x != 1) ? a : b

#ifndef RECOVERED_RESULT_ERROR_CHECK_CPP
#define RECOVERED_RESULT_ERROR_CHECK_CPP

// classSAVELOAD::result_error_check (0x33f360): maps the memory card
// result of the current port to an error message number.

struct MC_PORT_INFO {
    int mStatus;                        // +0x00
    int m4;                             // +0x04
    int mResult;                        // +0x08
    unsigned char _pad_c[116 - 12];
};

class classSAVELOAD {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mRno4;
    unsigned char m5;
    unsigned char mMode;                // +0x06
    signed char mPort;                  // +0x07
    unsigned char _pad_8[2];
    unsigned char mErr;                 // +0x0a
    unsigned char _pad_b[0x12 - 0xb];
    short m12;                          // +0x12
    short mMess_no;                     // +0x14

    int result_error_check();
};

extern MC_PORT_INFO DAT_004be7d8[];

int classSAVELOAD::result_error_check()
{
    int result;

    result = DAT_004be7d8[mPort].mResult;
    if (DAT_004be7d8[mPort].mStatus != 2)
        result = -5;
    if (result == -1)
        return 0;
    if (result < 0) {
        mRno4 = 0;
        mRno3 = 0;
        mRno2 = 0;
        mErr = 1;
        if (m12 && (result < -10 || result == -5)) {
            mMess_no = 7;
            return -1;
        }
        if (result < -10) {
            mMess_no = 1;
            return -1;
        }
        switch (result) {
        case -2:
            mMess_no = (mMode != 1) ? 2 : 4;
            break;
        case -3:
            mMess_no = (mMode != 1) ? 6 : 4;
            break;
        case -4:
            mMess_no = 3;
            break;
        case -5:
            mMess_no = 1;
            break;
        case -6:
            mMess_no = 5;
            break;
        }
        return -1;
    }
    return 0;
}

#endif
