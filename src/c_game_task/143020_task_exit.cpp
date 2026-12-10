// Recovered from c_game_task.cpp: task_exit at 0x143020, 3500 bytes.
// Fable clean C

// classGAME_TASK::task_exit at 0x143020, 3500 bytes (c_game_task.cpp).
// Leaves the game task: clears the pause flags, stops rumble and sound and
// chains to the next task chosen by the exit mode (title, credits, demo,
// shop, result, restart, omake ...).

#ifndef RECOVERED_TASK_EXIT_CPP
#define RECOVERED_TASK_EXIT_CPP

class classBGM_TASK;
class classENEMY_MAN;
class classMESSAGE;
class classPAD;
class classSAVEDATA;
class classTASK;
class classWEAPON_MAN;
class classWORK_MAN;

class classGAME_TASK {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    unsigned char m3;
    void task_exit(void);
};

extern classWORK_MAN DAT_004e69e0;
extern classPAD DAT_004bc400;
extern classBGM_TASK DAT_00555680;
extern classTASK DAT_004bd720;
extern classMESSAGE DAT_004f0830;
extern classSAVEDATA DAT_00551c00;
extern classSAVEDATA DAT_005542c0;
extern classSAVEDATA DAT_00552f60;
extern classENEMY_MAN DAT_004e7ce0;
extern classWEAPON_MAN DAT_005558d0;

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ea174;
extern unsigned int DAT_004ea178;
extern unsigned int DAT_004ea17c;
extern unsigned int DAT_004ea180;
extern unsigned int DAT_004ea184;
extern unsigned int DAT_004ea188;
extern unsigned int DAT_004ea18c;
extern unsigned int DAT_004ea190;
extern unsigned int DAT_004ea194;
extern short DAT_004be2e4;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_004be2ea;
extern unsigned short DAT_004be2ee;
extern unsigned char DAT_004be2f4;
extern unsigned char DAT_004be2f5;
extern unsigned char DAT_004be2f7;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be318;
extern unsigned short DAT_004be338;
extern unsigned char DAT_00552657;
extern unsigned char DAT_00507ec7;
extern short DAT_00554d2c;
extern short DAT_005539cc;

