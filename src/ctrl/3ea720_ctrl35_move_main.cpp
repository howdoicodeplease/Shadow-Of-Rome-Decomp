#ifndef RECOVERED_C_CTRL35_MOVE_MAIN_CPP
#define RECOVERED_C_CTRL35_MOVE_MAIN_CPP

// Recovered from ctrl35.cpp: ctrl35_move_main at 0x3ea720, 144 bytes.
// Reads hit work 0, and when its 64-bit +0x78 flag has bit 63 set, switches
// the control repeat numbers to (2, 0, 0).  Clears the hit parameters, then
// does the same switch when the +0x270 short timer pre-decrements to zero.
//
// The timer test must be the pre-decrement form `if (--pCtrl->mTimer0 == 0)`;
// a separate decrement followed by a reload makes MWCC emit an extra lh.

struct HIT_WORK {
    char pad0[0x78];
    unsigned long long m78;
};

class classCTRL;

class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    classCTRL *mpParent;

    HIT_WORK *get_hit_work_adr(int id);
    void param_clear(int id);
};

class classCTRL {
public:
    char pad0[0x15];
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad1[0x270 - 0x18];
    short mTimer0;
    char pad2[0x384 - 0x272];
    classHIT mHit;
};

void ctrl35_move_main(classCTRL *pCtrl)
{
    HIT_WORK *pHit;

    pHit = pCtrl->mHit.get_hit_work_adr(0);
    if (pHit->m78 & 0x8000000000000000LL) {
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    }
    pCtrl->mHit.param_clear(0);
    if (--pCtrl->mTimer0 == 0) {
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    }
}

#endif
