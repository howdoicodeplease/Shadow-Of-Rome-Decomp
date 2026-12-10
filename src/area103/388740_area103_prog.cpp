// Recovered from area103.cpp: area103_prog at 0x388740, 2380 bytes.
// group3 clean C

#ifndef RECOVERED_AREA103_PROG_CPP
#define RECOVERED_AREA103_PROG_CPP

// area103_prog at 0x388740, 2380 bytes (area103.cpp).

struct COLOSSEUM_INFO;
struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short Flags;
};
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
class classAREA {
public:
    unsigned char m0;
    unsigned char _pad_1[7];
    short m8;
    unsigned char _pad_a[0x3b - 0xa];
    unsigned char m3b;
    int area_jump_req_set(unsigned char, unsigned short, unsigned char, unsigned char);
};
class classWORLD_ROUTE {
public:
    void *area_escape_disable(int, unsigned char *);
    int area_rect_suspend_set(int, int, float *, float *);
};
class classENEMY_MAN {
public:
    int om_set_by_file(int);
    int scene_set_num_get(int);
    int scene_kill_cnt_get(int);
};
class classACT_ATR {
public:
    ACT_ATR_PARAM *data_get(unsigned char, unsigned char, unsigned char);
    void *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char);
};
class classCOLOSSEUM {
public:
    void area_init(COLOSSEUM_INFO *, int);
    int move(int);
    int all_die_check(int);
};

struct GAME_FLAG {
    unsigned int mFlag[0xb5];
};

extern classWORLD_ROUTE DAT_00526f50;
extern classENEMY_MAN DAT_004e7ce0;
extern classACT_ATR DAT_004e8080;
extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_0047a7c0;
extern GAME_FLAG DAT_00552230;
extern unsigned int DAT_00552548;
extern unsigned char DAT_0047a870[];
extern float DAT_0047a7f0[4];
extern float DAT_0047a800[4];
extern float DAT_0047a810[4];
extern float DAT_0047a820[4];
extern float DAT_0047a830[4];
extern float DAT_0047a840[4];
extern float DAT_0047a850[4];
extern float DAT_0047a860[4];
extern unsigned char DAT_00476870[];
extern void *DAT_0055f8ec;
extern int DAT_005558d0;
extern short DAT_004be2e0;
extern short DAT_004be2e4;
extern unsigned char DAT_004be2fc;
extern short DAT_004be55a;
extern unsigned char DAT_004be200[];
extern unsigned int DAT_0053e304;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_0055f84a;
extern unsigned char DAT_004b1f00 __attribute__((section(".sdata")));

void *Kill_floor_set(float *, float *, int);
int Set_snow(unsigned int);
void Torch_SE_Controler_103(int);

#define FLAG (DAT_00552230.mFlag)
#define VFLAG(n) (*(volatile unsigned int *)&DAT_00552230.mFlag[n])

static inline unsigned char item_lv(unsigned short kind)
{
    return (((kind >> 4) & 0xf) == 0 || ((kind >> 4) & 0xf) == 3) ? (unsigned char)0
         : (((kind >> 4) & 0xf) == 1 ? (unsigned char)1 : (unsigned char)2);
}

