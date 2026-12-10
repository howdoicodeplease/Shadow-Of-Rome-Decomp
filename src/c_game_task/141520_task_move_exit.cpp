// Recovered from c_game_task.cpp: task_move_exit at 0x141520, 520 bytes.

#ifndef RECOVERED_TASK_MOVE_EXIT_CPP
#define RECOVERED_TASK_MOVE_EXIT_CPP

struct EQUIP_SLOT {
    short no;
    short num;
    short _pad_4;
    unsigned short flag;
};

struct PL_DATA {
    unsigned char _pad_0[0x138];
    unsigned short kind;
    unsigned char _pad_13a[0x154 - 0x13a];
    EQUIP_SLOT slot[13];
};

class classENEMY_MAN {
public:
    void unit_unlink_model_check(int flag);
};
class classWEAPON_MAN {
public:
    void store_world(void);
};
class classSAVEDATA {
public:
    void Save_SaveData(void);
};
class classSCREEN_EFFECT {
public:
    void init(void);
};

extern unsigned char DAT_004be200[];
extern unsigned short DAT_004be338;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern unsigned int DAT_004ea18c;
extern unsigned int DAT_004ea190;
extern unsigned int DAT_004ea194;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be2ea;
extern unsigned char DAT_004be2fc;
extern short DAT_004be55a;
extern classENEMY_MAN DAT_004e7ce0;
extern classWEAPON_MAN DAT_005558d0;
extern classSAVEDATA DAT_00551c00;
extern classSCREEN_EFFECT DAT_004e6980;

static inline unsigned char item_lv(unsigned short kind)
{
    return (((kind >> 4) & 0xf) == 0 || ((kind >> 4) & 0xf) == 3) ? (unsigned char)0
         : (((kind >> 4) & 0xf) == 1 ? (unsigned char)1 : (unsigned char)2);
}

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

class classGAME_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    void task_move_exit();
};

void classGAME_TASK::task_move_exit()
{
    int j;
    int i;

    DAT_004ea188 &= 0x9e7fff;
    DAT_004ea184 = DAT_004ea188 | DAT_004ea18c | DAT_004ea190 | DAT_004ea194;
    DAT_004e7ce0.unit_unlink_model_check(1);
    if (DAT_004be2ea != DAT_004be2e8) {
        if (pl_item_lv() == 1) {
            for (i = 0; i < 4; i++) {
                PL_DATA *pPl = (PL_DATA *)(DAT_004be200 + i * 0x88);
                for (j = 0; j < 13; j++) {
                    if (j != 10) {
                        pPl->slot[j].no = -1;
                        pPl->slot[j].num = 0;
                        pPl->slot[j].flag = 0xffff;
                    }
                }
                if (item_lv(pPl->kind) == 1) {
                    pPl->slot[12].no = DAT_004be55a;
                    pPl->slot[12].num = 0;
                    pPl->slot[12].flag = 0xffff;
                }
            }
            DAT_004be2fc = 2;
            DAT_004be2fc &= ~2;
        }
    }
    DAT_005558d0.store_world();
    DAT_00551c00.Save_SaveData();
    m0 = 2;
    m1 = 0;
    m2 = 0;
    m3 = 0;
    DAT_004e6980.init();
}

#endif
