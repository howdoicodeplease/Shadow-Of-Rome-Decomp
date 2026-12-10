// Recovered from c_subtitle_task.cpp: move_main at 0x363e80, 320 bytes.
// small thread: classSUBTITLE_TASK::move_main

#ifndef RECOVERED_MOVE_MAIN_CPP
#define RECOVERED_MOVE_MAIN_CPP

// classSUBTITLE_TASK::move_main  0x363e80  (320 bytes)  from c_subtitle_task.cpp
// Show one subtitle page: fade in and print the message, hold it for ten
// seconds or until a button is pressed, then fade out and finish.

class classFADE_TASK {
public:
    int fade_in(unsigned short time, unsigned int a, unsigned int b, unsigned char alpha, unsigned int color);
    int fade_out(unsigned short time, unsigned int a, unsigned int b, unsigned char alpha, unsigned int color);
    unsigned int fade_check(void);
};

class classMESSAGE {
public:
    int set(short no, unsigned char kind, unsigned int id);
};

class classSUBTITLE_TASK {
public:
    unsigned char mRno0;    // +0x0
    unsigned char mRno1;    // +0x1
    unsigned char mRno2;    // +0x2
    unsigned char _pad_3[5];
    unsigned char mMes_no;  // +0x8
    unsigned char _pad_9[1];
    short mTimer;           // +0xa
    void move_main(void);
};

extern classFADE_TASK DAT_00503b40;
extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned int DAT_004bd318;

void classSUBTITLE_TASK::move_main(void)
{
    switch (mRno2) {
    case 0:
        mRno2++;
        DAT_00503b40.fade_in(60, 0, 0, 255, 0xfffffd);
        DAT_004f0830.set(mMes_no, DAT_0055140f != 0 ? 7 : 6,
                         (DAT_00551404 != 1 ? 0xbb : 0xaa) | 0xe00);
        break;
    case 1:
        if (mTimer++ > 600 || (DAT_004bd318 & 3)) {
            DAT_00503b40.fade_out(60, 0, 0, 255, 0xfffffd);
            mRno2++;
        }
        break;
    case 2:
        if (!DAT_00503b40.fade_check()) {
            mRno1 = 2;
            mRno2 = 0;
            mTimer = 0;
        }
        break;
    }
}

#endif
