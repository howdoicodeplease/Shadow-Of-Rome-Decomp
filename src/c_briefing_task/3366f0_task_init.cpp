// Recovered from c_briefing_task.cpp: task_init at 0x3366f0, 368 bytes.
// big10 clean C

// Recovered from c_briefing_task.cpp: classBRIEFING_TASK::task_init at
// 0x3366f0. Clears the task, allocates its sprite animator, loads the
// briefing demo data for the current stage and fades the screen in.

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

#include "include/vu0.h"

class classTEX_HANDLE;

class classHEAP {
public:
    unsigned int malloc(unsigned int, int);
};

class classANM_SPR {
public:
    void init(void);
};

class classMESSAGE {
public:
    void init(unsigned char, unsigned int);
};

class classRESOURCE {
public:
    void init(unsigned char);
    void demo_data_load(unsigned char, unsigned char);
};

class classVRAM {
public:
    void frame_free(unsigned char);
    void frame_init(unsigned char);
    classTEX_HANDLE *get_tex_handle(unsigned char, unsigned int);
};

class classFADE_TASK {
public:
    void fade_in(unsigned short, unsigned int, unsigned int, unsigned char, unsigned int);
};

struct BRIEFING_DATA {
    unsigned char _pad_0[8];
};

class classBRIEFING_TASK {
public:
    unsigned char mStep;            // +0x00
    unsigned char _pad_1[7];
    classTEX_HANDLE *pTex0;         // +0x08
    classTEX_HANDLE *pTex1;         // +0x0c
    classANM_SPR *pAnm;             // +0x10
    BRIEFING_DATA *pData;           // +0x14
    int m18;                        // +0x18
    unsigned char _pad_1c[0x2c - 0x1c];
    unsigned char mStage;           // +0x2c
    unsigned char _pad_2d[3];
    void task_init(void);
};

extern void Clear_mem(unsigned int *, unsigned int *);
extern void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

extern classHEAP DAT_004bd6c0;
extern classMESSAGE DAT_004f0830;
extern classRESOURCE DAT_004bf9c0;
extern classVRAM DAT_004ecd50;
extern classFADE_TASK DAT_00503b40;
extern BRIEFING_DATA DAT_0046efe0[];
extern unsigned char DAT_004be2fe;
extern unsigned char DAT_004ea14b;
extern unsigned char DAT_00507ec8;

void classBRIEFING_TASK::task_init(void)
{
    Clear_mem((unsigned int *)this, (unsigned int *)(this + 1));
    mStep = 1;
    mStage = DAT_004be2fe;
    pAnm = (classANM_SPR *)DAT_004bd6c0.malloc(4012, 16);
    if (pAnm == 0) {
        mStep = 2;
        return;
    }
    pAnm->init();
    DAT_004ea14b = 0;
    DAT_004f0830.init(1, 3);
    DAT_004bf9c0.init(1);
    DAT_004ecd50.frame_free(3);
    DAT_004ecd50.frame_init(3);
    DAT_004bf9c0.demo_data_load(3, mStage);
    pTex0 = DAT_004ecd50.get_tex_handle(3, 0x6010);
    pTex1 = DAT_004ecd50.get_tex_handle(3, 0x6110);
    m18 = 0;
    DAT_00503b40.fade_in(60, 0, 0, 255, 0xfffffd);
    se_call(0x7000400, (unsigned int)this, 0, 0, 0, 0);
    DAT_00507ec8 = 1;
    pData = &DAT_0046efe0[mStage];
}

#endif
