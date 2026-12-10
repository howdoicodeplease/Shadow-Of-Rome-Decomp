// Recovered from area086.cpp: area086_prog at 0x3cc3c0, 980 bytes.
// area086 kill-count stages, slot reset loop as in area088

#ifndef RECOVERED_AREA086_PROG_CPP
#define RECOVERED_AREA086_PROG_CPP

class classCOLOSSEUM;
class classENEMY_MAN;
class classCTRL;
struct COLOSSEUM_INFO;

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
    unsigned char _pad_1[0x3b - 1];
    unsigned char m3b;
};

extern classCOLOSSEUM DAT_0055f830;
extern COLOSSEUM_INFO DAT_004850e0;
extern classENEMY_MAN DAT_004e7ce0;
extern unsigned char DAT_004be200[];
extern short DAT_004be55a;
extern unsigned char DAT_004be2fc;
extern unsigned char DAT_004be304;
extern unsigned char DAT_004c8ac1;
extern unsigned char DAT_0055f84a;
extern unsigned int DAT_00552548;
extern signed char DAT_004b18b4[] __attribute__((section(".sdata")));
extern signed char DAT_004b18b8[] __attribute__((section(".sdata")));
extern signed char DAT_004b18bc[] __attribute__((section(".sdata")));
extern signed char DAT_004b18c0[] __attribute__((section(".sdata")));

extern "C" void area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
extern "C" int move__14classCOLOSSEUMFi(classCOLOSSEUM *, int);
extern "C" classCTRL *Virtual_wall_set_ex(int, int, float, float, float, short, float, float, float, int);
extern "C" int scene_kill_cnt_get(classENEMY_MAN *, int);
extern "C" void scene_kill_cnt_clear(classENEMY_MAN *, int);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);

static inline unsigned char item_lv(unsigned short kind)
{
    return (((kind >> 4) & 0xf) == 0 || ((kind >> 4) & 0xf) == 3) ? (unsigned char)0
         : (((kind >> 4) & 0xf) == 1 ? (unsigned char)1 : (unsigned char)2);
}

void area086_prog(classAREA *pArea, int rno)
{
    signed char ret;
    int j;
    int i;

    if (rno == 0) {
        pArea->m3b = 1;
        area_init__14classCOLOSSEUMFP14COLOSSEUM_INFOi(&DAT_0055f830, &DAT_004850e0, 1);
        Virtual_wall_set_ex(0, 35, 4350.0f, -20.0f, 5986.0f, 0, 230.0f, 220.0f, 220.0f, 0);
        DAT_004c8ac1 = 5;
        pArea->m0 = 0;
    } else {
        switch (pArea->m0) {
        case 0:
            DAT_00552548 |= 1;
            pArea->m0++;
            break;
        case 1:
            ret = DAT_004b18b4[DAT_004be304];
            if (ret == scene_kill_cnt_get(&DAT_004e7ce0, 1)) {
                scene_kill_cnt_clear(&DAT_004e7ce0, 1);
                DAT_00552548 |= 2;
                pArea->m0++;
            }
            break;
        case 2:
            ret = DAT_004b18b8[DAT_004be304];
            if (ret == scene_kill_cnt_get(&DAT_004e7ce0, 1)) {
                scene_kill_cnt_clear(&DAT_004e7ce0, 1);
                DAT_00552548 |= 4;
                pArea->m0++;
            }
            break;
        case 3:
            ret = DAT_004b18bc[DAT_004be304];
            if (ret == scene_kill_cnt_get(&DAT_004e7ce0, 1)) {
                scene_kill_cnt_clear(&DAT_004e7ce0, 1);
                DAT_00552548 |= 8;
                pArea->m0++;
            }
            break;
        case 4:
            ret = DAT_004b18c0[DAT_004be304];
            if (ret == scene_kill_cnt_get(&DAT_004e7ce0, 1)) {
                pArea->m0 = 10;
            }
            break;
        case 10:
            break;
        }
        if (scene_kill_cnt_get(&DAT_004e7ce0, 2) && pArea->m0 == 10) {
            DAT_0055f84a = 1;
        }
        if ((signed char)move__14classCOLOSSEUMFi(&DAT_0055f830, 0)) {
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
            area_jump_req_set(pArea, 4, 7, 26, 255);
        }
    }
}

#endif
