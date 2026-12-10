// Recovered from ctrl01.cpp: ctrl01_move_init at 0x29f460, 908 bytes.

#ifndef RECOVERED_CTRL01_MOVE_INIT_CPP
#define RECOVERED_CTRL01_MOVE_INIT_CPP

// Recovered from ctrl01.cpp: ctrl01_move_init at 0x29f460, 908 bytes.
// Sets up a chariot racer: creates its horses (one more than the team size
// in the low nibble of mFree0), the chariot itself (or reuses the shared one
// for slot 5 and up), and the driver, links them back to this controller,
// picks the lane-dependent speeds (lane 1 gets a random extra), clears the
// race state and records the start point on the race route.

#include "include/vu0.h"

class classWORK_MAN;
class classRACE_ROUTE;

class classOBJ {
public:
    unsigned char _pad_0[4];
    unsigned char mColor;           // +0x004
    unsigned char _pad_5[0xb];
    unsigned char mType;            // +0x010
    unsigned char _pad_11[7];
    unsigned char mNo;              // +0x018
    unsigned char mFlag19;          // +0x019
    signed char mLane;              // +0x01a
    unsigned char _pad_1b[0xb5];
    void *mpCtrl_d0;                // +0x0d0
    unsigned char _pad_d4[0x2b8];
    void *mpCtrl;                   // +0x38c
    sceVu0FVECTOR mPos;             // +0x390
    unsigned char _pad_3a0[0x3cc];
    classOBJ *mpSub;                // +0x76c
    unsigned char _pad_770[0x230];
    void *mpOwner;                  // +0x9a0
};

struct CTRL01_FREE;

class classCTRL {
public:
    unsigned char _pad_0[0x15];
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char _pad_1a[0x76];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x304];
    CTRL01_FREE *mpFree;            // +0x3a4
};

struct CTRL01_PARENT_FREE {
    unsigned char _pad_0[0x5f];
    signed char mMode;              // +0x5f
};

struct CTRL01_FREE {
    classCTRL *mpParent;            // +0x00
    classOBJ *mpChariot;            // +0x04
    classOBJ *mpHorse[2];           // +0x08
    classOBJ *mpDriver;             // +0x10
    unsigned char _pad_14[0x1b];
    signed char mLane;              // +0x2f
    int mSpd;                       // +0x30
    int mSpd_now;                   // +0x34
    int mSpd_max;                   // +0x38
    int mAcc;                       // +0x3c
    int mAcc_now;                   // +0x40
    unsigned char _pad_44[5];
    unsigned char m49;              // +0x49
    short m4a;                      // +0x4a
    unsigned char _pad_4c[4];
    unsigned char m50;              // +0x50
    unsigned char _pad_51[5];
    signed char m56;                // +0x56
    unsigned char _pad_57[2];
    unsigned char mColor;           // +0x59
    unsigned char m5a;              // +0x5a
    unsigned char _pad_5b;
    int m5c;                        // +0x5c
    int m60;                        // +0x60
    unsigned char _pad_64[4];
    int m68;                        // +0x68
    unsigned char m6c;              // +0x6c
    unsigned char m6d;              // +0x6d
    unsigned char m6e;              // +0x6e
    unsigned char m6f;              // +0x6f
    unsigned char m70;              // +0x70
    unsigned char m71;              // +0x71
    unsigned char m72;              // +0x72
    unsigned char m73;              // +0x73
    unsigned char m74;              // +0x74
    unsigned char m75;              // +0x75
    signed char m76;                // +0x76
    unsigned char _pad_77;
    unsigned char m78;              // +0x78
};

extern int DAT_004b1d10 __attribute__((section(".sdata")));
extern int DAT_004b1d14 __attribute__((section(".sdata")));
extern unsigned short DAT_004b0de8[] __attribute__((section(".sdata")));
extern short DAT_004b0df8[] __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classOBJ *DAT_004e6e60;
extern unsigned short DAT_0045b120[][4];
extern int DAT_0045b0e0[];
extern int DAT_0045b0f0[];
extern int DAT_0045b100[];
extern classRACE_ROUTE DAT_00545210;
extern unsigned int DAT_004ec270;

extern "C" classOBJ * malloc(classWORK_MAN *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void set_record_point(classRACE_ROUTE *);

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

void ctrl01_move_init(classCTRL * pCtrl)
{
    CTRL01_FREE *pFree;
    CTRL01_PARENT_FREE *pParent;
    int i;
    int cnt;

    i = 0;
    pFree = pCtrl->mpFree;
    pParent = (CTRL01_PARENT_FREE *)pFree->mpParent->mpFree;
    cnt = pCtrl->mFree0 & 0xf;
    for (; i < cnt + 1; i++) {
        pFree->mpHorse[i] = malloc(&DAT_004e69e0, 2, DAT_004b0de8[pFree->mLane], 0, 0);
        pFree->mpHorse[i]->mNo = cnt + i;
        pFree->mpHorse[i]->mColor = pFree->mColor;
        pFree->mpHorse[i]->mpOwner = pCtrl;
    }
    if ((pCtrl->mFree0 >> 4) > 4) {
        pFree->mpChariot = DAT_004e6e60;
        pFree->mpChariot->mpCtrl = pCtrl;
    } else {
        pFree->mpChariot = malloc(&DAT_004e69e0, 2, DAT_004b0df8[pFree->mLane], 0, 0);
        {
            classOBJ *p = pFree->mpChariot;
            p->mpCtrl = pCtrl;
            p->mType = pCtrl->mFree1;
        }
    }
    pFree->mpDriver = malloc(&DAT_004e69e0, 8, DAT_0045b120[cnt][pFree->mLane], 0, 0);
    pFree->mpDriver->mNo = cnt;
    if (pParent->mMode == 5) {
        pFree->mpDriver->mFlag19 = 1;
    } else {
        pFree->mpDriver->mFlag19 = 0;
    }
    pFree->mpDriver->mLane = pFree->mLane;
    pFree->mpDriver->mColor = pFree->mColor % 3;
    pFree->mpDriver->mpSub->mpCtrl_d0 = pCtrl;
    pFree->mAcc = DAT_0045b0e0[pFree->mLane];
    pFree->mAcc_now = pFree->mAcc;
    switch (pFree->mLane) {
    case 0:
    case 2:
    case 3:
        pFree->mSpd = DAT_0045b0f0[pFree->mLane];
        break;
    case 1:
        pFree->mSpd = DAT_0045b0f0[1] + (RAND() & 0x1ff);
        break;
    }
    pFree->mSpd_now = pFree->mSpd;
    pFree->mSpd_max = pFree->mSpd;
    pFree->m4a = DAT_0045b100[pFree->mLane];
    pFree->m56 = -16;
    pFree->m5c = 0;
    pFree->m60 = 0;
    pFree->m5a = 0;
    pFree->m68 = 0;
    pFree->m6c = RAND() & 0x1f;
    pFree->m6d = 0;
    pFree->m6e = 0;
    pFree->m6f = 0;
    pFree->m70 = 0;
    pFree->m71 = 0;
    pFree->m72 = 0;
    pFree->m73 = 244;
    pFree->m74 = 0;
    pFree->m75 = 0;
    pFree->m76 = -1;
    pFree->m49 = 39;
    pFree->m78 = 39;
    pFree->m50 = 0;
    DAT_004b1d10 = 100;
    DAT_004b1d14 = 100;
    Vu0CopyVector(pFree->mpChariot->mPos, pCtrl->mPos);
    set_record_point(&DAT_00545210);
    pCtrl->mRno1 = 1;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
}

#endif
