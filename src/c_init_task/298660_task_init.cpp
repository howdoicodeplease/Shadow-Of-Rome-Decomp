// Recovered from c_init_task.cpp: task_init at 0x298660, 340 bytes.
// classINIT_TASK::task_init

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
};
class classHEAP {
public:
    void init(void *, unsigned int);
};
class classRESOURCE {
public:
    void init(unsigned char);
    void init_data_load();
    void palselect_data_load(int);
};
class classMESSAGE {
public:
    void init(unsigned char, unsigned int);
};
class classEFC_SYS {
public:
    void init();
};
class classFREE_MAN {
public:
    void free_man_init();
};
class classSCREEN_EFFECT {
public:
    void init();
};
class classEM_CTRLCODE_MAN {
public:
    void init();
};
class classINIT_TASK {
public:
    unsigned char mRno0;
    void task_init();
};

extern volatile unsigned int DAT_004ea168;
extern classVRAM DAT_004ecd50;
extern classHEAP DAT_004bd6c0;
extern classRESOURCE DAT_004bf9c0;
extern classMESSAGE DAT_004f0830;
extern classEFC_SYS DAT_004e7490;
extern classFREE_MAN DAT_00551140;
extern classSCREEN_EFFECT DAT_004e6980;
extern classEM_CTRLCODE_MAN DAT_00523bd0;

void classINIT_TASK::task_init()
{
    DAT_004ea168 |= 0x8000000;
    mRno0 = 1;
    DAT_004ecd50.frame_free(0);
    DAT_004ecd50.frame_init(0);
    DAT_004ecd50.frame_free(1);
    DAT_004ecd50.frame_init(1);
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_004bd6c0.init((void *)0x1c12000, 0x3c9800);
    DAT_004bf9c0.init(0);
    DAT_004f0830.init(0, 3);
    DAT_004e7490.init();
    DAT_00551140.free_man_init();
    DAT_004bf9c0.init_data_load();
    DAT_004bf9c0.palselect_data_load(1);
    DAT_004e6980.init();
    DAT_00523bd0.init();
    DAT_004ea168 &= ~0x8000000;
    DAT_004ea168 &= ~0x1000;
}

#endif
