// Recovered from c_story_task.cpp: screen_entry at 0x348160, 512 bytes.

#ifndef RECOVERED_SCREEN_ENTRY_CPP
#define RECOVERED_SCREEN_ENTRY_CPP

class classPRIM_OT;
class classTEX_HANDLE;

typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

class classMESSAGE {
public:
    int get_print_size(int *, unsigned short, unsigned char, unsigned int);
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classANM_SPR {
public:
    int work_trans(int);
};

class classPRIM_OT {
public:
    void entry(void *, unsigned int);
};

extern classMESSAGE DAT_004f0830;
extern classPRIM_OT DAT_004f07f0;
extern unsigned int *DAT_004ecd3c;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;

class classSTORY_TASK {
public:
    char pad0[8];
    classTEX_HANDLE *m8;
    classTEX_HANDLE *mc;
    classTEX_HANDLE *m10;
    char pad14[4];
    classANM_SPR m18;
    char pad19[0xfc4 - 0x19];
    unsigned char mfc4;
    unsigned char mfc5;
    char padfc6[0xfcc - 0xfc6];
    unsigned int mfcc;

    void image_entry(classTEX_HANDLE *, unsigned short, unsigned short, unsigned short, unsigned short, unsigned char, int, unsigned int);
    void screen_entry();
};

void classSTORY_TASK::screen_entry()
{
    unsigned int *p;
    sceVu0IVECTOR size;

    if (mfcc & 8) {
        short x = 416;
        DAT_004f0830.get_print_size(size, 680, DAT_0055140f ? 3 : 0, DAT_00551404 != 1 ? 0x99 : 0x88);
        x -= size[2];
        DAT_004f0830.mess_print(680, DAT_0055140f ? 3 : 0, x, 394,
                                DAT_00551404 != 1 ? 0x99 : 0x88, 0xfffffc, 96);
    }
    m18.work_trans(-1);
    if (mfcc & 4) {
        image_entry(m10, 0, 0, 512, 480, mfc5, 4, 0);
    }
    if (mfcc & 1) {
        image_entry(mc, 0, 0, 512, 448, mfc4, 5, 0);
    }
    if (mfcc & 2) {
        image_entry(m8, 0, 0, 512, 480, mfc4, 5, 0);
    }
    p = DAT_004ecd3c;
    p[0] = 0x80000000;
    p[1] = 0x18180006;
    p[2] = 0x80000000;
    p[4] = 0x79007000;
    p[5] = 0xfffff8;
    p[6] = 0x1c002000;
    DAT_004f07f0.entry(p, 0);
    DAT_004ecd3c = p + 8;
}

#endif
