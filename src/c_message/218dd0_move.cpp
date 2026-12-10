// Recovered from c_message.cpp: move at 0x218dd0, 216 bytes.
// move

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// classMESSAGE::move at 0x218dd0 (c_message.cpp).

class classMESSAGE {
public:
    unsigned char _pad_0[0x4f12];
    short mWindow_num;             // +0x4f12
    unsigned char _pad_4f14[0x4f74 - 0x4f14];
    unsigned short mPrint_num;     // +0x4f74
    int move(void);
    int queue_move(void);
    int print_move(void);
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea198;
extern unsigned int DAT_004ea1a4;

int classMESSAGE::move(void)
{
    int ret;

    ret = 0;
    if (mWindow_num) {
        ret |= 1;
    }
    if (!(DAT_004ea1a4 & 0x400000)) {
        if (!(DAT_004ea198 & 0x80000000) || (DAT_004ea198 & 0x1000)) {
            queue_move();
            print_move();
        } else {
            mPrint_num = 0;
        }
    }
    if (ret) {
        DAT_004ea16c |= 0x80000;
    } else {
        DAT_004ea16c &= ~0x80000;
    }
    return ret;
}

#endif
