// Recovered from c_battle_select_task.cpp: task_move at 0x3f6ab0, 632 bytes.
// group3 clean C

// classBATTLE_SELECT_TASK::task_move at 0x3f6ab0 (c_battle_select_task.cpp).

#ifndef RECOVERED_TASK_MOVE_CPP
#define RECOVERED_TASK_MOVE_CPP

class classFADE_TASK {
public:
    int fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_out(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
    int fade_check();
};

class classMESSAGE {
public:
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
};

class classBATTLE_SELECT_TASK {
public:
    unsigned char mMode;           // +0x0
    unsigned char mStep;           // +0x1
    unsigned char mStep2;          // +0x2
    unsigned char mStep3;          // +0x3
    unsigned char _pad_4[0x16 - 4];
    short mX0;                     // +0x16
    short mX1;                     // +0x18
    short mX2;                     // +0x1a

    void trans(unsigned char flag);
    void move_main();
    void chain_to_game();
    void task_move();
};

extern classFADE_TASK DAT_00503b40;
extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_004be2f8;

void classBATTLE_SELECT_TASK::task_move()
{
    int size[4];
    short x;

    switch (mStep) {
    case 0:
        if (DAT_00503b40.fade_check()) {
            break;
        }
        DAT_004ea14b = 0;
        DAT_00503b40.fade_in(60, 0, 0, 255, 0xfffffd);
        mStep = 1;
        x = 424;
        DAT_004f0830.get_print_size(size, 679, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 153 : 136) | 0xc00);
        x -= (short)size[2];
        mX1 = x;
        DAT_004f0830.get_print_size(size, 682, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 153 : 136) | 0xc00);
        x -= (short)(size[2] + 32);
        mX0 = x;
        DAT_004f0830.get_print_size(size, 686, DAT_0055140f ? 3 : 0, (DAT_00551404 != 1 ? 153 : 136) | 0xc00);
        x -= (short)(size[2] + 32);
        mX2 = x;
        break;
    case 1:
        move_main();
        break;
    case 2:
        chain_to_game();
        break;
    case 3:
        switch (mStep2) {
        case 0:
            mStep2 = 1;
            DAT_00503b40.fade_out(30, 0, 0, 255, 0xfffffd);
        case 1:
            if (!DAT_00503b40.fade_check()) {
                DAT_004be2f8 = 0;
                mMode = 2;
                mStep = 0;
                mStep2 = 0;
                mStep3 = 0;
            } else {
                trans(0);
            }
            break;
        }
        break;
    }
}

#endif
