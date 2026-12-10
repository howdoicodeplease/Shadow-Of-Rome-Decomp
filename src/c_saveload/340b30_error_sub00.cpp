// Recovered from c_saveload.cpp: error_sub00 at 0x340b30, 704 bytes.
// group2: saveload error step, sibling of error_sub06

// classSAVELOAD::error_sub00 at 0x340b30, 704 bytes.

#ifndef RECOVERED_ERROR_SUB00_CPP
#define RECOVERED_ERROR_SUB00_CPP

class classMESSAGE {
public:
    int set(short, unsigned char, unsigned int);
};

struct MC_PORT_INFO {
    int mStat;                      // +0x0
    unsigned char _pad_4[116 - 4];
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
    unsigned char _pad_b;
    unsigned char mCard0;               // +0x0c
    unsigned char mCard1;               // +0x0d
    unsigned char _pad_e[0x12 - 0xe];
    short m12;                          // +0x12
    short mMess_no;                     // +0x14
    short mTimer;                       // +0x16

    void error_sub00();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern MC_PORT_INFO DAT_004be838[];

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classSAVELOAD::error_sub00()
{
    switch (mRno4) {
    case 0:
        if (mTimer)
            break;
        mRno4++;
        m12 = 0;
        if (mMode) {
            if (mPort == 0) {
                mTimer = 100;
                DAT_004f0830.set(33, DAT_0055140f ? 5 : 2, 0);
            } else {
                mTimer = 100;
                DAT_004f0830.set(34, DAT_0055140f ? 5 : 2, 0);
            }
        } else if ((mCard0 & 1) && (mCard1 & 1)) {
            mTimer = 100;
            DAT_004f0830.set(1, DAT_0055140f ? 5 : 2, 0);
        } else if (mPort == 0) {
            mTimer = 100;
            DAT_004f0830.set(33, DAT_0055140f ? 5 : 2, 0);
        } else {
            mTimer = 100;
            DAT_004f0830.set(34, DAT_0055140f ? 5 : 2, 0);
        }
        se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
        break;
    case 1:
        if (mMode) {
            if (DAT_004be838[mPort].mStat == 1) {
                mRno1 = 0;
                mErr = 0;
                mRno4 = 0;
                mRno3 = 0;
                mRno2 = 0;
                break;
            }
            if (mTimer)
                break;
            mRno1 = 0;
            mRno2 = 3;
            mErr = 0;
            mRno4 = 0;
            mRno3 = 0;
        } else {
            if (mTimer)
                break;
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
