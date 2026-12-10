// Recovered from c_message.cpp: button_disp at 0x216150, 308 bytes.
// rgba = 0x808080; rgba |= alpha << 24;

#ifndef RECOVERED_BUTTON_DISP_CPP
#define RECOVERED_BUTTON_DISP_CPP

// classMESSAGE::button_disp at 0x216150 (c_message.cpp).

class classANM_SPR;

class classMESSAGE {
public:
    classANM_SPR * mpSpr;           // +0x0
    unsigned char _pad_4[0x4f46 - 4];
    short mCenter_ofs_x;            // +0x4f46
    short mCenter_ofs_y;            // +0x4f48
    unsigned char _pad_4f4a[4];
    short mWin_ofs_x;               // +0x4f4e
    short mWin_ofs_y;               // +0x4f50
    void button_disp(unsigned short x, unsigned short y, unsigned int z, unsigned int pad_flag, unsigned int disp_flag, unsigned char alpha);
};

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void classMESSAGE::button_disp(unsigned short x, unsigned short y, unsigned int z, unsigned int pad_flag, unsigned int disp_flag, unsigned char alpha)
{
    short mx;
    short my;
    unsigned int no;
    unsigned int rgba;

    if (!pad_flag) {
        return;
    }
    mx = x;
    my = y;
    if (disp_flag) {
        mx += (short)(mWin_ofs_x + mCenter_ofs_x);
        my += (short)(mWin_ofs_y + mCenter_ofs_y);
    }
    rgba = 0x808080;
    rgba |= alpha << 24;
    if (pad_flag & 0x2000) {
        no = 2;
    } else if (pad_flag & 0x8000) {
        no = 3;
    } else if (pad_flag & 0x1000) {
        no = 4;
    } else if (pad_flag & 0x4000) {
        no = 5;
    } else if (pad_flag & 8) {
        no = 9;
    }
    spr_gp_disp(mpSpr, no, 68, mx + 14, my + 14, z, 4, rgba, 256, 256, 0);
}

#endif
