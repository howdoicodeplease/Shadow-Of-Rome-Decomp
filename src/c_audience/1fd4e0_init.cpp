// Recovered from c_audience.cpp: init at 0x1fd4e0, 1356 bytes.
// classAUDIENCE::init: audience work set-up, reset() inlined

// init at 0x1fd4e0, 1356 bytes.
// classAUDIENCE::init: sets up the audience work for the arena. Saves or
// restores the anti-flicker screen effect, clears the cheer works, picks the
// reaction tables for the arena and the difficulty, loads the area's salvo
// limits, then resets the salvo meter (type 0 = new battle, else continue).

#ifndef RECOVERED_INIT_CPP
#define RECOVERED_INIT_CPP

class classWORK_MAN;
class classPLAYER;
class classCOCKPIT;
class classSCREFC;
struct SCREFC_HDR;
enum SCREFC_ID { SCREFC_ID_6 = 6 };

struct SCREFC_ANTI_FLICKER {
    unsigned char _pad_0[8];
    int m8;                        // +0x8
    unsigned char _pad_c[4];
    unsigned int mColor;           // +0x10
    int mX0;                       // +0x14
    int mY0;                       // +0x18
    int mX1;                       // +0x1c
    int mY1;                       // +0x20
    unsigned char _pad_24[4];
};

struct AUD_WORK {
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1[0x5f];
};

struct AUD_SE_TBL {
    unsigned int mSe;              // +0x00
    unsigned char _pad_4[0x14];
};

struct AUD_AREA_TBL {
    int mArea_no;                  // +0x00
    int mSalvo_max;                // +0x04
    int m08;                       // +0x08
    int m0c;                       // +0x0c
    int m10;                       // +0x10
    int m14;                       // +0x14
    int m18;                       // +0x18
    int m1c;                       // +0x1c
    int m20;                       // +0x20
};

struct AUD_TBL;

class classAUDIENCE {
public:
    long m0;                       // +0x000
    unsigned char _pad_8[8];
    AUD_WORK mWork[32];            // +0x010
    unsigned char _pad_c10[0xc38 - 0xc10];
    AUD_TBL *mpTbl0;               // +0xc38
    AUD_TBL *mpTbl1;               // +0xc3c
    AUD_TBL *mpTbl2;               // +0xc40
    AUD_SE_TBL *mpSe;              // +0xc44
    AUD_TBL *mpTbl4;               // +0xc48
    AUD_AREA_TBL *mpArea;          // +0xc4c
    unsigned char mLevel;          // +0xc50
    unsigned char mLevel_next;     // +0xc51
    unsigned char mBlur_flag;      // +0xc52
    unsigned char _pad_c53;
    unsigned char mMode;           // +0xc54
    unsigned char mc55;            // +0xc55
    short mTimer;                  // +0xc56
    short mc58;                    // +0xc58
    short mc5a;                    // +0xc5a
    int mc5c;                      // +0xc5c
    int mc60;                      // +0xc60
    int mc64;                      // +0xc64
    int mc68;                      // +0xc68
    int mc6c;                      // +0xc6c
    int mc70;                      // +0xc70
    int mc74;                      // +0xc74
    int mc78;                      // +0xc78
    int mc7c;                      // +0xc7c
    int mc80;                      // +0xc80
    int mc84;                      // +0xc84
    int mc88;                      // +0xc88
    int mc8c;                      // +0xc8c
    int mc90;                      // +0xc90
    int mc94;                      // +0xc94
    int mSalvo;                    // +0xc98
    int mSalvo_max;                // +0xc9c
    int mPoint;                    // +0xca0
    int mTotal;                    // +0xca4
    int mca8;                      // +0xca8
    int mcac;                      // +0xcac
    int mcb0;                      // +0xcb0
    int mcb4;                      // +0xcb4
    int mcb8;                      // +0xcb8
    int mcbc[4];                   // +0xcbc
    unsigned char mccc;            // +0xccc
    unsigned char mccd;            // +0xccd
    short mcce;                    // +0xcce
    long mcd0;                     // +0xcd0
    unsigned char mcd8;            // +0xcd8
    unsigned char mcd9;            // +0xcd9
    unsigned char mcda;            // +0xcda
    unsigned char mcdb;            // +0xcdb
    short mcdc;                    // +0xcdc
    short mcde;                    // +0xcde
    long mce0;                     // +0xce0
    signed char mce8;              // +0xce8
    signed char mce9;              // +0xce9
    int reset(int type);
    int init(int type);
};

extern classWORK_MAN DAT_004e69e0;
extern classSCREFC DAT_00547280;
extern SCREFC_ANTI_FLICKER DAT_004ff530;
extern classCOCKPIT DAT_004ff610;
extern AUD_TBL DAT_0043f6f0, DAT_0043f7d0, DAT_0043f310, DAT_0043f950;
extern AUD_TBL DAT_0043f760, DAT_0043f890, DAT_0043f480, DAT_0043fa30;
extern AUD_SE_TBL DAT_0043f5f0[], DAT_0043f670[];
extern AUD_AREA_TBL DAT_0043fb10[], DAT_004400e0[], DAT_004406b0[];
extern unsigned short DAT_004be2e8;

// The area number is read twice, once as a plain global and once through
// the game work; the original reloads it for the table search.
struct GAME_WORK {
    unsigned char _pad_0[0xe8];
    unsigned short mStage;         // +0xe8
};
extern GAME_WORK DAT_004be200;
extern unsigned char DAT_004be304;
extern unsigned char DAT_00551403;
extern int DAT_00552660;
extern int DAT_00552664;
extern unsigned int DAT_004ea19c;

