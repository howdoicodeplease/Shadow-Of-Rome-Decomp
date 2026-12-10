// Recovered from c_emnpc_core.cpp: chop_parts_disp_off2 at 0x246c90, 380 bytes.
// chop_parts_disp_off2

#ifndef RECOVERED_CHOP_PARTS_DISP_OFF2_CPP
#define RECOVERED_CHOP_PARTS_DISP_OFF2_CPP

// classEMNPC_CORE::chop_parts_disp_off2 at 0x246c90 (380 bytes, c_emnpc_core.cpp).

class classMODEL;

struct classCONFIGDATA {
    char pad0[0x10];
    unsigned char m10;         // +0x10
};

extern classCONFIGDATA Configdata;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x50];
    unsigned char mModel[0x6e8 - 0x50];  // +0x50
    unsigned int mParts_group_rest_flag; // +0x6e8
    void chop_parts_disp_off2(void);
};

extern "C" void parts_color_change(classMODEL *, unsigned int, int);
extern "C" int fracture_set(classEMNPC_CORE *, int, int);
extern "C" void parts_disp_change(classMODEL *, int, int);

void classEMNPC_CORE::chop_parts_disp_off2(void)
{
    unsigned int flag;

    flag = ~mParts_group_rest_flag;
    if (Configdata.m10) {
        if (flag & 1) {
            parts_color_change((classMODEL *)mModel, 0x7f3f3f, 18);
            fracture_set(this, 0, 0);
        }
        if (flag & 2) {
            parts_color_change((classMODEL *)mModel, 0x7f3f3f, 19);
            fracture_set(this, 1, 0);
        }
        if (flag & 4)
            parts_color_change((classMODEL *)mModel, 0x7f3f3f, 20);
        if (flag & 8)
            parts_color_change((classMODEL *)mModel, 0x7f3f3f, 17);
        if (flag & 0x10)
            parts_color_change((classMODEL *)mModel, 0x7f3f3f, 16);
    } else {
        if (flag & 1)
            parts_disp_change((classMODEL *)mModel, 1, 18);
        if (flag & 2)
            parts_disp_change((classMODEL *)mModel, 1, 19);
        if (flag & 4)
            parts_disp_change((classMODEL *)mModel, 1, 20);
        if (flag & 8)
            parts_disp_change((classMODEL *)mModel, 1, 17);
        if (flag & 0x10)
            parts_disp_change((classMODEL *)mModel, 1, 16);
    }
}

#endif
