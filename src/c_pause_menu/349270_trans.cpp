// Recovered from c_pause_menu.cpp: classPAUSE_MENU::trans at 0x349270,
// 268 bytes.

#ifndef RECOVERED_PAUSE_TRANS_CPP
#define RECOVERED_PAUSE_TRANS_CPP

class classPAUSE_MENU {
public:
    char pad0[4];
    unsigned char m4;
    unsigned char m5;
    char pad1[0x10 - 6];
    signed char (*m10)[4];
    void trans(int arg);
    void menu_trans();
};

extern "C" char DAT_005557e0[];
extern "C" char DAT_0055e800[];
extern "C" char DAT_00568940[];
extern "C" char DAT_00555810[];
extern "C" char DAT_00567860[];
extern "C" char DAT_00555870[];
extern "C" void func_2fb170(void *);
extern "C" void func_350a20(void *);
extern "C" void func_3ec7a0(void *);
extern "C" void func_2fc500(void *);
extern "C" void func_3e3660(void *);
extern "C" void func_2fdf00(void *);

void classPAUSE_MENU::trans(int arg)
{
    if (m4 == 0)
        return;
    unsigned int state = m4 & 0xff;
    if ((state & 1) != 0) {
        menu_trans();
        return;
    }
    if ((state & 2) == 0)
        return;
    int idx = m10[m5][0];
    switch (idx) {
    case 2:
        func_2fb170(DAT_005557e0);
        break;
    case 4:
        func_350a20(DAT_0055e800);
        break;
    case 5:
        func_3ec7a0(DAT_00568940);
        break;
    case 6:
        func_2fc500(DAT_00555810);
        break;
    case 7:
        func_3e3660(DAT_00567860);
        break;
    case 8:
        func_2fdf00(DAT_00555870);
        break;
    case 0:
    case 1:
    case 3:
        break;
    }
}

#endif
