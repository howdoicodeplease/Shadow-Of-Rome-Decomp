// Recovered from c_cockpit.cpp: entry at 0x20c230, 2920 bytes.
// classCOCKPIT::entry

// classCOCKPIT::entry at 0x20c230, 2920 bytes (c_cockpit.cpp).

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

#include "include/vu0.h"

class classAUDIENCE;
class classITEM_DISP;
class classMESSAGE;
class classPRIM_OT;
class classWORK_MAN;

class classOBJ {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x10 - 3];
    classOBJ * mp10;               // +0x10
    unsigned char _pad_14[0x1a - 0x14];
    unsigned char m1a;             // +0x1a
    unsigned char _pad_1b[0x20 - 0x1b];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x64 - 0x28];
    unsigned short mItem_id;       // +0x64
    unsigned char _pad_66[0x380 - 0x66];
    short mLife_max;               // +0x380
    short mLife;                   // +0x382
    unsigned char _pad_384[0x696 - 0x384];
    unsigned char mIcon_id;        // +0x696
};
typedef classOBJ classPLAYER;
typedef classOBJ classCHARACTER;
typedef classOBJ classWEAPON;

struct GAUGE_PARAM {
    unsigned char m0;
    unsigned char mType;
};

class classGAUGE {
public:
    GAUGE_PARAM * mpParam;         // +0x0
    void * mpTex_handle;           // +0x4
    unsigned char mBe_flag;        // +0x8
    unsigned char _pad_9[136 - 9];
};

struct ROUND_WORK {
    unsigned int Type;
    int Id_Type;
    classOBJ * Addr;
    float Dist;
};

struct REG {
    unsigned int m0;
    unsigned int m4;
    unsigned long m8;
};

class classCOCKPIT {
public:
    unsigned char _pad_0[0x268];
    unsigned char mItem_num;       // +0x268
    signed char mItem_cnt;         // +0x269
    unsigned char _pad_26a[2];
    ROUND_WORK mRound_item[5];     // +0x26c
    classGAUGE mGauge[4];          // +0x2bc
    unsigned char mL1_flg;         // +0x4dc
    unsigned char _pad_4dd[0x43ac - 0x4dd];
    unsigned char mRno0;           // +0x43ac
    unsigned char _pad_43ad[0x440c - 0x43ad];
    unsigned short mGauge_timer;   // +0x440c
    unsigned char _pad_440e[2];
    float mEntry_alpha_rate;       // +0x4410
    void entry(void);
};

struct PL_TBL {
    classOBJ * pObj;
    int _pad[3];
};

