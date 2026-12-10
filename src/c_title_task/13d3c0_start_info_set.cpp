// Recovered from c_title_task.cpp: start_info_set at 0x13d3c0, 1396 bytes.
// start_info_set: item_mode/life_val as nested ternaries, PL_CMN_DATA padded to 136

// start_info_set at 0x13d3c0, 1396 bytes.

#ifndef RECOVERED_START_INFO_SET_CPP
#define RECOVERED_START_INFO_SET_CPP

struct TITLE_AREA_JUMP_TBL {
    unsigned short area;           // +0x00
    unsigned char m2;              // +0x02
    unsigned char m3;              // +0x03
    unsigned char m4;              // +0x04
    unsigned char pad5;
    unsigned short m6;             // +0x06
    unsigned short m8;             // +0x08
    unsigned char wep_r;           // +0x0a
    unsigned char wep_l;           // +0x0b
    unsigned char wep_s;           // +0x0c
};

struct PL_WEP_DATA {
    short id;
    short m2;
    short m4;
    unsigned short m6;
};

struct PL_CMN_DATA {
    unsigned short mode;           // +0x00
    unsigned short m2;             // +0x02
    unsigned short m4;             // +0x04
    unsigned char pad6[0x10 - 6];
    short m10;                     // +0x10
    short m12;                     // +0x12
    short m14;                     // +0x14
    short m16;                     // +0x16
    unsigned char pad18[0x1c - 0x18];
    PL_WEP_DATA wep[13];           // +0x1c
    unsigned char pad84[4];
};

struct GAME_DATA {
    unsigned char pad0[0xe6];
    short me6;                     // +0xe6
    unsigned short me8;            // +0xe8
    unsigned short mea;            // +0xea
    short mec;                     // +0xec
    unsigned char padee[0xf4 - 0xee];
    unsigned char mf4;             // +0xf4
    unsigned char mf5;             // +0xf5
    unsigned char mf6;             // +0xf6
    unsigned char padf7[0xfc - 0xf7];
    unsigned char mfc;             // +0xfc
    unsigned char mfd;             // +0xfd
    unsigned char mfe;             // +0xfe
    unsigned char padff[0x138 - 0xff];
    PL_CMN_DATA pcd[4];            // +0x138
    unsigned char pad358[2];
    short m35a;                    // +0x35a
};

struct WEP_TBL {
    short m0;
    unsigned char pad[40 - 2];
};

class classTITLE_TASK {
public:
    void start_info_set(TITLE_AREA_JUMP_TBL * pStart_jump_tbl);
};

extern unsigned short DAT_004be338;
extern GAME_DATA DAT_004be200;
extern WEP_TBL DAT_00451fc0[];
extern int DAT_00551c00;
extern unsigned char DAT_00552657;

extern "C" void Save_SaveData(void *);

inline bool game_mode_normal(void)
{
    unsigned short mode = (DAT_004be338 >> 4) & 0xf;
    return mode == 0 || mode == 3;
}

inline unsigned char item_mode(void)
{
    return game_mode_normal() ? 0 : ((DAT_004be338 >> 4) & 0xf) == 1 ? 1 : 2;
}

inline short life_val(void)
{
    return item_mode() == 0 ? 2048 : item_mode() == 1 ? 512 : 1024;
}

inline bool mode_normal(unsigned short m)
{
    unsigned short mode = (m >> 4) & 0xf;
    return mode == 0 || mode == 3;
}

inline unsigned char mode_item(unsigned short m)
{
    return mode_normal(m) ? 0 : ((m >> 4) & 0xf) == 1 ? 1 : 2;
}

void classTITLE_TASK::start_info_set(TITLE_AREA_JUMP_TBL * pStart_jump_tbl)
{
    PL_CMN_DATA * pPcd;
    unsigned char wep;
    int i;
    int j;

    pPcd = &DAT_004be200.pcd[0];
    pPcd->mode = pStart_jump_tbl->m6;
    pPcd->m2 = pStart_jump_tbl->m8;
    pPcd->m4 = 0;
    pPcd->m12 = life_val();
    pPcd->m10 = life_val();
    pPcd->m16 = life_val();
    pPcd->m14 = life_val();
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 13; i++) {
            DAT_004be200.pcd[j].wep[i].id = -1;
            DAT_004be200.pcd[j].wep[i].m2 = 0;
            DAT_004be200.pcd[j].wep[i].m6 = 0xffff;
        }
        if (mode_item(DAT_004be200.pcd[j].mode) == 1) {
            DAT_004be200.pcd[j].wep[12].id = DAT_004be200.m35a;
            DAT_004be200.pcd[j].wep[12].m2 = 0;
            DAT_004be200.pcd[j].wep[12].m6 = 0xffff;
        }
    }
    DAT_004be200.mfc = 0;
    wep = pStart_jump_tbl->wep_r;
    if (wep != 255) {
        pPcd->wep[0].id = wep;
        pPcd->wep[0].m6 = DAT_00451fc0[wep].m0;
    } else {
        pPcd->wep[0].id = -1;
        pPcd->wep[0].m6 = 0xffff;
    }
    wep = pStart_jump_tbl->wep_l;
    if (wep != 255) {
        pPcd->wep[1].id = wep;
        pPcd->wep[1].m6 = DAT_00451fc0[wep].m0;
    } else {
        pPcd->wep[1].id = -1;
        pPcd->wep[1].m6 = 0xffff;
    }
    wep = pStart_jump_tbl->wep_s;
    if (wep != 255) {
        pPcd->wep[10].id = wep;
        pPcd->wep[10].m6 = DAT_00451fc0[wep].m0;
    } else {
        pPcd->wep[10].id = -1;
        pPcd->wep[10].m6 = 0xffff;
    }
    DAT_004be200.me8 = pStart_jump_tbl->area;
    DAT_004be200.mf4 = pStart_jump_tbl->m2;
    DAT_004be200.mea = pStart_jump_tbl->area;
    DAT_004be200.mf5 = pStart_jump_tbl->m2;
    DAT_004be200.mec = 0;
    DAT_004be200.mf6 = 0;
    DAT_004be200.me6 = 0;
    DAT_004be200.mfe = pStart_jump_tbl->m3;
    DAT_004be200.mfd = pStart_jump_tbl->m4;
    DAT_00552657 = 0;
    Save_SaveData(&DAT_00551c00);
}

#endif
