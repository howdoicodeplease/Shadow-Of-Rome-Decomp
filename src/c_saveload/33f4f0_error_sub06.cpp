// Recovered from c_saveload.cpp: error_sub06 at 0x33f4f0, 768 bytes.
// group3 clean C

#ifndef RECOVERED_ERROR_SUB06_CPP
#define RECOVERED_ERROR_SUB06_CPP

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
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
    short mTimer;                       // +0x16

    void error_sub06();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

#define ERR_MESS(a, b)                                           mess = (mPort == 0) ? a : b;                                 if (mess == 31 || mess == 31)                                    mTimer = 70;                                             else                                                             mTimer = 100;                                            DAT_004f0830.set(mess, DAT_0055140f ? 5 : 2, 0)

void classSAVELOAD::error_sub06()
{
    int mess;

    switch (mRno4) {
    case 0:
        mRno4++;
        switch (m12) {
        case 1:
            ERR_MESS(73, 77);
            break;
        case 2:
            ERR_MESS(74, 78);
            break;
        case 3:
            ERR_MESS(44, 75);
            break;
        case 4:
            ERR_MESS(52, 76);
            break;
        }
        se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
        m12 = 0;
        break;
    case 1:
        if (mTimer)
            break;
        if (mMode) {
            mRno1 = 0;
            mRno2 = 3;
            mErr = 0;
            mRno4 = 0;
            mRno3 = 0;
        } else {
            mRno1 = 0;
            mRno2 = 4;
            mErr = 0;
            mRno4 = 0;
            mRno3 = 0;
            mTimer = 100;
            DAT_004f0830.set(100, DAT_0055140f ? 5 : 2, 0);
        }
        break;
    }
}

#endif
