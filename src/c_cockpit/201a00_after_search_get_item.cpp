// Recovered from c_cockpit.cpp: after_search_get_item at 0x201a00, 436 bytes.
// after_search_get_item; big10's pl_item_lv bool-main form with int level param

#ifndef RECOVERED_AFTER_SEARCH_GET_ITEM_CPP
#define RECOVERED_AFTER_SEARCH_GET_ITEM_CPP

// after_search_get_item at 0x201a00 (c_cockpit.cpp).

class classWORK_MAN;
class classPLAYER;
struct ITEM_CARRY_INFO;

class classCHARACTER {
public:
    void item_info_free(ITEM_CARRY_INFO * pInfo);
};

class classSCENARIO {
public:
    unsigned char item_add(int admn_id, unsigned int no, unsigned char num);
};

struct SEARCH_ENTRY {
    classCHARACTER * pChr;
    int _pad[3];
};

struct SEARCH_ITEM {
    unsigned char mItem_no;
    unsigned char _pad[7];
};

struct CARRY_SLOT {
    unsigned char mInfo[8];
};

struct CKP_WORK {
    unsigned char _pad_0[0x43b0];
    CARRY_SLOT mCarry[1];           // +0x43b0
};

extern classWORK_MAN DAT_004e69e0;
extern signed char DAT_004ff879;
extern SEARCH_ENTRY DAT_004ff884[];
extern SEARCH_ITEM DAT_005039c2[];
extern CKP_WORK DAT_004ff610;
extern classSCENARIO DAT_00551c00;
extern unsigned short DAT_004be338;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_00441120[13];
extern unsigned int DAT_005524c4[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern int Item_mess_queue(unsigned char item_id, int, unsigned int type);

static inline int admn_id_get(void)
{
    bool main = true;
    int kind = (DAT_004be338 >> 4) & 0xf;

    if (kind != 0 && kind != 3) {
        main = false;
    }
    return main ? 0 : (kind == 1 ? 1 : 2);
}

static inline void flag_set(unsigned int no)
{
    DAT_005524c4[no >> 5] |= 1 << (no & 0x1f);
}

void after_search_get_item(void)
{
    unsigned char k;
    classPLAYER * pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl) {
        return;
    }
    if (!DAT_004ff884[DAT_004ff879].pChr) {
        return;
    }
    Item_mess_queue(DAT_005039c2[DAT_004ff879].mItem_no, 1, 0);
    DAT_00551c00.item_add(admn_id_get(), DAT_005039c2[DAT_004ff879].mItem_no, 1);
    DAT_004ff884[DAT_004ff879].pChr->item_info_free((ITEM_CARRY_INFO *)DAT_004ff610.mCarry[DAT_004ff879].mInfo);
    if (DAT_005039c2[DAT_004ff879].mItem_no == 4) {
        for (k = 0; k < 13; k++) {
            if (DAT_004be2e8 == DAT_00441120[k]) {
                break;
            }
        }
        flag_set(k + 176);
    }
}

#endif
