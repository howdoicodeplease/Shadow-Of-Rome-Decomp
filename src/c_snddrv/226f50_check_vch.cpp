// Recovered from c_snddrv.cpp: check_vch at 0x226f50, 248 bytes.
// group1 clean C

#ifndef RECOVERED_CHECK_VCH_CPP
#define RECOVERED_CHECK_VCH_CPP

// Recovered from c_snddrv.cpp: check_vch at 0x226f50, 248 bytes.
// Per voice channel: counts down its timer (0 and 0xff are left alone) and
// marks it busy if its core's status mask still has it keyed on, otherwise
// frees it (clears the SE id and serial). Core 0 has channels 0-23, core 1
// channels 24-47. Returns 1.

struct SE_ID {
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
};

struct SND_VCH {
    SE_ID mId;                      // +0x00
    int mSerial;                    // +0x04
    unsigned char _pad_8[0xf - 0x8];
    unsigned char mBusy;            // +0x0f
    unsigned char _pad_10[0x25 - 0x10];
    unsigned char mTimer;           // +0x25
    unsigned char _pad_26[0x40 - 0x26];
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x23a0];
    SND_VCH mVch[48];               // +0x23a0
    unsigned char _pad_2fa0[0x31cc - 0x2fa0];
    unsigned int mStatus[2];        // +0x31cc
    unsigned int check_vch();
};

unsigned int classSNDDRV::check_vch()
{
    unsigned int i;
    int t;

    for (i = 0; i < 24; i++) {
        t = mVch[i].mTimer;
        if (t != 0 && (unsigned char)t != 0xff) {
            mVch[i].mTimer = t - 1;
        }
        if (mStatus[0] & (1 << i)) {
            mVch[i].mBusy = 1;
        } else {
            mVch[i].mBusy = 0;
            mVch[i].mSerial = 0;
            mVch[i].mId.m0 = 0;
            mVch[i].mId.m1 = 0;
            mVch[i].mId.m2 = 0;
            mVch[i].mId.m3 = 0;
        }
    }
    do {
        t = mVch[i].mTimer;
        if (t != 0 && (unsigned char)t != 0xff) {
            mVch[i].mTimer = t - 1;
        }
        if (mStatus[1] & (1 << (i - 24))) {
            mVch[i].mBusy = 1;
        } else {
            mVch[i].mBusy = 0;
            mVch[i].mSerial = 0;
            mVch[i].mId.m0 = 0;
            mVch[i].mId.m1 = 0;
            mVch[i].mId.m2 = 0;
            mVch[i].mId.m3 = 0;
        }
        i++;
    } while (i < 48);
    return 1;
}

#endif
