// Recovered from c_sub_task.cpp: item_use at 0x2ed410, 884 bytes.
// c_sub_task; switch on a block-scoped int id = item_id (gives the move a3,s0 switch copy) with the ternary on id, tail mask (unsigned int)item_id & 7, ret declared before pPl

// classSUB_TASK::item_use at 0x2ed410, 884 bytes.

#ifndef RECOVERED_ITEM_USE_CPP
#define RECOVERED_ITEM_USE_CPP

class classPLAYER {
public:
    unsigned char _pad_0[0x380];
    short mLife_max; // +0x380
    short mLife; // +0x382
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

class classSCENARIO {
public:
    unsigned char item_check(unsigned char, unsigned int);
    unsigned char item_sub(unsigned char, unsigned int, unsigned char);
};

class classSUB_TASK {
public:
    int item_use(unsigned char item_id);
};

extern classWORK_MAN DAT_004e69e0;
extern classSCENARIO DAT_00551c00;
extern unsigned char DAT_00552210[];
extern unsigned int DAT_00552234;
extern unsigned short DAT_004be338;
extern unsigned short DAT_004be2e8;
extern int DAT_004be30c;
extern int DAT_004be310;

extern int Pl_life_set(classPLAYER *, int, int);

// The player character kind is bits 4..7 of the save word.
static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

// The item level is 0 for the two main characters, 1 for kind 1 and 2 otherwise.
static inline unsigned char pl_item_lv(void)
{
    return pl_kind_is_main() ? (unsigned char)0
                             : (((DAT_004be338 >> 4) & 0xf) == 1 ? (unsigned char)1
                                                                 : (unsigned char)2);
}

int classSUB_TASK::item_use(unsigned char item_id)
{
    int ret;
    classPLAYER *pPl;

    ret = 0;
    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    if (!DAT_00551c00.item_check(pl_item_lv(), item_id))
        return 0;
    {
    int id = item_id;
    switch (id) {
    case 0:
    case 2:
        if (pPl && pPl->mLife != pPl->mLife_max) {
            Pl_life_set(pPl, id == 0 ? 512 : 2048, 0);
            DAT_00551c00.item_sub(pl_item_lv(), item_id, 1);
            ret = 1;
        }
        break;
    case 16:
        if (DAT_004be2e8 == 80)
            ret = 1;
        break;
    case 8:
    case 9:
    case 10:
        if ((unsigned char)DAT_00551c00.item_check(pl_item_lv(), item_id) != 0) {
            DAT_00551c00.item_sub(pl_item_lv(), item_id, 1);
            DAT_004be310 = 0;
            DAT_004be30c = 16;
            ret = 1;
            DAT_00552234 |= 0x20;
        }
        break;
    case 18:
        if (DAT_004be2e8 == 86)
            ret = 1;
        break;
    case 28:
        if (DAT_004be2e8 == 113)
            ret = 1;
        break;
    case 24:
        if (DAT_004be2e8 == 113)
            ret = 1;
        break;
    }
    }
    if (ret == 1)
        DAT_00552210[(unsigned int)item_id >> 3] |= (unsigned char)(1 << ((unsigned int)item_id & 7));
    return ret;
}

#endif
