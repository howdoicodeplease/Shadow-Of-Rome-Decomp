// Recovered from c_savedata.cpp: pl_change at 0x2f2190, 308 bytes.
// classSAVEDATA::pl_change: inline takes (id>>4)&0xf as its param

#ifndef RECOVERED_PL_CHANGE_CPP
#define RECOVERED_PL_CHANGE_CPP

class classSAVEDATA {
public:
    char pad0[0x63c];
    unsigned int m63c;
    char pad640[0xa68 - 0x640];
    unsigned char mPl_id;
    unsigned char mPl_kind;
    unsigned char mPl_a6a;
    char pada6b[0xcb9 - 0xa6b];
    unsigned char mcb9;
    char padcba[0xcc1 - 0xcba];
    unsigned char mcc1;
    char padcc2[0xf30 - 0xcc2];
    unsigned short mf30;

    void Save_SaveData();
    void pl_reset();
    void Load_SaveData();
    void pl_change(unsigned char id, unsigned char kind);
};

static inline unsigned char pl_group(int g)
{
    int ret;
    bool b = true;
    if (g != 0 && g != 3)
        b = false;
    ret = 1;
    if (b)
        ret = 0;
    else
        ret = (g == 1) ? ret : 2;
    return ret;
}

void classSAVEDATA::pl_change(unsigned char id, unsigned char kind)
{
    Save_SaveData();
    if (id == 0x10) {
        id = mcb9;
    } else if (pl_group((id >> 4) & 0xf) == 0 && id != 3 && id != 10) {
        if (id == 0) {
            if (m63c & 0x4000)
                id = 4;
            if (m63c & 0x10000)
                id = 5;
            if (mf30 >= 550)
                id = 1;
        }
        if (mcc1)
            id = 6;
    }
    mPl_id = id;
    mPl_kind = kind;
    mPl_a6a = 0;
    pl_reset();
    Load_SaveData();
}

#endif
