// Recovered from c_omake_task.cpp: trans_pic at 0x3f9d30, 884 bytes.
// group2: SinF alpha pulse, salvo_list trans idioms

// classOMAKE_TASK::trans_pic at 0x3f9d30, 884 bytes.

#ifndef RECOVERED_TRANS_PIC_CPP
#define RECOVERED_TRANS_PIC_CPP

#include "include/vu0.h"

class classANM_SPR;
class classMESSAGE;

class classCONFIGDATA {
public:
    unsigned char _pad_0[4];
    unsigned char mLanguage;
    unsigned char _pad_5[10];
    unsigned char mMess_type;
};

class classOMAKE_TASK {
public:
    unsigned char _pad_0[8];
    unsigned char mAnm_spr[0xfb8 - 8];  // +0x8
    classANM_SPR *mpSpr;            // +0xfb8
    unsigned char _pad_fbc[10];
    unsigned char mCount;           // +0xfc6
    unsigned char mPic_flag;        // +0xfc7
    void trans_pic(void);
};

extern classCONFIGDATA Configdata;
extern float DAT_004232f0[];
extern int DAT_004f0830 __attribute__((section(".data")));

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int get_print_size(classMESSAGE *, int *, unsigned short, unsigned char, unsigned int);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);

#define Message ((classMESSAGE *)&DAT_004f0830)
#define MESS_FLAG (Configdata.mMess_type ? 3 : 0)

static inline float SinF(short a) { return DAT_004232f0[a & 0xfff]; }

void classOMAKE_TASK::trans_pic(void)
{
    sceVu0IVECTOR size;
    unsigned int rgba;
    short x;
    short px;

    rgba = (unsigned int)(64.0f * (1.0f + SinF(mCount << 7))) << 24 | 0x808080;
    if (!mPic_flag) {
        spr_gp_disp(mpSpr, 1, 12, 256, 256, 0xfffff6, 3, rgba, 256, 256, 0);
        spr_gp_disp(mpSpr, 2, 12, 256, 256, 0xfffff6, 3, rgba, 256, 256, 0);
        spr_gp_disp(mpSpr, 51, 76, 256, 256, 0xfffff6, 3, 0x70808080, 256, 256, 0);
        spr_gp_disp(mpSpr, 52, 76, 256, 256, 0xfffff6, 3, 0x70808080, 256, 256, 0);
        get_print_size(Message, size, 679, MESS_FLAG, 0xc88);
        x = 409 - size[2];
        mess_print(Message, 679, MESS_FLAG, x, 378, 0xc88, 0xfffff7, 80);
        px = size[2];
        get_print_size(Message, size, 666, MESS_FLAG, 0xc88);
        x -= (short)(size[2] + 30);
        mess_print(Message, 666, MESS_FLAG, x, 378, 0xc88, 0xfffff7, 80);
        px += (short)(size[2] + 90);
        spr_gp_disp(mpSpr, 53, 76, (short)(451 - px), 256, 0xfffff6, 3, 0x80808080, (short)((px << 8) / 195), 256, 0);
    }
    spr_gp_disp((classANM_SPR *)mAnm_spr, 0, 12, 256, 256, 0xfffff5, 3, 0x80808080, 256, 256, 0);
}

#endif
