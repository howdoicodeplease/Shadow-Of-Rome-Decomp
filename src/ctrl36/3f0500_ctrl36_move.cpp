// Recovered from ctrl36.cpp: ctrl36_move at 0x3f0500, 860 bytes.
// tooling clean C

#ifndef RECOVERED_CTRL36_MOVE_CPP
#define RECOVERED_CTRL36_MOVE_CPP

// ctrl36_move (0x3f0500): looks up the message for the current area, fades
// the message window in, holds it, then fades it out.

class classANM_SPR {
public:
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};

class classMESSAGE {
public:
    classANM_SPR *mpSpr;

    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classFADE_TASK {
public:
    int fade_check();
};

class classCTRL {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char mFree0;
    unsigned char mFree1;
    unsigned char mFree2;
    unsigned char mFree3;
    unsigned char _pad_1c[944 - 28];
    int mFree[32];
};

struct CTRL36_TBL {
    unsigned short mMess_no;
    unsigned short mArea;
    short mDoor;
    short mFlag;
};

extern CTRL36_TBL DAT_00493d30[];
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be2f2;
extern unsigned char DAT_004be2f4;
extern classMESSAGE DAT_004f0830;
extern classFADE_TASK DAT_00503b40;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;

void ctrl36_move(classCTRL *pCtrl)
{
    int cnt;
    unsigned int alpha;
    unsigned int col;

    cnt = 0;
    switch (pCtrl->mRno1) {
    case 0:
        pCtrl->mRno1++;
        for (; DAT_00493d30[cnt].mArea != 0xffff; cnt++) {
            if (DAT_004be2e8 == DAT_00493d30[cnt].mArea &&
                ((DAT_00493d30[cnt].mDoor < 0 && DAT_00493d30[cnt].mFlag < 0) ||
                 (DAT_00493d30[cnt].mDoor >= 0 && DAT_004be2f4 == DAT_00493d30[cnt].mDoor &&
                  DAT_00493d30[cnt].mFlag < 0)) &&
                DAT_00493d30[cnt].mMess_no != 0xffff) {
                pCtrl->mFree[0] = DAT_00493d30[cnt].mMess_no;
                break;
            }
        }
        if (pCtrl->mFree[0] < 0) {
            pCtrl->mRno0 = 2;
            pCtrl->mRno1 = 0;
            return;
        }
        break;
    case 1:
        if (!DAT_00503b40.fade_check()) {
            pCtrl->mFree0++;
            if (pCtrl->mFree0 >= 16) {
                pCtrl->mRno1++;
                pCtrl->mFree0 = 0;
                pCtrl->mFree2 = 1;
            }
        }
        break;
    case 2:
        pCtrl->mFree0 += 3;
        if (pCtrl->mFree0 >= 96) {
            pCtrl->mRno1++;
            pCtrl->mFree0 = 96;
            pCtrl->mFree1 = 120;
            DAT_004be2f2 = DAT_004be2e8;
        }
        break;
    case 3:
        pCtrl->mFree1--;
        if (pCtrl->mFree1 == 0) {
            pCtrl->mRno1++;
            pCtrl->mFree0 = 96;
        }
        break;
    case 4:
        pCtrl->mFree0 -= 3;
        if (pCtrl->mFree0 < 3) {
            pCtrl->mFree0 = 0;
            pCtrl->mRno0 = 2;
            pCtrl->mRno1 = 0;
        }
        break;
    }
    if (pCtrl->mFree2) {
        alpha = pCtrl->mFree0 + 32;
        if (alpha > 128)
            alpha = 128;
        col = alpha << 24;
        DAT_004f0830.mpSpr->spr_gp_disp(7, 4, 367, 59, 0xfffff9, 3, col | 0xa0a0a0, 320, 256, 0);
        DAT_004f0830.mpSpr->spr_gp_disp(7, 4, 373, 65, 0xfffff9, 3, ((col >> 2) & 0xff000000) | 0x101010, 320, 256, 0);
        DAT_004f0830.mess_print(pCtrl->mFree[0], DAT_0055140f ? 9 : 8, 367, 59,
                                (DAT_00551404 != 1 ? 136 : 119) | 0x2000c00, 0xfffffc, pCtrl->mFree0);
    }
}

#endif
