// Recovered from c_message.cpp: selcursor_disp at 0x215fb0, 404 bytes.
// selcursor_disp

#ifndef RECOVERED_SELCURSOR_DISP_CPP
#define RECOVERED_SELCURSOR_DISP_CPP

// classMESSAGE::selcursor_disp at 0x215fb0 (c_message.cpp).

class classANM_SPR;

struct SEL_INFO {
    unsigned char mType;            // +0x0
    unsigned char _pad_1[3];
    short mX;                       // +0x4
    short mY;                       // +0x6
    short mX2;                      // +0x8
    short mY2;                      // +0xa
    unsigned char _pad_c[4];
};

class classMESSAGE {
public:
    classANM_SPR * mpSpr;           // +0x0
    unsigned char _pad_4[0x4e7c - 4];
    SEL_INFO mSel[(0x4f46 - 0x4e7c) / 16]; // +0x4e7c
    unsigned char _pad_x[0x4f46 - 0x4e7c - (0x4f46 - 0x4e7c) / 16 * 16];
    short mCenter_ofs_x;            // +0x4f46
    short mCenter_ofs_y;            // +0x4f48
    unsigned char _pad_4f4a[4];
    short mWin_ofs_x;               // +0x4f4e
    short mWin_ofs_y;               // +0x4f50
    unsigned char _pad_4f52[0x4f64 - 0x4f52];
    int mCursor_cnt;                // +0x4f64
    void selcursor_disp(unsigned char sel_no);
    void selbgcursor_disp(short x, short y, unsigned short w, unsigned short h, unsigned int rgba);
};

extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

#define ABS(a) ((a) < 0 ? -(a) : (a))

void classMESSAGE::selcursor_disp(unsigned char sel_no)
{
    short x;
    short y;
    unsigned short w;

    mCursor_cnt++;
    mCursor_cnt &= 0x1f;
    if (mSel[sel_no].mType == 12) {
        x = mCenter_ofs_x + (mSel[sel_no].mX + mWin_ofs_x) + 2;
        x += (short)(mCursor_cnt >> 3);
        y = mCenter_ofs_y + (mSel[sel_no].mY + mWin_ofs_y) + 2;
        spr_gp_disp(mpSpr, 6, 4, x + 2, y + 8, 0xfffffc, 4, 0x80101010, 256, 256, 0);
    } else if (mSel[sel_no].mType == 59) {
        x = mSel[sel_no].mX + mWin_ofs_x + 2;
        y = mSel[sel_no].mY + mWin_ofs_y + 4 - ABS((mCursor_cnt >> 3) - 2);
        w = mSel[sel_no].mX2 + mWin_ofs_x - x - 2;
        selbgcursor_disp(x, y, w, mSel[sel_no].mY2 + mWin_ofs_y - y - 6 + ABS((mCursor_cnt >> 2) - 4), 0x3f606060);
    }
}

#endif
