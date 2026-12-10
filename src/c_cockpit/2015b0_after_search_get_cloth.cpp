// Recovered from c_cockpit.cpp: after_search_get_cloth at 0x2015b0, 904 bytes.
// big10 clean C

#ifndef RECOVERED_AFTER_SEARCH_GET_CLOTH_CPP
#define RECOVERED_AFTER_SEARCH_GET_CLOTH_CPP

// after_search_get_cloth at 0x2015b0: the player strips the searched enemy's
// cloth: add the item, ask the enemy to drop it, play the sound and take the
// used tool away.

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mRno1;            // +0x2
};

class classWORK_MAN;
class classSCENARIO;
class classEMNPC_CORE;

struct SEARCH_WORK {
    unsigned char mItem;            // +0x0
    unsigned char _pad_1[3];
    classEMNPC_CORE *mpEm;          // +0x4
    unsigned char _pad_8[8];
};

extern classWORK_MAN DAT_004e69e0;
extern char DAT_00551c00;
extern signed char DAT_004ff879;
extern SEARCH_WORK DAT_004ff880[];
extern unsigned short DAT_004be338;
extern int DAT_004be30c;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004b0d20[] __attribute__((section(".sdata")));

#define SCENARIO ((classSCENARIO *)&DAT_00551c00)

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void item_add(classSCENARIO *, int, unsigned int, unsigned char);
extern "C" void item_sub(classSCENARIO *, int, unsigned int, unsigned char);
extern "C" void cloth_steal_req(classEMNPC_CORE *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline int pl_item_lv(void)
{
    bool main = true;
    int kind = (DAT_004be338 >> 4) & 0xf;

    if (kind != 0 && kind != 3) {
        main = false;
    }
    return main ? 0 : (kind == 1 ? 1 : 2);
}

void after_search_get_cloth(void)
{
    classPLAYER *pPl;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (pPl && DAT_004ff880[DAT_004ff879].mpEm) {
        item_add(SCENARIO, pl_item_lv(), DAT_004ff880[DAT_004ff879].mItem, 1);
        cloth_steal_req(DAT_004ff880[DAT_004ff879].mpEm);
        if (DAT_004ff880[DAT_004ff879].mItem >= 13 || DAT_004ff880[DAT_004ff879].mItem < 8) return;
        {
            DAT_004be30c = DAT_004b0d20[DAT_004ff880[DAT_004ff879].mItem];
            if (DAT_004be30c == 19) {
                se_call(0x0b010d00, 22800, 0, 0, 0, 0);
            } else {
                se_call(0x0b040d00, 22800, 0, 0, 0, 0);
            }
            DAT_004ea16c |= 0x100;
            switch (pPl->mRno1) {
            case 17:
                item_sub(SCENARIO, pl_item_lv(), 10, 1);
                break;
            case 19:
                item_sub(SCENARIO, pl_item_lv(), 9, 1);
                break;
            case 20:
                item_sub(SCENARIO, pl_item_lv(), 8, 1);
                break;
            case 21:
                item_sub(SCENARIO, pl_item_lv(), 12, 1);
                break;
            case 16:
                break;
            }
        }
    }
}

#endif
