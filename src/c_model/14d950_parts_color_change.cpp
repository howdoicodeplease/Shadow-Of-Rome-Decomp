// Recovered from c_model.cpp: parts_color_change at 0x14d950, 360 bytes.
// exact

#ifndef RECOVERED_PARTS_COLOR_CHANGE_CPP
#define RECOVERED_PARTS_COLOR_CHANGE_CPP

struct MOD_PARTS_TBL {
    char pad0[0x40];
    unsigned int mFlag;
    char pad44[0x50 - 0x44];
};

struct MOD_HEAD {
    char pad0[0x10];
    MOD_PARTS_TBL parts[1];
};

class classMODEL_BASE {
public:
    char pad0[0x68];
    unsigned short mParts_num;
    char pad6a[0x78 - 0x6a];
    MOD_HEAD *mpHead;
    void set_parts_base_color(unsigned int parts_no, unsigned int r, unsigned int g, unsigned int b);
};

class classMODEL : public classMODEL_BASE {
public:
    void parts_color_change(unsigned int rgb, int ctrl);
};

void classMODEL::parts_color_change(unsigned int rgb, int ctrl)
{
    MOD_PARTS_TBL *pPt;
    int i;
    int flg;
    unsigned int r;
    unsigned int g;
    unsigned int b;

    pPt = mpHead->parts;
    r = (rgb & 0xff0000) >> 16;
    g = (rgb & 0xff00) >> 8;
    b = rgb & 0xff;
    for (i = 0; i < mParts_num; i++, pPt++) {
        flg = 0;
        if ((pPt->mFlag & 0x10000) && ctrl == 16)
            flg = 1;
        else if ((pPt->mFlag & 0x20000) && ctrl == 17)
            flg = 1;
        else if ((pPt->mFlag & 0x40000) && ctrl == 18)
            flg = 1;
        else if ((pPt->mFlag & 0x80000) && ctrl == 19)
            flg = 1;
        else if ((pPt->mFlag & 0x100000) && ctrl == 20)
            flg = 1;
        if (flg)
            set_parts_base_color(i, r, g, b);
    }
}

#endif