extern "C" {
classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
SCREFC_HDR *get_effect(classSCREFC *, SCREFC_ID, SCREFC_HDR *);
void *FUN_00125ba0(void *, const void *, unsigned int);
void salvo_disp_init(classCOCKPIT *, int, int, int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
}

inline int classAUDIENCE::reset(int type)
{
    int lv;

    if (type == 0) {
        mPoint = 0;
        mLevel_next = 1;
        mLevel = 1;
        mSalvo = mLevel * mSalvo_max / 4;
        mMode = 0;
    } else {
        mPoint = DAT_00552660;
        lv = (mSalvo_max > mPoint) ? mPoint * 5 / mSalvo_max : 4;
        mLevel_next = lv;
        mLevel = lv;
        if (mMode == 3 || mMode == 4)
            mTimer = 20;
    }
    mTotal = DAT_00552664 + mPoint;
    salvo_disp_init(&DAT_004ff610, mSalvo_max, mLevel * mSalvo_max / 4, type);
    return 0;
}

int classAUDIENCE::init(int type)
{
    SCREFC_ANTI_FLICKER *pEfc;
    SCREFC_ANTI_FLICKER *pEfc2;
    int i;

    get_pl_work_adr(&DAT_004e69e0, 0, 0);
    pEfc = (SCREFC_ANTI_FLICKER *)get_effect(&DAT_00547280, SCREFC_ID_6, 0);
    if (pEfc) {
        if (type == 0) {
            FUN_00125ba0(&DAT_004ff530, pEfc, sizeof(SCREFC_ANTI_FLICKER));
        } else if (mBlur_flag == 1) {
            mBlur_flag = 0;
            pEfc2 = &DAT_004ff530;
            if (pEfc2) {
                pEfc->mY0 = pEfc2->mY0;
                pEfc->mY1 = pEfc2->mY1;
                pEfc->mX0 = pEfc2->mX0;
                pEfc->mX1 = pEfc2->mX1;
                pEfc->mColor = pEfc2->mColor;
            }
            pEfc->m8 = 0;
        } else {
            FUN_00125ba0(&DAT_004ff530, pEfc, sizeof(SCREFC_ANTI_FLICKER));
        }
    }
    for (i = 0; i < 32; i++) {
        mWork[i].mFlag = 0;
    }
    mcbc[0] = -1;
    mcbc[1] = -1;
    mcbc[2] = -1;
    mcbc[3] = -1;
    m0 = 0;
    mTimer = 0;
    mBlur_flag = 0;
    mc5a = 0;
    if (type == 0) {
        mc90 = 0;
        mc94 = 0;
        mc8c = 0;
        mc88 = 0;
        mc84 = 0;
        mcb8 = 0;
        mcb4 = 0;
        mMode = 0;
        mc55 = 255;
    }
    mc80 = 0;
    mc7c = 0;
    mc78 = 0;
    mc74 = 0;
    mc58 = 0;
    mca8 = 180;
    mcac = 0;
    mcb0 = 0;
    if ((DAT_004be2e8 & 0xff0) != 48) {
        mpTbl0 = &DAT_0043f6f0;
        mpTbl1 = &DAT_0043f7d0;
        mpTbl2 = &DAT_0043f310;
        mpSe = DAT_0043f5f0;
        mpTbl4 = &DAT_0043f950;
    } else {
        mpTbl0 = &DAT_0043f760;
        mpTbl1 = &DAT_0043f890;
        mpTbl2 = &DAT_0043f480;
        mpSe = DAT_0043f670;
        mpTbl4 = &DAT_0043fa30;
    }
    switch (DAT_004be304) {
    default:
        mpArea = DAT_0043fb10;
        break;
    case 1:
        mpArea = DAT_004400e0;
        break;
    case 2:
        mpArea = DAT_004406b0;
        break;
    }
    for (i = 0; mpArea[i].mArea_no >= 0; i++) {
        if (DAT_004be200.mStage == mpArea[i].mArea_no) {
            break;
        }
    }
    if (mpArea[i].mArea_no < 0) {
        i = 0;
    }
    mSalvo_max = mpArea[i].mSalvo_max;
    mc5c = mpArea[i].m08;
    if ((DAT_00551403 & 0x5e) == 0x5e) {
        mc5c = mpArea[i].m0c;
    }
    mc60 = mpArea[i].m10;
    mc64 = mpArea[i].m14;
    mc68 = mpArea[i].m18;
    mc6c = mpArea[i].m1c;
    mc70 = mpArea[i].m20;
    mccc = 0;
    mccd = 0;
    mcce = 0;
    mcd0 = 0;
    mcd8 = 0;
    mcdb = 0;
    mcda = 0;
    mcd9 = 0;
    mcde = 0;
    mcdc = 0;
    mce0 = 0;
    mce8 = -1;
    mce9 = -1;
    reset(type);
    salvo_disp_init(&DAT_004ff610, mSalvo_max, mLevel * mSalvo_max / 4, type);
    if (DAT_004ea19c & 0x20000000) {
        return 0;
    }
    if (mpSe != 0) {
        se_call(mpSe[mLevel].mSe, (unsigned int)this, 0, 0, 0, 0);
    }
    return 0;
}

#endif
