// Recovered from om36.cpp: om36_down at 0x3c73b0, 556 bytes.
// group3 clean C

#ifndef RECOVERED_OM36_DOWN_CPP
#define RECOVERED_OM36_DOWN_CPP

struct _JNT_WK {
    char pad0[0xc0];
    short mRot_y;
};

struct OM_JNT {
    char pad0[0xe0];
    _JNT_WK mJnt1;
};

class classMODEL_BASE {
public:
    char pad0[0x40];
    float mPos[4];
    char pad1[0x80 - 0x50];
    OM_JNT *mpJnt;
};

struct OM36_FREE {
    unsigned char _pad_0[0x8];
    int mRot;
    int mSpd;
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x38];
    classMODEL_BASE mModel;
    unsigned char _pad_d4[0x28c - 0xd4];
    unsigned int m28c;
    unsigned char _pad_290[0x4cd - 0x290];
    unsigned char m4cd;
    unsigned char _pad_4ce[0x780 - 0x4ce];
    OM36_FREE mFree;
};

extern unsigned int DAT_00552238;
extern unsigned int DAT_00552240;
extern "C" void Om_jnt_make_matrix__FP7_JNT_WK(_JNT_WK *);
extern "C" void Set_tbl_efc__FUsUsUi(unsigned short, unsigned short, unsigned int);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void om36_down(classOM *pOm)
{
    classMODEL_BASE *pMdl = &pOm->mModel;
    OM36_FREE *pOf = &pOm->mFree;

    pOm->mFree.mSpd += 0x6300;
    pOm->mFree.mRot += pOm->mFree.mSpd;
    pOm->mModel.mpJnt->mJnt1.mRot_y = (pOm->mFree.mRot >> 16) & 0xfff;
    pOm->m4cd = 1;
    switch (pOm->mRno3) {
    case 0:
        if (pOf->mRot >= 0x2db0000) {
            pMdl->mpJnt->mJnt1.mRot_y = 0x2db;
            pOf->mRot = 0x2db0000;
            pOf->mSpd = -(pOf->mSpd / 3);
            DAT_00552238 |= 0x20;
            pOm->mRno3++;
            se_call__FUiUiPfUiScUc(0x3360b00, (unsigned int)pOm, pOm->mModel.mPos, 0, 0, 0);
            Set_tbl_efc__FUsUsUi(69, 0, 0x100000);
        }
        break;
    case 1:
        if (pOf->mRot >= 0x4000000) {
            pMdl->mpJnt->mJnt1.mRot_y = 0x400;
            pOf->mRot = 0x4000000;
            pOf->mSpd = -(pOf->mSpd / 3);
            pOm->mRno3++;
            se_call__FUiUiPfUiScUc(0x2360b00, (unsigned int)pOm, pOm->mModel.mPos, 0, 0, 0);
            Set_tbl_efc__FUsUsUi(69, 5, 0x100000);
        }
        break;
    case 2:
        if (pOf->mRot >= 0x4000000) {
            pMdl->mpJnt->mJnt1.mRot_y = 0x400;
            pOf->mRot = 0x4000000;
            pOm->m28c |= 1;
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
            Set_tbl_efc__FUsUsUi(69, 6, 0x100000);
            DAT_00552240 |= 0x80;
        }
        break;
    }
    Om_jnt_make_matrix__FP7_JNT_WK(&pMdl->mpJnt->mJnt1);
}

#endif
