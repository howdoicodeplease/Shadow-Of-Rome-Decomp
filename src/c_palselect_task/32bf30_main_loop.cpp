// Recovered from c_palselect_task.cpp: main_loop at 0x32bf30, 328 bytes.
// small thread: classPALSELECT_TASK::main_loop

#ifndef RECOVERED_MAIN_LOOP_CPP
#define RECOVERED_MAIN_LOOP_CPP

// classPALSELECT_TASK::main_loop  0x32bf30  (328 bytes)  from c_palselect_task.cpp
// PAL/NTSC select screen: init, run, and on finishing apply the chosen
// video mode flags, free the work buffers and chain to the init task.

class classHEAP {
public:
    void free(void *p);
};

class classMESSAGE {
public:
    void free(void);
};

class classTASK {
public:
    void chain(void *func);
};

class classPALSELECT_TASK {
public:
    unsigned char mRno0;    // +0x0
    unsigned char mRno1;    // +0x1
    unsigned char mRno2;    // +0x2
    unsigned char mRno3;    // +0x3
    unsigned char _pad_4[4];
    void *mpBuff0;          // +0x8
    void *mpBuff1;          // +0xc
    void main_loop(void);
    void task_init(void);
    void task_move(void);
    void trans_main(void);
};

extern classHEAP DAT_004bd6c0;
extern classMESSAGE DAT_004f0830;
extern classTASK DAT_004bd720;
extern unsigned int DAT_004bd2ec;
extern unsigned char DAT_004be2d8;
extern unsigned char DAT_00551413;
extern unsigned int DAT_004ea168;

void Init_task_main(void);

void classPALSELECT_TASK::main_loop(void)
{
    switch (mRno0) {
    case 0:
        task_init();
        break;
    case 1:
        task_move();
        break;
    default:
        mRno0 = 0;
        mRno1 = 0;
        mRno2 = 0;
        mRno3 = 0;
        // Retail tests the same pad mask twice (two bne to one target).
        if ((DAT_004bd2ec & 0xc00) == 0xc00 && (DAT_004bd2ec & 0xc00) == 0xc00) {
            DAT_00551413 |= 0x28;
            if (DAT_004be2d8 & 2)
                DAT_00551413 |= 6;
        }
        if (mpBuff1)
            DAT_004bd6c0.free(mpBuff1);
        if (mpBuff0)
            DAT_004bd6c0.free(mpBuff0);
        DAT_004f0830.free();
        DAT_004ea168 |= 0x8000000;
        DAT_004bd720.chain((void *)Init_task_main);
        break;
    }
    if (mRno0 == 1)
        trans_main();
}

#endif
