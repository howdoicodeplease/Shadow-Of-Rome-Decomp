// Recovered from c_briefing_task.cpp: move_main at 0x336590, 344 bytes.
// classBRIEFING_TASK::move_main

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// classBRIEFING_TASK::move_main (0x336590): the briefing screen. After the
// fade-in it queues the briefing text, then reveals one image per frame
// until the text is done; the exit button or the end of the text closes it.

class classFADE_TASK {
public:
    unsigned int fade_check();
};

class classMESSAGE {
public:
    void queue(short, unsigned char, unsigned int);
};

class classANM_SPR {
public:
    void work_set(int, unsigned int, int, int, int, int, unsigned int, int, int);
    void work_move(int);
};

class classBRIEFING_TASK {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_4[0xc - 4];
    int mImage_flag;                    // +0x0c
    classANM_SPR *mpSpr;                // +0x10
    unsigned char _pad_14[0x18 - 0x14];
    unsigned int mImage_no;             // +0x18
    unsigned char _pad_1c[0x2c - 0x1c];
    unsigned char mMess_no;             // +0x2c

    void move_main();
    void image_entry();
};

extern classFADE_TASK Fade_task;
extern classMESSAGE DAT_004f0830;
extern unsigned int DAT_004bd2f4;
extern short DAT_004f5742;
extern unsigned char DAT_00552525;
extern int DAT_004a12a0;
extern int DAT_004a12a4;

void classBRIEFING_TASK::move_main()
{
    unsigned int trg;

    trg = DAT_004bd2f4;
    switch (mRno2) {
    case 0:
        if (!Fade_task.fade_check()) {
            mRno2 = 1;
        }
        break;
    case 1:
        DAT_004f0830.queue(mMess_no, 255, 0);
        mRno2 = 2;
        break;
    case 2:
        if (!DAT_004f5742) {
            mRno2 = 3;
        } else if (mImage_no < DAT_00552525 && mImage_flag) {
            mpSpr->work_set(mImage_no, 0, 0, 0, DAT_004a12a0, DAT_004a12a4, 0x80808080, 0x100, 0x100);
            mImage_no++;
        }
        break;
    default:
        mRno1 = 2;
        mRno2 = 0;
        break;
    }
    if (trg & 8) {
        mRno1 = 2;
        mRno2 = 0;
    }
    mpSpr->work_move(-1);
    image_entry();
}

#endif
