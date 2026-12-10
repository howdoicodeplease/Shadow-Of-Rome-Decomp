// Recovered from c_audience.cpp: blur_reset at 0x1fc100, 236 bytes.
// blur_reset matched (group2)

#ifndef RECOVERED_BLUR_RESET_CPP
#define RECOVERED_BLUR_RESET_CPP

// classAUDIENCE::blur_reset at 0x1fc100 (c_audience.cpp).

class classSCREFC;
struct SCREFC_HDR;
enum SCREFC_ID { SCREFC_ID_6 = 6 };

struct SCREFC_ANTI_FLICKER {
    unsigned char _pad_0[8];
    int m8;                        // +0x8
    unsigned char _pad_c[4];
    unsigned int mColor;           // +0x10
    int mX0;                       // +0x14
    int mY0;                       // +0x18
    int mX1;                       // +0x1c
    int mY1;                       // +0x20
};

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc52];
    unsigned char mBlur_flag;      // +0xc52
    int blur_reset(void);
};

extern classSCREFC DAT_00547280;
extern SCREFC_ANTI_FLICKER DAT_004ff530;

extern "C" SCREFC_HDR * get_effect(classSCREFC *, SCREFC_ID, SCREFC_HDR *);

int classAUDIENCE::blur_reset(void)
{
    SCREFC_ANTI_FLICKER * pEfc;
    SCREFC_ANTI_FLICKER * pEfc2;

    pEfc = (SCREFC_ANTI_FLICKER *)get_effect(&DAT_00547280, SCREFC_ID_6, 0);
    if (pEfc && mBlur_flag == 1) {
        mBlur_flag = 0;
        pEfc2 = &DAT_004ff530;
        if (pEfc2) {
            if (pEfc2->mY0 == 60 && pEfc2->mY1 == -60 && pEfc2->mX0 == 80 && pEfc2->mX1 == -80) {
                pEfc2->mY0 = 0;
                pEfc2->mY1 = 0;
                pEfc2->mX0 = 0;
                pEfc2->mX1 = 0;
                pEfc2->mColor = 0x18808080;
            }
            pEfc->mY0 = pEfc2->mY0;
            pEfc->mY1 = pEfc2->mY1;
            pEfc->mX0 = pEfc2->mX0;
            pEfc->mX1 = pEfc2->mX1;
            pEfc->mColor = pEfc2->mColor;
            pEfc->m8 = 0;
        }
    }
    return 0;
}

#endif
