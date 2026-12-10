// Recovered from c_snddrv.cpp: auto_delay_system at 0x226b30, 656 bytes.
// small clean C

// classSNDDRV::auto_delay_system  0x226b30  (656 bytes)
// Runs the four automatic sound delays (echo repeats). An active delay first
// waits out its wait count, then requests its sound again at its volume
// scaled by the current rate (percent) and steps to the next repeat of its
// table: the delay ends after four repeats or at a zero rate.

#ifndef RECOVERED_AUTO_DELAY_SYSTEM_CPP
#define RECOVERED_AUTO_DELAY_SYSTEM_CPP

struct AUTO_DELAY_WORK {
    unsigned int mSe_no;                // +0x0
    unsigned int mBank;                 // +0x4
    unsigned int mVol;                  // +0x8  (L << 16 | R)
    unsigned char mType;                // +0xc
    unsigned char mCnt;                 // +0xd
    unsigned char mRate;                // +0xe
    unsigned char mWait;                // +0xf
};

struct AUTO_DELAY_TBL {
    unsigned char mRate[4];
    signed char mWait[4];
};

class classSNDDRV {
public:
    unsigned char _pad_0[0x2f90];
    AUTO_DELAY_WORK mAuto_delay[4];     // +0x2f90
    void auto_delay_system();
    void se_req(unsigned int, unsigned int, float *, unsigned int, signed char, signed char, unsigned int);
};

extern AUTO_DELAY_TBL DAT_004b0d58[] __attribute__((section(".sdata")));

void classSNDDRV::auto_delay_system()
{
    AUTO_DELAY_WORK *pDelay;
    unsigned int cnt0;
    unsigned int vol_L;
    unsigned int vol_R;

    pDelay = mAuto_delay;
    for (cnt0 = 0; cnt0 < 4; cnt0++, pDelay++) {
        if (pDelay->mSe_no) {
            if (pDelay->mWait == 0) {
                vol_L = (pDelay->mVol >> 16) & 0xffff;
                vol_R = pDelay->mVol & 0xffff;
                vol_L = (unsigned int)(vol_L / 100.0f * (unsigned int)pDelay->mRate);
                vol_R = (unsigned int)(vol_R / 100.0f * (unsigned int)pDelay->mRate);
                vol_L = (vol_L << 16) | vol_R;
                se_req(pDelay->mSe_no, pDelay->mBank, 0, 544, pDelay->mCnt + 1, 0, vol_L);
                pDelay->mCnt++;
                if (pDelay->mCnt == 4) {
                    pDelay->mSe_no = 0;
                    return;
                }
                pDelay->mRate = DAT_004b0d58[pDelay->mType].mRate[pDelay->mCnt];
                pDelay->mWait = DAT_004b0d58[pDelay->mType].mWait[pDelay->mCnt];
                if (!pDelay->mRate) {
                    pDelay->mSe_no = 0;
                    return;
                }
            } else {
                pDelay->mWait--;
            }
        }
    }
}

#endif
