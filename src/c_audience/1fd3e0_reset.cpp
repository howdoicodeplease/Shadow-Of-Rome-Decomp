// Recovered from c_audience.cpp: reset at 0x1fd3e0, 252 bytes.
// classAUDIENCE::reset

#ifndef RECOVERED_RESET_CPP
#define RECOVERED_RESET_CPP

// classAUDIENCE::reset at 0x1fd3e0 (252 bytes, c_audience.cpp).

class classCOCKPIT;

class classAUDIENCE {
public:
    unsigned char _pad_0[3152];
    unsigned char mLevel;      // +0xc50
    unsigned char mLevel_next; // +0xc51
    unsigned char _pad_c52[2];
    unsigned char mMode;       // +0xc54
    unsigned char _pad_c55[1];
    short mTimer;              // +0xc56
    unsigned char _pad_c58[0xc98 - 0xc58];
    int mSalvo;                // +0xc98
    int mSalvo_max;            // +0xc9c
    int mPoint;                // +0xca0
    int mTotal;                // +0xca4
    int reset(int type);
};

extern int DAT_00552660;
extern int DAT_00552664;
extern unsigned char DAT_004ff610[];

extern "C" void salvo_disp_init(classCOCKPIT *, int, int, int);

int classAUDIENCE::reset(int type)
{
    int lv;

    if (type == 0) {
        mPoint = 0;
        mLevel_next = 1;
        mLevel = 1;
        mSalvo = mLevel * mSalvo_max / 4;
        mMode = 0;
    } else {
        mPoint = DAT_00552660;
        lv = (mSalvo_max > mPoint) ? mPoint * 5 / mSalvo_max : 4;
        mLevel_next = lv;
        mLevel = lv;
        if (mMode == 3 || mMode == 4)
            mTimer = 20;
    }
    mTotal = DAT_00552664 + mPoint;
    salvo_disp_init((classCOCKPIT *)DAT_004ff610, mSalvo_max, mLevel * mSalvo_max / 4, type);
    return 0;
}

#endif
