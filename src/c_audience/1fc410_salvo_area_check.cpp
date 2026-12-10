// Recovered from c_audience.cpp: salvo_area_check at 0x1fc410, 552 bytes.
// group2: table switch with the jump table in .rodata verified (fixed 2026-12-07)

#ifndef RECOVERED_SALVO_AREA_CHECK_CPP
#define RECOVERED_SALVO_AREA_CHECK_CPP

struct SALVO_AREA_TBL {
    int area;               // +0x0
    int m4;                 // +0x4
    int m8;                 // +0x8
    int mc;                 // +0xc
    int salvo_copper;       // +0x10 (type 2, salvo_rank_check)
    int salvo_silver;       // +0x14 (type 3)
    int salvo_gold;         // +0x18 (type 4)
    int m1c;                // +0x1c
    int m20;                // +0x20
};

class classAUDIENCE {
public:
    unsigned char _pad_0[0xc5c];
    int mc5c;               // +0xc5c
    int mSalvo_copper;      // +0xc60
    int mSalvo_silver;      // +0xc64
    int mSalvo_gold;        // +0xc68
    int mc6c;               // +0xc6c
    int mc70;               // +0xc70
    unsigned char _pad_c74[0x28];
    int mSalvo_max;         // +0xc9c

    int salvo_area_check(unsigned short area, unsigned char type);
};

extern unsigned char DAT_004be304;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_00551403;
extern SALVO_AREA_TBL DAT_0043fb10[];
extern SALVO_AREA_TBL DAT_004400e0[];
extern SALVO_AREA_TBL DAT_004406b0[];

int classAUDIENCE::salvo_area_check(unsigned short area, unsigned char type)
{
    SALVO_AREA_TBL *pTbl;
    int ret;
    int i;

    i = 0;
    ret = -1;
    switch (DAT_004be304) {
    default:
        pTbl = DAT_0043fb10;
        break;
    case 1:
        pTbl = DAT_004400e0;
        break;
    case 2:
        pTbl = DAT_004406b0;
        break;
    }
    for (; pTbl[i].area >= 0; i++) {
        if (pTbl[i].area != area) continue;
        switch (type) {
        case 7:
            ret = pTbl[i].m4;
            break;
        case 0:
            ret = pTbl[i].m8;
            if ((DAT_00551403 & 0x5e) == 0x5e) ret = pTbl[i].mc;
            break;
        case 1:
            ret = pTbl[i].m8;
            if ((DAT_00551403 & 0x5e) == 0x5e) ret = pTbl[i].mc;
            break;
        case 2:
            ret = pTbl[i].salvo_copper;
            break;
        case 3:
            ret = pTbl[i].salvo_silver;
            break;
        case 4:
            ret = pTbl[i].salvo_gold;
            break;
        case 5:
            ret = pTbl[i].m1c;
            break;
        case 6:
            ret = pTbl[i].m20;
            break;
        default:
            ret = 0;
            break;
        }
        if (DAT_004be2e8 == area && mSalvo_max <= 0) {
            mSalvo_max = pTbl[i].m4;
            mc5c = pTbl[i].m8;
            mSalvo_copper = pTbl[i].salvo_copper;
            mSalvo_silver = pTbl[i].salvo_silver;
            mSalvo_gold = pTbl[i].salvo_gold;
            mc6c = pTbl[i].m1c;
            mc70 = pTbl[i].m20;
        }
        break;
    }
    return ret;
}

#endif