extern float DAT_004b1c3c __attribute__((section(".sdata")));
extern int DAT_004e69e0;
extern int DAT_004f0800;
extern int DAT_004fe920;
extern classCOCKPIT DAT_004ff610;
extern int DAT_004f0830;
extern unsigned char DAT_00436170[];
extern unsigned long DAT_00434570[];
extern REG * DAT_004ecd3c;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ea19c;
extern unsigned char DAT_00551404;
extern unsigned char DAT_0055140f;
extern unsigned short DAT_004be8e8;
extern signed char DAT_004ff879;
extern PL_TBL DAT_004ff884[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void FUN_001378e0(classPRIM_OT *, void *, unsigned int);
extern "C" void FUN_00205440(classITEM_DISP *);
extern "C" void entry00_life_gauge(classGAUGE *, int, float);
extern "C" void entry01_npc_life_gauge(classGAUGE *, int, float);
extern "C" void entry01_boss_life_gauge(classGAUGE *, int, float);
extern "C" void race_mode_disp(classCOCKPIT *);
extern "C" int salvo_area_check(classAUDIENCE *, unsigned short, unsigned char);
extern "C" int level_disp_trans(classCOCKPIT *);
extern "C" short mess_print(classMESSAGE *, unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
extern "C" void entry_arrow(classCOCKPIT *, int, unsigned int, int, unsigned char);
extern "C" void select_cursor_disp(void);
extern "C" unsigned char key_search_all_disp(void);
extern "C" unsigned char Rudis_search_all_disp(void);

static inline void gauge_entry(classGAUGE * pGauge, int no, float alpha)
{
    switch (pGauge->mpParam->mType) {
    case 0:
        entry00_life_gauge(pGauge, no, alpha);
        break;
    case 1:
        entry01_npc_life_gauge(pGauge, no, alpha);
        break;
    case 2:
        entry01_boss_life_gauge(pGauge, no, alpha);
        break;
    }
}

#define icon_alpha DAT_004b1c3c

#define PRIM_REG(v)                                                         \
    {                                                                       \
        pReg = DAT_004ecd3c;                                                \
        pReg->m0 = 0x80000000;                                              \
        pReg->m4 = 0x4100047;                                               \
        pReg->m8 = (v);                                                     \
        FUN_001378e0((classPRIM_OT *)&DAT_004f0800, pReg, 6);               \
        DAT_004ecd3c = pReg + 1;                                            \
    }

#define MESS_COL() (DAT_00551404 != 1 ? 153 : 136)
#define MESS_LANG() (DAT_0055140f ? 3 : 0)

void classCOCKPIT::entry(void)
{
    REG * pReg;
    unsigned char i;
    unsigned int item_id;
    unsigned int icon_id;
    classPLAYER * pPl;
    classCHARACTER * pChr;
    unsigned char disp_flg;
    classWEAPON * pWeapon;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    if (!pPl) return;
    PRIM_REG(0x517fd);
    PRIM_REG(0x50000);
    FUN_00205440((classITEM_DISP *)this);
    gauge_entry(&mGauge[0], mGauge_timer, mEntry_alpha_rate);
    for (i = 1; i < 4; i++) {
        if (mGauge[i].mBe_flag) {
            gauge_entry(&mGauge[i], i - 1, mEntry_alpha_rate);
        }
    }
    if (pPl->mId == 3 || pPl->mId == 10) {
        race_mode_disp(this);
    }
    if (!(DAT_004ea19c & 0x20000000) && salvo_area_check((classAUDIENCE *)&DAT_004fe920, DAT_004be8e8, 255) >= 0) {
        level_disp_trans(&DAT_004ff610);
    }
    icon_alpha = 1.0f;
    if (mItem_num > 0) {
        for (i = 0; i < mItem_num; i++) {
            if (DAT_004ea16c & 0x40000) {
                if (i == mItem_cnt) {
                    disp_flg = 1;
                } else {
                    disp_flg = 0;
                }
            } else {
                disp_flg = 0;
            }
            switch (mRound_item[i].Type & 0xffff) {
            case 8:
                if (!(DAT_004ea170 & 0x8000) && (DAT_004ea16c & 0x40)) {
                    switch (mRound_item[i].Id_Type >> 8) {
                    case 0:
                    case 3:
                    case 4:
                        mess_print((classMESSAGE *)&DAT_004f0830, 671, MESS_LANG(), 92, 200 + i * 20, MESS_COL() | 0x3000, 0xfffffc, 96);
                        mess_print((classMESSAGE *)&DAT_004f0830, mRound_item[i].Id_Type & 0xff, MESS_LANG(), 92, 200 + i * 20, MESS_COL() | 0x3000, 0xfffffc, 96);
                        mess_print((classMESSAGE *)&DAT_004f0830, 674, MESS_LANG(), 0, 0, MESS_COL() | 0x2000, 0xfffffc, 96);
                        break;
                    case 1:
                        mess_print((classMESSAGE *)&DAT_004f0830, 672, MESS_LANG(), 92, 200 + i * 20, MESS_COL() | 0x2000, 0xfffffc, 96);
                        break;
                    case 2:
                        mess_print((classMESSAGE *)&DAT_004f0830, 673, MESS_LANG(), 92, 200 + i * 20, MESS_COL() | 0x2000, 0xfffffc, 96);
                        break;
                    }
                }
                break;
            case 1:
                pChr = mRound_item[i].Addr;
                if (mRound_item[i].Type & 0x80000000) disp_flg |= 0x80;
                entry_arrow(this, i, DAT_00436170[pChr->mId],
                            (DAT_00434570[pChr->mId] & 3) ? pChr->mLife * 40 / pChr->mLife_max : -1, disp_flg);
                break;
            case 2:
                pWeapon = mRound_item[i].Addr;
                entry_arrow(this, i, pWeapon->mIcon_id, -1, disp_flg);
                break;
            case 3:
                switch (mRound_item[i].Id_Type >> 8) {
                case 0:
                case 4:
                case 6:
                case 7:
                case 10:
                    break;
                case 1:
                    if (mRound_item[i].Type & 0x80000000) disp_flg |= 0x80;
                    switch (mRound_item[i].Id_Type & 0xff) {
                    case 4:
                    case 5:
                        item_id = 256;
                        break;
                    default:
                        item_id = mRound_item[i].Addr->mItem_id;
                        break;
                    }
                    if (!item_id) {
                        entry_arrow(this, i, 257, -1, disp_flg);
                    } else if (item_id >= 256 && item_id < 263) {
                        entry_arrow(this, i, item_id, -1, disp_flg);
                    }
                    break;
                case 2:
                    item_id = mRound_item[i].Addr->mItem_id;
                    if (!item_id) {
                        switch (mRound_item[i].Id_Type & 0xf) {
                        case 0:
                        case 1:
                            icon_id = 256;
                            break;
                        case 2:
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                        case 8:
                        case 9:
                        default:
                            icon_id = 256;
                            break;
                        }
                        entry_arrow(this, i, icon_id, -1, disp_flg);
                    } else if (item_id >= 256 && item_id < 263) {
                        entry_arrow(this, i, item_id, -1, disp_flg);
                    }
                    break;
                case 3:
                    item_id = mRound_item[i].Addr->mItem_id;
                    if (!item_id) {
                        entry_arrow(this, i, 259, -1, disp_flg);
                    } else if (item_id >= 256 && item_id < 263) {
                        entry_arrow(this, i, item_id, -1, disp_flg);
                    }
                    break;
                case 5:
                    if (mRound_item[i].Type & 0x80000000) disp_flg |= 0x80;
                    item_id = mRound_item[i].Addr->mItem_id;
                    if (!item_id) {
                        entry_arrow(this, i, 257, -1, disp_flg);
                    } else if (item_id >= 256 && item_id < 263) {
                        entry_arrow(this, i, item_id, -1, disp_flg);
                    }
                    break;
                case 8:
                    {
                        classOBJ * pObj;
                        item_id = mRound_item[i].Addr->mItem_id;
                        pObj = DAT_004ff610.mRound_item[DAT_004ff610.mItem_cnt].Addr->mp10;
                        if (!item_id) {
                            if ((pPl->mId & 0xf0) == 0x10) {
                                if (!(pObj->m1a & 0x80) && (pPl->mCondition & 0x80)) {
                                    entry_arrow(this, i, 262, -1, disp_flg);
                                } else {
                                    entry_arrow(this, i, 259, -1, disp_flg);
                                }
                            } else {
                                entry_arrow(this, i, 259, -1, disp_flg);
                            }
                        } else if (item_id >= 256 && item_id < 263) {
                            entry_arrow(this, i, item_id, -1, disp_flg);
                        }
                    }
                    break;
                case 9:
                    item_id = mRound_item[i].Addr->mItem_id;
                    if (!item_id) {
                        entry_arrow(this, i, 257, -1, disp_flg);
                    } else if (item_id >= 256 && item_id < 263) {
                        entry_arrow(this, i, item_id, -1, disp_flg);
                    }
                    break;
                case 11:
                    if (mRound_item[i].Type & 0x80000000) disp_flg |= 0x80;
                    item_id = mRound_item[i].Addr->mItem_id;
                    if (!item_id) {
                        entry_arrow(this, i, 257, -1, disp_flg);
                    } else if (item_id >= 256 && item_id < 263) {
                        entry_arrow(this, i, item_id, -1, disp_flg);
                    }
                    break;
                }
                break;
            case 6:
                if (mRound_item[i].Type & 0x80000000) disp_flg |= 0x80;
                entry_arrow(this, i, 258, -1, disp_flg);
                break;
            case 4:
                entry_arrow(this, i, 260, -1, disp_flg);
                break;
            case 5:
                if (mRound_item[i].Type & 0x80000000) disp_flg |= 0x80;
                entry_arrow(this, i, mRound_item[i].Id_Type & 0xff, -1, disp_flg);
                break;
            case 7:
                if (mRound_item[i].Type & 0x80000000) disp_flg |= 0x80;
                entry_arrow(this, i, mRound_item[i].Id_Type & 0xff, -1, disp_flg);
                break;
            case 0:
                break;
            default:
                return;
            }
        }
        if (!(DAT_004ea170 & 0x8000) && (mRno0 == 3 || mRno0 == 4)) {
            select_cursor_disp();
        }
    }
    if (mL1_flg) {
        entry_arrow(this, -1, 0xffff, 0, 1);
        mL1_flg = 0;
    }
    key_search_all_disp();
    if (DAT_004be8e8 == 137) {
        Rudis_search_all_disp();
    }
    PRIM_REG(0x517fd);
    PRIM_REG(0x5000f);
}

#endif