extern "C" {
void work_clear(classWORK_MAN *);
void vib_reset(classPAD *, int);
void secall_clear(unsigned char);
void bgm_play_end_all(classBGM_TASK *, unsigned char, float);
int bgm_fade_ck_all(classBGM_TASK *);
void sleep(classTASK *, unsigned char);
void chain(classTASK *, void (*)(void));
void set_scene_no(classSAVEDATA *, unsigned short, unsigned short);
int queue_update(classMESSAGE *, short, unsigned char);
void sevol_clear(void);
void Load_RestartData(classSAVEDATA *);
void Load_ContinueData(classSAVEDATA *);
void world_init(classENEMY_MAN *);
void FUN_00308930(classWEAPON_MAN *);
class classWORLD_ROUTE;
extern classWORLD_ROUTE DAT_00526f50;
void all_area_resume(classWORLD_ROUTE *);
void T1405c0(void); void T3f7220(void); void T21a7b0(void); void T2f72b0(void);
void T144150(void); void T30e3b0(void); void T336a90(void); void T348bd0(void);
void T3641e0(void); void T3dda90(void); void T3f87c0(void); void T2ed3c0(void);
void T3118d0(void); void T3fc430(void);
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

static inline void flag_clear(void)
{
    DAT_004ea184 = 0;
    DAT_004ea170 = 0;
    DAT_004ea188 = 0;
    DAT_004ea174 = 0;
    DAT_004ea18c = 0;
    DAT_004ea178 = 0;
    DAT_004ea190 = 0;
    DAT_004ea17c = 0;
    DAT_004ea194 = 0;
    DAT_004ea180 = 0;
}

static inline void bgm_end_wait(void)
{
    bgm_play_end_all(&DAT_00555680, 1, 1.0f);
    while (bgm_fade_ck_all(&DAT_00555680)) {
        sleep(&DAT_004bd720, 1);
    }
}

static inline void area_restore(void)
{
    DAT_00552657 = 0;
    DAT_004be2e8 = DAT_004be2ea;
    DAT_004be2f4 = DAT_004be2f5;
    if (DAT_004be2e4 >= 0) {
        set_scene_no(&DAT_00551c00, DAT_004be2e8, DAT_004be2e4);
    }
}

void classGAME_TASK::task_exit(void)
{
    m0 = 0;
    m1 = 0;
    m2 = 0;
    m3 = 0;
    *(volatile unsigned int *)&DAT_004ea16c &= ~0x1000000;
    *(volatile unsigned int *)&DAT_004ea16c &= ~0x1000;
    *(volatile unsigned int *)&DAT_004ea16c &= ~0x20;
    *(volatile unsigned int *)&DAT_004ea16c &= ~0x800;
    work_clear(&DAT_004e69e0);
    vib_reset(&DAT_004bc400, 0);
    DAT_004be2ee = DAT_004be2e8;
    DAT_004be2f7 = DAT_004be2f4;
    if (DAT_004be2f8 == 0) {
title:
        secall_clear(1);
        bgm_end_wait();
        flag_clear();
        chain(&DAT_004bd720, T1405c0);
    } else if (DAT_004be2f8 == 9) {
        secall_clear(1);
        bgm_end_wait();
        flag_clear();
        chain(&DAT_004bd720, T3f7220);
    } else if (DAT_004be2f8 == 2) {
        switch (DAT_004be2f9) {
        case 1:
        case 2:
            flag_clear();
            chain(&DAT_004bd720, T21a7b0);
            break;
        default:
            flag_clear();
            chain(&DAT_004bd720, T2f72b0);
            break;
        }
    } else if (DAT_004be2f8 == 3) {
        area_restore();
        flag_clear();
        queue_update(&DAT_004f0830, -1, 255);
        chain(&DAT_004bd720, T144150);
    } else if (DAT_004be2f8 == 5) {
        switch (DAT_004be2f9) {
        case 0:
            DAT_00552657 = 0;
            flag_clear();
            DAT_004be2f4 = DAT_004be2f5;
            chain(&DAT_004bd720, T30e3b0);
            break;
        case 2:
            flag_clear();
            DAT_004be2f4 = DAT_004be2f5;
            chain(&DAT_004bd720, T336a90);
            break;
        case 3:
            flag_clear();
            area_restore();
            chain(&DAT_004bd720, T348bd0);
            break;
        case 4:
            flag_clear();
            area_restore();
            chain(&DAT_004bd720, T3641e0);
            break;
        case 8:
            flag_clear();
            DAT_004be2f4 = DAT_004be2f5;
            chain(&DAT_004bd720, T3dda90);
            break;
        case 10:
            flag_clear();
            chain(&DAT_004bd720, T3f87c0);
            break;
        case 1:
        case 5:
        case 6:
        case 7:
        case 9:
            break;
        }
    } else if (DAT_004be2f8 == 4) {
        flag_clear();
        area_restore();
        chain(&DAT_004bd720, T2ed3c0);
    } else if (DAT_004be2f8 == 7) {
        flag_clear();
        area_restore();
        chain(&DAT_004bd720, T348bd0);
    } else if (DAT_004be2f8 == 6) {
        flag_clear();
        area_restore();
        chain(&DAT_004bd720, T3118d0);
    } else if (DAT_004be2f8 == 8) {
        sevol_clear();
        if (pl_item_lv() == 0) {
            Load_RestartData(&DAT_005542c0);
        } else {
            Load_ContinueData(&DAT_00552f60);
        }
        DAT_00507ec7 = 0;
        world_init(&DAT_004e7ce0);
        FUN_00308930(&DAT_005558d0);
        all_area_resume(&DAT_00526f50);
        if (pl_item_lv() == 0 && DAT_00554d2c < 0) {
            goto title;
        }
        if (pl_item_lv() == 1 && DAT_005539cc < 0) {
            goto title;
        }
        flag_clear();
        chain(&DAT_004bd720, T144150);
    } else if (DAT_004be2f8 == 13) {
        bgm_end_wait();
        flag_clear();
        switch (DAT_004be2f9) {
        default:
        case 0:
        case 1:
            DAT_004be318 = 0;
            break;
        case 2:
            DAT_004be318 = 1;
            break;
        case 3:
            DAT_004be318 = 2;
            break;
        case 4:
            DAT_004be318 = 3;
            break;
        case 5:
            DAT_004be318 = 4;
            break;
        case 6:
            DAT_004be318 = 5;
            break;
        }
        chain(&DAT_004bd720, T3fc430);
    }
}

#endif
