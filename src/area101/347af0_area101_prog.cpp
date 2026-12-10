// Recovered from area101.cpp: area101_prog at 0x347af0, 340 bytes.
// exact; pl_item_lv inline from area031_prog

#ifndef RECOVERED_AREA101_PROG_CPP
#define RECOVERED_AREA101_PROG_CPP

class classAREA {
public:
    char pad0[0x3b];
    unsigned char m3b;
};

class classSCENARIO {
public:
    void item_sub(unsigned char, unsigned int, unsigned char);
};

struct PL_DATA {
    unsigned short kind;
    unsigned char _pad_2[0x86];
};

struct GAME_DATA {
    unsigned char _pad_0[0x138];
    PL_DATA pl[4];
};

extern GAME_DATA DAT_004be200;
extern classSCENARIO DAT_00551c00;

void area101_init(classAREA *);
void area101_main(classAREA *);

extern unsigned short DAT_004be338;

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

void area101_prog(classAREA *pArea, int rno)
{
    if (rno == 0) {
        pArea->m3b = 1;
        area101_init(pArea);
        DAT_00551c00.item_sub(pl_item_lv(), 24, 1);
        DAT_00551c00.item_sub(pl_item_lv(), 27, 3);
        DAT_00551c00.item_sub(pl_item_lv(), 28, 1);
    } else {
        area101_main(pArea);
    }
}

#endif
