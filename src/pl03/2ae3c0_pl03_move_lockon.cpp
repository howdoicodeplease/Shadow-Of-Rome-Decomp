// Recovered from pl03.cpp: pl03_move_lockon at 0x2ae3c0, 812 bytes.
// group3 clean C

#ifndef RECOVERED_PL03_MOVE_LOCKON_CPP
#define RECOVERED_PL03_MOVE_LOCKON_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x68];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x12];
    short mDir;                     // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x20];
    unsigned int m240;              // +0x240
    unsigned char _pad_244[0x510 - 0x244];
    float mMotion_rate;             // +0x510
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[4];
    classCHARACTER *mpWeapon;       // +0x51c
};

extern unsigned int DAT_005233a4;
extern "C" int Dir_diff_get__Fii(int, int);
extern "C" int Dir_get__Fffff(float, float, float, float);
extern "C" void com_motion_rate_set__14classCHARACTERFfUi(classPLAYER *, float, unsigned int);
extern "C" unsigned int frame_no_get__18classMOTION_SPLINEFUi(classMOTION_SPLINE *, unsigned int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl03_move_lockon(classPLAYER *pPl)
{
    classCHARACTER *pWep = pPl->mpWeapon;
    int dir;
    int diff;
    unsigned int mot0;
    unsigned int mot1;

    DAT_005233a4 = 0;
    if (pPl->mpTarget) dir = (short)Dir_get__Fffff(pPl->mPos[0], pPl->mPos[2], pPl->mpTarget->mPos[0], pPl->mpTarget->mPos[2]);
    else dir = pPl->mDir;
    diff = Dir_diff_get__Fii(pPl->mDir, dir);
    if (!pPl->mRno3 || (pPl->mRno3 == 1 && diff > 0) || (pPl->mRno3 == 2 && diff < 0)) {
        pPl->mRno2 = 0;
        if (diff < 0) pPl->mRno3 = 1;
        else pPl->mRno3 = 2;
    }
    switch (pPl->mRno2) {
    case 0:
        if (pWep) {
            switch (pWep->mId) {
            case 18:
            case 225:
                if (diff > 0) diff -= 64;
                else diff += 64;
                break;
            }
            switch (pPl->mRno3) {
            case 1:
                mot0 = 16;
                mot1 = 17;
                pPl->mRno2++;
                break;
            case 2:
                mot0 = 20;
                mot1 = 21;
                pPl->mRno2++;
                break;
            case 3:
                if (diff < 0) {
                    mot0 = 18;
                    mot1 = 19;
                    pPl->mRno3 = 1;
                } else {
                    mot0 = 22;
                    mot1 = 23;
                    pPl->mRno3 = 2;
                }
                pPl->mRno2 += 2;
                break;
            }
        } else {
            pPl->mRno2 += 3;
            mot0 = 0;
            mot1 = 0;
        }
        pPl->mpMotion->set(mot0 | 0x500, 0x40050);
        if (mot0 != mot1)
            pPl->mpMotion->set(mot1 | 0x500 | frame_no_get__18classMOTION_SPLINEFUi(pPl->mpMotion, 0) << 16, 0x40402);
    case 1:
        if (pPl->mpMotion->end_check(0)) {
            pPl->mRno2 = 0;
            pPl->mRno3 = 3;
        }
    case 2:
        if (pWep) {
            short d = diff;
            d = ABS(d);
            if (d < 512) d = 512;
            if (d > 1536) d = 1536;
            short e = d - 512;
            pPl->mMotion_rate = (float)ABS(e) / 1024.0f;
            com_motion_rate_set__14classCHARACTERFfUi(pPl, pPl->mMotion_rate, 2);
        }
        break;
    case 3:
        break;
    }
    pPl->m240 = 0;
    pPl->mCondition |= 0x40;
    return 0;
}

#endif