void area103_prog(classAREA *pArea, int rno)
{
    ACT_ATR_PARAM *pAtr;
    int j;
    int i;

    if (rno == 0) {
        pArea->m3b = 1;
        DAT_00526f50.area_escape_disable(-1, DAT_0047a870);
        DAT_005558d0 = 1;
        Kill_floor_set(DAT_0047a7f0, DAT_0047a800, 1);
        if (DAT_00552548 & 4) {
            if ((pAtr = DAT_004e8080.data_get(5, 0, 255)))
                pAtr->Flags |= 2;
            DAT_004e7ce0.om_set_by_file(2);
        } else {
            DAT_004e7ce0.om_set_by_file(1);
        }
        if (DAT_00552548 & 8) {
            if ((pAtr = DAT_004e8080.data_get(5, 1, 255)))
                pAtr->Flags |= 2;
            DAT_004e7ce0.om_set_by_file(4);
        } else {
            DAT_004e7ce0.om_set_by_file(3);
        }
        switch (DAT_004be2e0) {
        case 0:
            Set_snow(0);
            DAT_0055f830.area_init(&DAT_0047a7c0, 1);
            VFLAG(2) &= ~0x400;
            VFLAG(2) &= ~0x800;
            VFLAG(2) &= ~0x40;
            VFLAG(2) &= ~0x80;
            DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0047a810, DAT_0047a820);
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0047a830, DAT_0047a840);
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0047a850, DAT_0047a860);
            DAT_004b1f00 = 0;
            Torch_SE_Controler_103(rno);
            break;
        case 2:
            Set_snow(0);
            DAT_0055f8ec = DAT_00476870;
            FLAG[2] &= ~0x400;
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0047a810, DAT_0047a820);
            DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0047a830, DAT_0047a840);
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0047a850, DAT_0047a860);
            Torch_SE_Controler_103(rno);
            break;
        case 4:
            Set_snow(0);
            DAT_0055f8ec = DAT_00476870;
            FLAG[2] &= ~0x800;
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0047a810, DAT_0047a820);
            DAT_00526f50.area_rect_suspend_set(1, -1, DAT_0047a830, DAT_0047a840);
            DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0047a850, DAT_0047a860);
            Torch_SE_Controler_103(rno);
            break;
        case 1:
            pArea->m8 = 3;
            DAT_00552548 |= 4;
            DAT_0053e304 |= 0x8000;
            break;
        case 3:
            pArea->m8 = 3;
            DAT_00552548 |= 8;
            DAT_0053e304 |= 0x8000;
            break;
        }
    } else {
        if ((signed char)DAT_0055f830.move(0)) {
            for (i = 0; i < 4; i++) {
                PL_DATA *pPl = (PL_DATA *)(DAT_004be200 + i * 0x88);
                for (j = 0; j < 13; j++) {
                    pPl->slot[j].no = -1;
                    pPl->slot[j].num = 0;
                    pPl->slot[j].flag = 0xffff;
                }
                if (item_lv(pPl->kind) == 1) {
                    pPl->slot[12].no = DAT_004be55a;
                    pPl->slot[12].num = 0;
                    pPl->slot[12].flag = 0xffff;
                }
            }
            DAT_004be2fc = 0;
            pArea->area_jump_req_set(4, 7, 8, 255);
        }
        switch (DAT_004be2e0) {
        case 0:
            Torch_SE_Controler_103(rno);
            break;
        case 2:
            if (!(DAT_004b1f00 & 1) && DAT_0055f830.all_die_check(2)) {
                FLAG[2] |= 0x40;
                DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0047a810, DAT_0047a820);
                if (FLAG[2] & 0x80)
                    DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0047a850, DAT_0047a860);
                DAT_004b1f00 |= 1;
            }
            Torch_SE_Controler_103(rno);
            break;
        case 4:
            if (!(DAT_004b1f00 & 2) && DAT_0055f830.all_die_check(3)) {
                FLAG[2] |= 0x80;
                DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0047a810, DAT_0047a820);
                if (FLAG[2] & 0x40)
                    DAT_00526f50.area_rect_suspend_set(0, -1, DAT_0047a830, DAT_0047a840);
                DAT_004b1f00 |= 2;
            }
            Torch_SE_Controler_103(rno);
            break;
        case 1:
        case 3:
            if (pArea->m0 == 0) {
                if (--pArea->m8 == 0) {
                    pArea->m0++;
                    pArea->m8 = 10;
                    Set_snow(0);
                }
            } else if ((pArea->m0 & 0xff) == 1) {
                if (--pArea->m8 == 0) {
                    pArea->m0++;
                    if (DAT_004be2e0 == 1)
                        FLAG[2] |= 0x400;
                    else
                        FLAG[2] |= 0x800;
                    DAT_0053e304 &= ~0x8000;
                }
            }
            break;
        }
        if (pArea->m0 == 0 && (FLAG[2] & 0x40) && (FLAG[2] & 0x80)) {
            if (DAT_004e7ce0.scene_set_num_get(1) == DAT_004e7ce0.scene_kill_cnt_get(1)) {
                pArea->m0++;
                DAT_0055f84a = 1;
            }
        }
        if (!(DAT_004ea16c & 0x40000000)) {
            if (DAT_004e8080.act_atr_check(0, 5, 0, 255) && !(DAT_00552548 & 1)) {
                DAT_00552548 |= 1;
                DAT_004be2e4 = 1;
                DAT_004ea16c |= 0x8000;
            }
            if (DAT_004e8080.act_atr_check(0, 5, 1, 255) && !(DAT_00552548 & 2)) {
                DAT_00552548 |= 2;
                DAT_004be2e4 = 3;
                DAT_004ea16c |= 0x8000;
            }
        }
    }
}

#endif
