// Recovered from c_cockpit.cpp: entry_arrow_icon at 0x204dc0, 1104 bytes.
// entry_arrow_icon

// classITEM_DISP::entry_arrow_icon at 0x204dc0 (c_cockpit.cpp)

#ifndef RECOVERED_ENTRY_ARROW_ICON_CPP
#define RECOVERED_ENTRY_ARROW_ICON_CPP

#include "include/vu0.h"

class classANM_SPR;
class classPRIM_OT;
class classSYSTEM;

struct LINE_F2 {
    unsigned int mTag0;
    unsigned int mTag1;
    unsigned int mRgba;
    unsigned int _pad_c;
    unsigned int mXy0;
    unsigned int mZ0;
    unsigned int mXy1;
    unsigned int mZ1;
};

struct WEAPON_ATTR {
    unsigned long long attr;
};

class classITEM_DISP {
public:
    void entry_arrow_icon(float, unsigned int item_id, float * pos, unsigned char, int number);
};

extern classANM_SPR DAT_004ffb00;
extern classANM_SPR DAT_00500aac;
extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f07f0;
extern unsigned char DAT_00436270[];
extern WEAPON_ATTR DAT_00434570[];

extern "C" int Vu0_rot_trans_pers_NClip(int *, float *, float *);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
extern "C" int get_spr_gp_size(classANM_SPR *, int *, unsigned int, unsigned int, int);
extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *);

void classITEM_DISP::entry_arrow_icon(float, unsigned int item_id, float * pos, unsigned char, int number)
{
    unsigned int total;
    unsigned int lx;
    unsigned int ly;
    unsigned int dlx;
    unsigned int dly;
    sceVu0IVECTOR size;
    sceVu0IVECTOR tmp;
    float div;
    unsigned int rgba;
    LINE_F2 * pLine;

    if (item_id == -1) {
        return;
    }
    if (!Vu0_rot_trans_pers_NClip(tmp, pos, &div)) {
        return;
    }
    if (item_id == 0xffff) {
        spr_gp_disp(&DAT_004ffb00, 17, 20, tmp[0] - 28672, (tmp[1] - 30944) * 2, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
        return;
    }
    lx = tmp[0];
    ly = tmp[1] - 384;
    get_spr_gp_size(&DAT_00500aac, size, item_id, 0, -1);
    total = size[2];
    if (ly > 0x8500) ly = 0x8500;
    if (lx >= 0x8000) {
        if (lx < 0x8800) {
            lx += (lx - 0x8000) * 32 / 2048 * 16;
        } else {
            lx += 512;
        }
        lx -= total / 2 * 16;
        if (lx > (2304 - total) * 16) lx = (2304 - total) * 16;
        dly = ly + 96;
        dlx = lx + total / 2 * 16;
    } else {
        if (lx > 30720) {
            lx -= (0x8000 - lx) * 32 / 2048 * 16;
        } else {
            lx -= 512;
        }
        lx -= total / 2 * 16;
        if (lx < 28928) lx = 28928;
        dly = ly + 96;
        dlx = lx + total * 16 - total / 2 * 16;
    }
    pLine = (LINE_F2 *)packet_malloc(&DAT_004ea140, 32);
    if (!pLine) {
        return;
    }
    pLine->mTag0 = 0x80000000;
    pLine->mTag1 = 0x2c180001;
    pLine->mXy0 = (tmp[0] & 0xffff) | (tmp[1] << 16);
    pLine->mZ0 = 0xfffffa;
    pLine->mXy1 = (dlx & 0xffff) | (dly << 16);
    pLine->mZ1 = 0xfffffa;
    pLine->mRgba = 0x807f7f7f;
    entry(&DAT_004f07f0, pLine);
    if (number != -1) {
        sceVu0IVECTOR size2;
        unsigned int w;
        get_spr_gp_size(&DAT_004ffb00, size2, 16, 0, -1);
        w = size2[2];
        dly = (ly - 30896) * 2;
        spr_gp_disp(&DAT_004ffb00, 13, 20, lx - 28672, dly, 0xfffff9, 2, 0x80007f7f, ((unsigned int)number << 8) >> 3, 256, 0);
        spr_gp_disp(&DAT_004ffb00, 16, 20, lx + w / 2 * 16 - 28672, dly, 0xfffff9, 2, 0x807f7f7f, 256, 256, 0);
    }
    if (item_id < 256) {
        switch (DAT_00434570[DAT_00436270[item_id]].attr & 0x3ff) {
        case 1:
            rgba = 0x7f3f3f;
            break;
        case 2:
            rgba = 0x7f3f7f;
            break;
        case 3:
            rgba = 0x3f7f7f;
            break;
        case 64:
            rgba = 0xff00;
            break;
        default:
            rgba = 0x7f7f7f;
            break;
        }
    } else {
        rgba = 0x7f7f7f;
    }
    dly = (ly - 30976) * 2;
    spr_gp_disp(&DAT_00500aac, item_id, 20, lx - 28672, dly, 0xfffff9, 2, rgba | 0x80000000, 256, 256, 0);
    spr_gp_disp(&DAT_004ffb00, 18, 20, lx - 28768, dly, 0xfffff9, 2, 0x807f7f7f, 180, 180, 0);
}

#endif
