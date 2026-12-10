// Recovered from c_sub_task.cpp: task_init at 0x2ede50, 768 bytes.
// clean C; case 0 falls through into case 1; jump-table cases in block order

// classSUB_TASK::task_init at 0x2ede50 (c_sub_task.cpp)
// First frame of a sub screen: loads the sub screen textures (except for
// the save screen), pauses the game task or masks the pad for the screen
// type, then initialises the screen's own object.

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

class classTEX_HANDLE;

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};

class classRESOURCE {
public:
    void subscreen_data_load(unsigned char *, unsigned char, unsigned char);
};

class classANM_SPR {
public:
    void tex_data_set(classTEX_HANDLE *);
};

class classTASK {
public:
    int status(unsigned int);
    void suspend(unsigned int);
};

class classMAP { public: void data_load(int); void init(); };
class classCONFIG { public: void init(); };
class classSHOP { public: void data_load(int); void init(); };
class classPL_CHANGE { public: int m0; void init(); };
class classWP_CHANGE { public: int init(); };
class classPAUSE_MENU { public: void data_load(int); void init(int); };
class classBRIEFING_MEMO { public: void init(); void data_load(); };

class classSUB_TASK {
public:
    unsigned char m0;           // +0x0
    unsigned char m1;           // +0x1
    unsigned char m2;           // +0x2
    unsigned char m3;           // +0x3
    unsigned char _pad_4[4024];
    unsigned char mfbc;         // +0xfbc
    unsigned char _pad_fbd[3];
    unsigned int mfc0;          // +0xfc0
    unsigned int mfc4;          // +0xfc4
    void task_init(void);
};

extern classVRAM DAT_004ecd50;
extern classRESOURCE DAT_004bf9c0;
extern classANM_SPR DAT_00550148;
extern classTASK DAT_004bd720;
extern unsigned char *DAT_005510f4;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern classMAP DAT_00555810;
extern classCONFIG DAT_005557e0;
extern classSHOP DAT_00555920;
extern classPL_CHANGE DAT_004b1df8 __attribute__((section(".sdata")));
extern classWP_CHANGE DAT_00556a40;
extern classPAUSE_MENU DAT_0055e7e0;
extern classBRIEFING_MEMO DAT_0055e800;

void classSUB_TASK::task_init(void)
{
    classTEX_HANDLE *pSubtask_tex_handle;

    switch (m1) {
    case 0:
        m1++;
        if (mfbc != 1) {
            DAT_004ea168 &= ~0x10000;
            DAT_004ecd50.frame_free(8);
            DAT_004ecd50.frame_init(8);
            DAT_004bf9c0.subscreen_data_load(DAT_005510f4, 2, 0);
            pSubtask_tex_handle = DAT_004ecd50.get_tex_handle(8, 547);
            if (pSubtask_tex_handle) {
                DAT_00550148.tex_data_set(pSubtask_tex_handle);
            }
        }
        switch (mfbc) {
        case 0:
        case 1:
        case 2:
        case 10:
            mfc0 = DAT_004ea16c;
            if (DAT_004bd720.status(1)) {
                DAT_004bd720.suspend(1);
            }
            break;
        case 5:
        case 6:
            DAT_004ea16c &= ~0x800;
            if (DAT_004bd720.status(1)) {
                DAT_004bd720.suspend(1);
            }
            break;
        case 4:
        case 7:
        case 11:
            mfc4 = DAT_004ea188;
            DAT_004ea188 |= 0xffe98000;
            DAT_004ea184 |= 0xffe98000;
            break;
        case 8:
            DAT_0055e800.init();
            break;
        case 3:
        case 9:
            break;
        }
    case 1:
        m0 = 2;
        m1 = 0;
        switch (mfbc) {
        case 3:
            DAT_00555810.data_load(-1);
            DAT_00555810.init();
            break;
        case 2:
            DAT_005557e0.init();
            break;
        case 4:
            DAT_00555920.data_load(-1);
            DAT_00555920.init();
            break;
        case 5:
            DAT_004b1df8.init();
            break;
        case 6:
            if (!DAT_00556a40.init()) {
                m0 = 4;
                m1 = 0;
                m2 = 0;
                m3 = 0;
            }
            break;
        case 7:
            DAT_0055e7e0.data_load(-1);
            DAT_0055e7e0.init(0);
            break;
        case 11:
            DAT_0055e7e0.data_load(-1);
            DAT_0055e7e0.init(1);
            break;
        case 8:
            DAT_0055e800.data_load();
            break;
        case 0:
        case 1:
        case 9:
        case 10:
            break;
        }
        break;
    }
}

#endif
