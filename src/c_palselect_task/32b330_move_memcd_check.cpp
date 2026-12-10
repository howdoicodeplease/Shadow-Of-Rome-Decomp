// Recovered from c_palselect_task.cpp: move_memcd_check at 0x32b330, 344 bytes.
// small thread: classPALSELECT_TASK::move_memcd_check

#ifndef RECOVERED_MOVE_MEMCD_CHECK_CPP
#define RECOVERED_MOVE_MEMCD_CHECK_CPP

// classPALSELECT_TASK::move_memcd_check  0x32b330  (344 bytes)  from c_palselect_task.cpp
// Boot-time memory card check: save the option bytes, load the screen
// data and run the save/load boot (step 5 once it finishes).  Every
// frame of the boot the saved option bytes are written back.

class classRESOURCE {
public:
    void palselect_data_load(int no);
};

class classSAVELOAD {
public:
    int boot(void);
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;        // +0x0
    unsigned char mRno1;        // +0x1
    unsigned char mRno2;        // +0x2
    unsigned char mRno3;        // +0x3
    unsigned char _pad_4[0x16 - 4];
    unsigned char mSave_402;    // +0x16
    unsigned char mSave_404;    // +0x17
    unsigned char mSave_40f;    // +0x18
    unsigned char mSave_410;    // +0x19
    void move_memcd_check(void);
};

extern classRESOURCE DAT_004bf9c0;
extern unsigned char DAT_004be564[8];
extern classSAVELOAD DAT_00558580;
extern unsigned char DAT_00551402;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551410;
extern unsigned char DAT_00551413;

extern "C" void *memset(void *, int, unsigned int);

void classPALSELECT_TASK::move_memcd_check(void)
{
    switch (mRno2) {
    case 0:
        mRno2++;
        DAT_004bf9c0.palselect_data_load(2);
        mSave_402 = DAT_00551402;
        mSave_404 = (DAT_0055140f == 0) ? (DAT_00551404 == 2 ? 1 : DAT_00551404) : 2;
        mSave_40f = DAT_0055140f;
        mSave_410 = DAT_00551410;
        memset(DAT_004be564, 0, 8);
        break;
    case 1:
        if (DAT_00558580.boot()) {
            mRno0 = 1;
            mRno1 = 5;
            mRno2 = 0;
            mRno3 = 0;
        }
        DAT_00551413 &= 0xd1;
        DAT_00551402 = mSave_402;
        DAT_00551404 = mSave_404;
        DAT_0055140f = DAT_00551404 == 2;
        DAT_0055140f = mSave_40f;
        DAT_00551410 = mSave_410;
        break;
    }
}

#endif
