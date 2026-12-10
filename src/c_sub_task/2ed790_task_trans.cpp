// Recovered from c_sub_task.cpp: task_trans at 0x2ed790, 228 bytes.
// jump table 0x4a09c0; empty cases listed

// task_trans at 0x2ed790, 228 bytes.

#ifndef RECOVERED_TASK_TRANS_CPP
#define RECOVERED_TASK_TRANS_CPP

class classSTATUS { public: void trans(); };
class classMAP { public: void trans(); };
class classCONFIG { public: void trans(); };
class classSHOP { public: void trans(); };
class classPAUSE_MENU { public: void trans(int); };
class classBRIEFING_MEMO { public: void trans(); };

class classSUB_TASK {
public:
    unsigned char _pad_0[4028];
    unsigned char mMode; // +0xfbc
    void task_trans(void);
};

extern classSTATUS Status;
extern classMAP Map;
extern classCONFIG Config;
extern classSHOP Shop;
extern classPAUSE_MENU Pause_menu;
extern classBRIEFING_MEMO Briefing_memo;

void classSUB_TASK::task_trans(void)
{
    switch (mMode) {
    case 0:
        Status.trans();
        break;
    case 3:
        Map.trans();
        break;
    case 2:
        Config.trans();
        break;
    case 4:
        Shop.trans();
        break;
    case 7:
        Pause_menu.trans(0);
        break;
    case 11:
        Pause_menu.trans(1);
        break;
    case 8:
        Briefing_memo.trans();
        break;
    case 1:
    case 5:
    case 6:
    case 9:
    case 10:
        break;
    }
}

#endif
