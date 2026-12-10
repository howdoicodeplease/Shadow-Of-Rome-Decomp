// Recovered from om4d.cpp: om4d_down at 0x3c87b0, 268 bytes.

// Recovered from om4d.cpp: om4d_down at 0x3c87b0, 268 bytes.
// Falling object: accelerates the fall angle and applies it to the model's
// joint; when the angle passes -0x4000000 it is clamped and the object
// bounces once at a third of its speed, then settles into the next state.
// Rebuilds the joint matrix every frame.

#ifndef RECOVERED_OM4D_DOWN_CPP
#define RECOVERED_OM4D_DOWN_CPP

struct _JNT_WK {
    unsigned char _pad_0[0xc0];
    short mRot_x;               // +0xc0
    unsigned char _pad_c2[0xe0 - 0xc2];
};

class classMODEL {
public:
    unsigned char _pad_0[0x80];
    _JNT_WK *mpJnt;             // +0x80
};

struct OM4D_FREE {
    int m0;
    int m4;
    int mAng;                   // +0x8
    int mSpd;                   // +0xc
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char _pad_18[0x50 - 0x18];
    classMODEL mModel; // +0x50
    unsigned char _pad_d4[0x4cd - 0xd4];
    signed char mMuteki_flag; // +0x4cd
    unsigned char _pad_4ce[0x780 - 0x4ce];
    unsigned char mOm_free[32]; // +0x780
};

void Om_jnt_make_matrix(_JNT_WK *pJnt);

void om4d_down(classOM *pOm)
{
    classMODEL *pMod = &pOm->mModel;
    OM4D_FREE *pOf = (OM4D_FREE *)pOm->mOm_free;

    pOf->mSpd -= 25344;
    pOf->mAng += pOf->mSpd;
    pMod->mpJnt[1].mRot_x = (pOf->mAng >> 16) & 0xfff;
    pOm->mMuteki_flag = 1;
    switch (pOm->mRno3) {
    case 0:
        if (pOf->mAng <= -0x4000000) {
            pMod->mpJnt[1].mRot_x = -1024;
            pOf->mAng = -0x4000000;
            pOf->mSpd = -(pOf->mSpd / 3);
            pOm->mRno3++;
        }
        break;
    case 1:
        if (pOf->mAng <= -0x4000000) {
            pMod->mpJnt[1].mRot_x = -1024;
            pOf->mAng = -0x4000000;
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 2;
            pOm->mRno3 = 0;
        }
        break;
    }
    Om_jnt_make_matrix(&pMod->mpJnt[1]);
}

#endif
