// Recovered from efctblset.cpp: set_color at 0x3e8910, 248 bytes.
// set_color

#ifndef RECOVERED_SET_COLOR_CPP
#define RECOVERED_SET_COLOR_CPP

// set_color at 0x3e8910 (248 bytes, efctblset.cpp).

class classEFC_COLOR;

struct classCONFIGDATA {
    char pad0[3];
    unsigned char mAge_limit;
};

extern classCONFIGDATA Configdata;

struct EFC_TBL_PARAM {
    unsigned int m0;
    unsigned int mCol;         // +0x4
};

class classEFFECT {
public:
    unsigned char _pad_0[32];
    unsigned char mR;          // +0x20
    unsigned char mG;          // +0x21
};

extern unsigned char DAT_004938c0[];
extern unsigned char DAT_00568f50[];

extern "C" void efc_col_set(classEFC_COLOR *, classEFFECT *, unsigned int, unsigned int);

void set_color(EFC_TBL_PARAM * pTbl, classEFFECT * pEfc, unsigned short type)
{
    unsigned char tmp;
    unsigned int col_kind;
    unsigned char foot_id;

    foot_id = 255;
    col_kind = pTbl->mCol & 0xff000000;
    if (pTbl->mCol == 0x4000000)
        return;
    if (col_kind == 0x1000000) {
        foot_id = DAT_004938c0[type];
        efc_col_set((classEFC_COLOR *)DAT_00568f50, pEfc, foot_id, type);
    } else {
        efc_col_set((classEFC_COLOR *)DAT_00568f50, pEfc, pTbl->mCol, type);
    }
    if (pTbl->mCol == 0x2000000 || pTbl->mCol == 4 || pTbl->mCol == 0x2000005 || (pTbl->mCol == 0x1000000 && foot_id == 4)) {
        if (Configdata.mAge_limit & 0x20) {
            tmp = pEfc->mR;
            pEfc->mR = pEfc->mG;
            pEfc->mG = tmp;
        }
    }
}

#endif
