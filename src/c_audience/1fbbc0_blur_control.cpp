// Recovered from c_audience.cpp: blur_control at 0x1fbbc0, 448 bytes.
// group2: classAUDIENCE::blur_control (ternary abs inline, single exit)

// classAUDIENCE::blur_control at 0x1fbbc0, 448 bytes.

#ifndef RECOVERED_BLUR_CONTROL_CPP
#define RECOVERED_BLUR_CONTROL_CPP

struct SCREFC_HDR;

struct SCREFC_ANTI_FLICKER {
    unsigned char _pad_0[8];
    int m8;                             // +0x08
    unsigned char _pad_c[4];
    unsigned int mRgba;                 // +0x10
    int mX0;                            // +0x14
    int mY0;                            // +0x18
    int mX1;                            // +0x1c
    int mY1;                            // +0x20
    unsigned char _pad_24[4];
};

class classSCREFC {
public:
    SCREFC_HDR *get_effect(int id, SCREFC_HDR *pHdr);
};

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc52];
    unsigned char mBlur_flag;           // +0xc52
    unsigned char mFlag;                // +0xc53
    unsigned char _pad_c54[6];
    short mBlur_timer;                  // +0xc5a
    int blur_control(void);
};

extern classSCREFC DAT_00547280;
extern SCREFC_ANTI_FLICKER DAT_004ff530;

extern "C" void *memcpy(void *, const void *, unsigned int);

static inline int iabs(int x)
{
    return x < 0 ? -x : x;
}

int classAUDIENCE::blur_control(void)
{
    SCREFC_ANTI_FLICKER *pEfc;
    SCREFC_ANTI_FLICKER *pEfc2;

    pEfc = (SCREFC_ANTI_FLICKER *)DAT_00547280.get_effect(6, 0);
    if (pEfc) {
        if (mFlag & 4) {
            if (!mBlur_flag)
                mBlur_timer = 64;
        }
        if (mBlur_timer != 0) {
        if (!mBlur_flag) {
            mBlur_flag = 1;
            pEfc2 = &DAT_004ff530;
            if (pEfc2) {
                memcpy(pEfc2, pEfc, 40);
                pEfc->mY0 = 60;
                pEfc->mY1 = -60;
                pEfc->mX0 = 80;
                pEfc->mX1 = -80;
            }
        }
        pEfc->mRgba = ((32 - iabs(32 - mBlur_timer)) << 25) | 0x909090;
        mBlur_timer--;
        if (mBlur_timer == 0 && mBlur_flag == 1) {
            mBlur_flag = 0;
            pEfc2 = &DAT_004ff530;
            if (pEfc2) {
                if (pEfc2->mY0 == 60 && pEfc2->mY1 == -60 && pEfc2->mX0 == 80 && pEfc2->mX1 == -80) {
                    pEfc2->mY0 = 0;
                    pEfc2->mY1 = 0;
                    pEfc2->mX0 = 0;
                    pEfc2->mX1 = 0;
                    pEfc2->mRgba = 0x18808080;
                }
                pEfc->mY0 = pEfc2->mY0;
                pEfc->mY1 = pEfc2->mY1;
                pEfc->mX0 = pEfc2->mX0;
                pEfc->mX1 = pEfc2->mX1;
                pEfc->mRgba = pEfc2->mRgba;
            }
        }
        pEfc->m8 = 0;
        }
    }
    return 0;
}

#endif
