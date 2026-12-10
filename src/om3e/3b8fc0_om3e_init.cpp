// Recovered from om3e.cpp: om3e_init at 0x3b8fc0, 200 bytes.
// exact

#ifndef RECOVERED_OM3E_INIT_CPP
#define RECOVERED_OM3E_INIT_CPP

// om3e_init (0x3b8fc0): tints every part of the model with the colour of
// its variant.

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x6a];
    unsigned short mJnt_num;            // +0x6a

    void set_parts_base_color(unsigned int, unsigned int, unsigned int, unsigned int);
};

class classMODEL : public classMODEL_BASE {
public:
    void parts_disp_change(int, int);
};

struct OM3E_COLOR {
    unsigned int m0;
    unsigned int mRgb;
    unsigned int m8;
    unsigned int mC;
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;                // +0x15
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char mFree0;               // +0x18
    unsigned char _pad_19[0x50 - 0x19];
    classMODEL mModel;                  // +0x50
    unsigned char _pad_c0[0x270 - 0x50 - sizeof(classMODEL)];
    short mTimer0;                      // +0x270
    unsigned char _pad_272[0x304 - 0x272];
    short mWeight;                      // +0x304
};

extern OM3E_COLOR DAT_00484940[];

void om3e_init(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;
    int i;

    pMod->parts_disp_change(0, 21);
    for (i = 0; i < pMod->mJnt_num; i++) {
        unsigned int rgb = DAT_00484940[pOm->mFree0].mRgb;
        pMod->set_parts_base_color(i, rgb & 0xff, (rgb >> 8) & 0xff, (rgb >> 16) & 0xff);
    }
    pOm->mRno0 = 1;
    pOm->mRno1 = 1;
    pOm->mRno2 = 0;
    pOm->mRno3 = 0;
    pOm->mTimer0 = 0;
    pOm->mWeight = 10;
}

#endif
