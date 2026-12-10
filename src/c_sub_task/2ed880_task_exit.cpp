// Recovered from c_sub_task.cpp: task_exit at 0x2ed880, 952 bytes.
// clean C, rodata 0x4a09f0 (two jump tables)

// classSUB_TASK::task_exit at 0x2ed880 (c_sub_task.cpp)
// Last frame of a sub screen: shuts down the screen's own object, restores
// the game task or the pad masks saved by task_init, frees the sub screen
// textures and ends the sub task.

#ifndef RECOVERED_TASK_EXIT_CPP
#define RECOVERED_TASK_EXIT_CPP

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
};

class classTASK {
public:
    int status(unsigned int);
    void signal(unsigned int);
    void exit();
};

class classSTATUS { public: void exit(); };
class classMAP { public: void exit(); };
class classCONFIG { public: void exit(); };
class classSHOP { public: void exit(); };
class classPL_CHANGE { public: int m0; void exit(); };
class classWP_CHANGE { public: void exit(); };
class classPAUSE_MENU { public: void exit(); };
class classBRIEFING_MEMO { public: void exit(); };

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

class classSUB_TASK {
public:
    unsigned char m0;           // +0x0
    unsigned char m1;           // +0x1
    unsigned char m2;           // +0x2
    unsigned char m3;           // +0x3
    unsigned char _pad_4[4024];
    unsigned char mfbc;         // +0xfbc
    unsigned char mfbd;         // +0xfbd
    unsigned char _pad_fbe[2];
    unsigned int mfc0;          // +0xfc0
    unsigned int mfc4;          // +0xfc4
    void task_exit(void);
    void chain(unsigned char);
};

extern classVRAM DAT_004ecd50;
extern classTASK DAT_004bd720;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern unsigned int DAT_004ea18c;
extern unsigned int DAT_004ea190;
extern unsigned int DAT_004ea194;
extern unsigned int DAT_00552234;
extern classSTATUS DAT_00555870;
extern classMAP DAT_00555810;
extern classCONFIG DAT_005557e0;
extern classSHOP DAT_00555920;
extern classPL_CHANGE DAT_004b1df8 __attribute__((section(".sdata")));
extern classWP_CHANGE DAT_00556a40;
extern classPAUSE_MENU DAT_0055e7e0;
extern classBRIEFING_MEMO DAT_0055e800;

void classSUB_TASK::task_exit(void)
{
    switch (m1) {
    case 0:
        m1++;
        switch (mfbc) {
        case 0:
            DAT_00555870.exit();
            break;
        case 3:
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00555810.exit();
            break;
        case 2:
            DAT_005557e0.exit();
            break;
        case 4:
            se_call(0x6000400, (unsigned int)this, 0, 0, 0, 0);
            DAT_00555920.exit();
            break;
        case 5:
            DAT_004b1df8.exit();
            break;
        case 6:
            DAT_00556a40.exit();
            break;
        case 7:
        case 11:
            DAT_0055e7e0.exit();
            break;
        case 8:
            DAT_0055e800.exit();
            break;
        case 1:
        case 9:
        case 10:
            break;
        }
    case 1:
        switch (mfbc) {
        case 0:
        case 1:
        case 10:
            DAT_004ea16c = mfc0;
            if (DAT_004bd720.status(1)) {
                DAT_004bd720.signal(1);
            }
            break;
        case 2:
            DAT_004ea16c = mfc0;
            if (!mfbd) {
                chain(0);
                return;
            }
            if (DAT_004bd720.status(1)) {
                DAT_004bd720.signal(1);
            }
            break;
        case 5:
        case 6:
            if (DAT_004bd720.status(1)) {
                DAT_004bd720.signal(1);
            }
            break;
        case 4:
        case 7:
            DAT_004ea188 = mfc4;
            DAT_004ea184 = DAT_004ea188 | DAT_004ea18c | DAT_004ea190 | DAT_004ea194;
            break;
        case 11:
            DAT_004ea188 = mfc4;
            DAT_004ea184 = DAT_004ea188 | DAT_004ea18c | DAT_004ea190 | DAT_004ea194;
            break;
        case 8:
            if (!mfbd) {
                chain(0);
                return;
            }
            break;
        case 3:
        case 9:
            break;
        }
        if (DAT_00552234 & 0x20) {
            DAT_00552234 &= ~0x20;
            DAT_004ea16c |= 0x100;
        }
        DAT_004ea16c &= ~0x8000000;
        if (mfbc != 1) {
            DAT_004ea168 &= ~0x10000;
            DAT_004ecd50.frame_free(8);
            DAT_004ecd50.frame_init(8);
        }
        m0 = 0;
        m1 = 0;
        m2 = 0;
        m3 = 0;
        DAT_004bd720.exit();
        break;
    }
}

#endif
