// Recovered from wep_opt.cpp: wpa8_prog_01 at 0x26d3f0, 256 bytes.
// group1 clean C

#ifndef RECOVERED_WPA8_PROG_01_CPP
#define RECOVERED_WPA8_PROG_01_CPP

// Recovered from wep_opt.cpp: wpa8_prog_01 at 0x26d3f0, 256 bytes.
// Weapon a8, program 1: attaches to the owner's joint 2 at (0, 50, -250);
// once released, detaches keeping the world offset. Without an owner it
// falls (status 6).

class classMODEL_BASE {
public:
    unsigned char _pad_0[0x40];
    float mPos[4];                  // +0x40
    void jnt_parent_reset_all();
    void jnt_parent_set(unsigned char, classMODEL_BASE *, signed char, float, float, float);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x50];
    classMODEL_BASE mModel;         // +0x50
};

class classWEAPON {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno1;            // +0x16
    unsigned char mRno2;            // +0x17
    unsigned char _pad_18[0x1b - 0x18];
    unsigned char mFree0;           // +0x1b
    unsigned char _pad_1c[0x50 - 0x1c];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_a0[0x240 - 0xa0];
    float mOfs[4];                  // +0x240
    unsigned char _pad_250[0x270 - 0x250];
    short mTimer0;                  // +0x270
    unsigned char _pad_272[0x384 - 0x272];
    classOBJ_MODEL *mpOwner;        // +0x384
    unsigned char _pad_388[0x399 - 0x388];
    signed char mSub;               // +0x399
    unsigned char _pad_39a[0x4e1 - 0x39a];
    unsigned char m4e1;             // +0x4e1
    void status_set(int);
};

void wpa8_prog_01(classWEAPON *pWep)
{
    classMODEL_BASE *pModel = &pWep->mModel;

    if (pWep->mpOwner != 0) {
        switch (pWep->mRno1) {
        case 0:
            pWep->mRno1 = 1;
            pWep->mRno2 = 0;
            pModel->jnt_parent_set(0, &pWep->mpOwner->mModel, 2, 0.0f, 50.0f, -250.0f);
            pWep->m4e1 = 1;
            break;
        case 1:
            if (pWep->mFree0 != 0) {
                pWep->mSub = 10;
                pModel->jnt_parent_reset_all();
                pModel->mPos[0] += pWep->mOfs[0];
                pModel->mPos[1] += pWep->mOfs[1];
                pModel->mPos[2] += pWep->mOfs[2];
                pWep->mRno1 = 0;
                pWep->mRno2 = 0;
            }
            break;
        }
    } else {
        pWep->status_set(6);
    }
    pWep->mTimer0++;
}

#endif
