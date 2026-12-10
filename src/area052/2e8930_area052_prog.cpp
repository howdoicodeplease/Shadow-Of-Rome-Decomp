// Recovered from area052.cpp: area052_prog at 0x2e8930, 1068 bytes.
// area052_prog

#ifndef RECOVERED_AREA052_PROG_CPP
#define RECOVERED_AREA052_PROG_CPP

#include "include/vu0.h"

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;
};

class classACT_ATR;
class classENEMY_MAN;
class classSCENARIO;
class classBGM_TASK;
class classOBJ_MODEL;
struct EM_APPEND_INFO;

class classAREA {
public:
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_4[12];
    unsigned char mBgm;
};

extern classAREA Area;
extern classACT_ATR DAT_004e8080;
extern classENEMY_MAN DAT_004e7ce0;
extern EM_APPEND_INFO DAT_00478cd0;
extern classSCENARIO DAT_00551c00;
extern classBGM_TASK DAT_00555680;
extern unsigned short DAT_004be338;
extern unsigned int DAT_00552230;
extern int DAT_005558d0;
extern short DAT_004f5742;
extern int DAT_004b1da0 __attribute__((section(".sdata")));
extern int DAT_004b1da4 __attribute__((section(".sdata")));

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" ACT_ATR_PARAM * data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void append_info_entry(classENEMY_MAN *, EM_APPEND_INFO *);
extern "C" int item_check(classSCENARIO *, unsigned char, unsigned int);
extern "C" classOBJ_MODEL * Item_obj_set(unsigned int, float *, int);
extern "C" void Torch_SE_Controler_052(int);
extern "C" void bgm_play_start(classBGM_TASK *, unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
extern "C" ACT_ATR_PARAM * act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int Item_mess_queue(unsigned char, unsigned int, unsigned int);
extern "C" void Call_Keyopen_SE(void);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" int scene_set_num_get(classENEMY_MAN *, int);
extern "C" int scene_die_cnt_get(classENEMY_MAN *, int);
extern "C" void bgm_play_end(classBGM_TASK *, unsigned char, unsigned char, float);

static inline bool pl_kind_is_main(void)
{
    return ((DAT_004be338 >> 4) & 0xf) == 0 || ((DAT_004be338 >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(void)
{
    unsigned char lv;

    if (pl_kind_is_main()) {
        return 0;
    }
    if (((DAT_004be338 >> 4) & 0xf) == 1) {
        lv = 1;
    } else {
        lv = 2;
    }
    return lv;
}

void area052_prog(classAREA *pArea, int rno)
{
    sceVu0FVECTOR key_pos = {5055.0f, 200.0f, 1105.0f, 0.0f};

    if (DAT_004b1da0 == 0) {
        se_call(0x40c00, 1313, 0, 0, 0, 0);
        DAT_004b1da0 = 300;
    }
    DAT_004b1da0--;
    if (DAT_004b1da4 == 0) {
        se_call(0x60c00, 1312, 0, 0, 0, 0);
        DAT_004b1da4 = 600;
    }
    DAT_004b1da4--;
    if (rno == 0) {
        pArea->mBgm = 0;
        DAT_005558d0 = 1;
        if (DAT_00552230 & 0x400) {
            ACT_ATR_PARAM *p = data_get(&DAT_004e8080, 5, 0, 255);
            if (p) p->mFlag |= 2;
        }
        if (!(DAT_00552230 & 0x800)) {
            append_info_entry(&DAT_004e7ce0, &DAT_00478cd0);
        }
        if (DAT_00552230 & 0x1000) {
            if (!item_check(&DAT_00551c00, pl_item_lv(), 17)) {
                Item_obj_set(17, key_pos, 0);
            }
        }
        Torch_SE_Controler_052(rno);
        return;
    }
    switch (Area.mRno0) {
    case 0:
        if (Area.mRno1 == 0 && (DAT_00552230 & 0x800)) {
            pArea->mBgm = 1;
            bgm_play_start(&DAT_00555680, 0, 8, 236, 0.0f, 0xda00, 0);
        }
        if (item_check(&DAT_00551c00, pl_item_lv(), 17)) {
            pArea->mRno0++;
            pArea->mRno1 = 0;
            pArea->mRno2 = 0;
            pArea->mRno3 = 0;
        } else if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
            Item_mess_queue(17, 1, 3);
        }
        break;
    case 1:
        if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
            ACT_ATR_PARAM *p;
            Item_mess_queue(17, 1, 1);
            p = data_get(&DAT_004e8080, 5, 0, 255);
            if (p) p->mFlag |= 2;
            pArea->mRno0++;
            Call_Keyopen_SE();
        }
        break;
    case 2:
        if (DAT_004f5742 == 0) {
            DAT_00552230 |= 0x400;
            area_jump_req_set(&Area, 1, 83, 0, 255);
        }
        break;
    }
    Torch_SE_Controler_052(rno);
    switch (pArea->mBgm) {
    case 0:
        break;
    case 1:
        if (scene_set_num_get(&DAT_004e7ce0, 1) == scene_die_cnt_get(&DAT_004e7ce0, 1)) {
            pArea->mBgm++;
            bgm_play_end(&DAT_00555680, 0, 1, 2.0f);
        }
        break;
    case 2:
        break;
    }
}

#endif
