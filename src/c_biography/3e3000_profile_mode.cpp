// Recovered from c_biography.cpp: profile_mode at 0x3e3000, 1196 bytes.
// big10 clean C

#ifndef RECOVERED_PROFILE_MODE_CPP
#define RECOVERED_PROFILE_MODE_CPP

extern unsigned int DAT_004bd318;   // pad trigger bits
extern unsigned int DAT_004bd2fc;   // pad repeat bits
extern unsigned int DAT_005528b4;   // profiles seen

class classBIOGRAPHY {
public:
    unsigned char _pad_0[0xfad];
    unsigned char mFade_rno;        // +0xfad
    unsigned char mFade_mode;       // +0xfae
    unsigned char _pad_faf[0xfb9 - 0xfaf];
    unsigned char mFb9;             // +0xfb9
    unsigned char mFba;             // +0xfba
    unsigned char mFbb;             // +0xfbb
    int mFbc;                       // +0xfbc
    int mFc0;                       // +0xfc0
    unsigned char _pad_fc4[2];
    unsigned char mNum;             // +0xfc6
    unsigned char mPage;            // +0xfc7
    signed char mCursor;            // +0xfc8
    signed char mCursor_old;        // +0xfc9
    signed char mDisp;              // +0xfca
    unsigned char _pad_fcb;
    unsigned char mPage_num[1];     // +0xfcc

    void profile_mode();
};

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void classBIOGRAPHY::profile_mode()
{
    unsigned int trg;
    unsigned int rep;
    float rate;

    trg = DAT_004bd318;
    rep = DAT_004bd2fc;
    switch (mFade_mode) {
    case 0:
        mFb9++;
        rate = (float)(16 - mFb9) / 16.0f;
        rate *= rate;
        rate *= rate;
        mFbc = (int)(512.0f * rate);
        mFc0 = 0;
        if (mFb9 >= 16) {
            mFbc = 0;
            mPage = 1;
            mFba = 8;
            mFbb = 8;
            mFade_mode = 3;
        }
        break;
    case 1:
    case 2:
        mFb9++;
        rate = (float)(16 - mFb9) / 16.0f;
        rate *= rate;
        rate *= rate;
        mFbc = (int)(-512.0f * rate);
        mFc0 = 0;
        if (mFb9 >= 16) {
            mFbc = 0;
            mPage = 1;
            mFba = 8;
            mFbb = 8;
            mFade_mode = 3;
        }
        break;
    case 3:
        if (!(DAT_005528b4 & (1 << mCursor))) {
            DAT_005528b4 |= 1 << mCursor;
        }
        if (mFba < 80) {
            mFba += 2;
        } else {
            mFba = 80;
            mFade_mode = 4;
        }
    case 4:
        if (mFbb < 80) {
            mFbb += 2;
        } else {
            mFbb = 80;
        }
        if (trg & 2) {
            mFba = 0;
            mFbb = 0;
            mFade_rno = 0;
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        }
        if ((trg & 0x10) && mPage_num[mCursor] > 1) {
            if (mPage < mPage_num[mCursor]) {
                mPage++;
                mFba = 8;
                mFade_mode = 3;
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            } else {
                se_call(0x5000400, (unsigned int)this, 0, 0, 0, 0);
            }
            break;
        }
        if ((trg & 0x20) && mPage_num[mCursor] > 1) {
            if (mPage > 1) {
                mPage--;
                mFba = 8;
                mFade_mode = 3;
                se_call(0x3000400, (unsigned int)this, 0, 0, 0, 0);
            }
            break;
        }
        if (rep & 0x400) {
            mDisp--;
            if (mDisp < 0) {
                mDisp = 0;
            }
            mCursor_old = mCursor;
            mCursor--;
            if (mCursor < 0) {
                mCursor = mNum - 1;
                mDisp = (mNum >= 8 ? 8 : mNum) - 1;
            }
            mFbc = -512;
            mFc0 = 0;
            mFb9 = 0;
            mFba = 0;
            mFbb = 0;
            mFade_mode = 1;
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
            break;
        }
        if (rep & 0x800) {
            mDisp++;
            if (mDisp >= mNum) {
                mDisp = mNum - 1;
            }
            if (mDisp >= 8) {
                mDisp = 7;
            }
            mCursor_old = mCursor;
            mCursor++;
            if (mCursor >= mNum) {
                mCursor = 0;
                mDisp = 0;
            }
            mFbc = 512;
            mFc0 = 0;
            mFb9 = 0;
            mFba = 0;
            mFbb = 0;
            mFade_mode = 0;
            se_call(0x9000400, (unsigned int)this, 0, 0, 0, 0);
        }
        break;
    }
}

#endif
