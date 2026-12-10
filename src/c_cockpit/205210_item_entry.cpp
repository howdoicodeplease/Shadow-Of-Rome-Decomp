// Recovered from c_cockpit.cpp: item_entry at 0x205210, 556 bytes.
// item_entry

#ifndef RECOVERED_ITEM_ENTRY_CPP
#define RECOVERED_ITEM_ENTRY_CPP

// Recovered from c_cockpit.cpp: classITEM_DISP::item_entry at 0x205210,
// 556 bytes. Draws an item's icon on the cockpit display. Each item has an
// icon for each of the two player characters (255 for none). The icon is
// drawn at the given position with the given opacity, and when the flash
// flag is set a frame is drawn behind it on alternate four-frame steps of
// the fade timer. The fifth parameter is not used (and is missing from
// the debug information).

class classANM_SPR;
class classWORK_MAN;

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x02
};

class classITEM_DISP {
public:
    void item_entry(float rate, unsigned int item_id, unsigned int pos_x, unsigned int pos_y, unsigned char unused, unsigned int fade_timer, unsigned int disp_flg);
};

extern int DAT_004e69e0;
extern int DAT_004ffb00;
extern int DAT_00501a58;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void classITEM_DISP::item_entry(float rate, unsigned int item_id, unsigned int pos_x, unsigned int pos_y, unsigned char unused, unsigned int fade_timer, unsigned int disp_flg)
{
    unsigned int alpha;
    classPLAYER * pPl;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    unsigned char icon_tbl[176][2] = {
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 62}, {255, 65}, {255, 58},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {0, 255}, {3, 255}, {5, 255}, {40, 255}, {38, 255}, {9, 255}, {26, 255}, {48, 255},
        {255, 50}, {47, 255}, {43, 255}, {30, 255}, {31, 255}, {29, 255}, {255, 255}, {32, 64},
        {11, 255}, {16, 255}, {18, 255}, {13, 255}, {12, 255}, {42, 255}, {7, 255}, {255, 255},
        {17, 255}, {31, 255}, {1, 255}, {14, 255}, {15, 255}, {27, 255}, {45, 255}, {46, 255},
        {21, 255}, {22, 255}, {23, 255}, {24, 255}, {25, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {33, 255}, {34, 255}, {35, 255}, {36, 255}, {37, 255},
        {11, 255}, {255, 255}, {255, 255}, {255, 255}, {2, 255}, {4, 255}, {8, 255}, {6, 255},
        {10, 255}, {28, 255}, {255, 255}, {39, 255}, {41, 255}, {44, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 51}, {255, 52}, {255, 255}, {255, 53}, {255, 255}, {19, 61}, {255, 54}, {255, 55},
        {255, 56}, {255, 57}, {255, 255}, {255, 255}, {255, 255}, {255, 63}, {255, 255}, {255, 59},
        {19, 61}, {20, 255}, {255, 60}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
        {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255}, {255, 255},
    };

    if (!pPl) {
        return;
    }
    alpha = (rate == 1.0f ? 127 : (unsigned int)(127.0f * rate)) << 24;
    if (item_id == (unsigned int)-1) {
        return;
    }
    if (item_id > 176) {
        return;
    }
    if (icon_tbl[item_id][(pPl->mId & 0xf0) >> 4] == 255) {
        return;
    }
    if ((disp_flg & 0x40000000) && ((fade_timer >> 2) & 1)) {
        spr_gp_disp((classANM_SPR *)&DAT_004ffb00, 24, 20, (pos_x + 16) << 4, (pos_y - 12) << 5, 0xfffff9, 3, 0x7f7f7f7f, 256, 256, 0);
    }
    spr_gp_disp((classANM_SPR *)&DAT_00501a58, icon_tbl[item_id][(pPl->mId & 0xf0) >> 4] + 1, 20, (pos_x + 16) << 4, (pos_y - 12) << 5, 0xfffff9, 3, alpha | 0x7f7f7f, 256, 256, 0);
}

#endif
