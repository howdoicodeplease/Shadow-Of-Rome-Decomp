// Recovered from area071.cpp: area071_main at 0x3327f0, 1360 bytes.
// fable2 clean C

// Recovered from area071.cpp: area071_main at 0x3327f0, 1360 bytes.
// Per-frame script of the arena tutorial fight: runs the entrance demo, the
// rounds (messages, enemy waves, BGM) by game step, the tutorial message
// checks, and finally the audience.

#ifndef RECOVERED_AREA071_MAIN_CPP
#define RECOVERED_AREA071_MAIN_CPP

class classACT_ATR;
class classAUDIENCE;
class classBGM_TASK;
class classCOLOSSEUM;
class classENEMY_MAN;
class classMESSAGE;
class classSAVEDATA;
class classWORK_MAN;
class classAREA_RECT;
class classAREA_JUMP;

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short flag;           // +0x4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x6c3];
    unsigned char m6c3;            // +0x6c3
};

class classAREA {
public:
    unsigned char mRno0;           // +0x0
    unsigned char mRno1;           // +0x1
    unsigned char mRno2;           // +0x2
    unsigned char _pad_3[5];
    short mTimer0;                 // +0x8
    short mTimer1;                 // +0xa
};

extern classCOLOSSEUM DAT_0055f830;
extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classENEMY_MAN DAT_004e7ce0;
extern classAREA_RECT DAT_00526f50;
extern classBGM_TASK DAT_00555680;
extern classWORK_MAN DAT_004e69e0;
extern classSAVEDATA DAT_00551c00;
extern classAREA_JUMP DAT_004ea0d0;
extern classAUDIENCE DAT_004fe920;
extern short DAT_004be2e0;
extern short DAT_004be2e4;
extern short DAT_004be2ea;
extern unsigned char DAT_004be2f5;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_00552230;
extern int DAT_005558d0;
extern float DAT_0046ec40[];
extern float DAT_0046ec50[];

extern "C" int pl_appear_demo(classCOLOSSEUM *);
extern "C" ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
extern "C" void init(classCOLOSSEUM *);
extern "C" unsigned int area071_mess_check(classAREA *, unsigned int);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" int scene_kill_cnt_get(classENEMY_MAN *, int);
extern "C" int scene_set_num_get(classENEMY_MAN *, int);
extern "C" int scene_die_cnt_get(classENEMY_MAN *, int);
extern "C" int enemy_set_by_file(classENEMY_MAN *, int);
extern "C" int area_rect_suspend_set(classAREA_RECT *, int, int, float *, float *);
extern "C" ACT_ATR_PARAM *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char, unsigned char);
extern "C" int all_die_check(classCOLOSSEUM *, int);
extern "C" int all_kill_check(classCOLOSSEUM *, int);
extern "C" void Set_onmemory_stream(classBGM_TASK *, unsigned char, unsigned short);
extern "C" void bgm_play_start(classBGM_TASK *, unsigned char, unsigned char, unsigned short, float, unsigned short, char *);
extern "C" classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" int area_jump_req_set(classAREA_JUMP *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" int move(classAUDIENCE *);

#define MESS_CHECK_ALL(p) \
    area071_mess_check(p, 2); \
    area071_mess_check(p, 6); \
    area071_mess_check(p, 1); \
    area071_mess_check(p, 4); \
    area071_mess_check(p, 5); \
    area071_mess_check(p, 3);

void area071_main(classAREA *pArea)
{
    ACT_ATR_PARAM *pAtr;
    classPLAYER *pPl;
    int r;

    switch (DAT_004be2e0) {
    case 0:
        if (pArea->mRno0 == 0) {
            if (pl_appear_demo(&DAT_0055f830)) {
                pArea->mRno0++;
                pArea->mRno1 = 0;
                pAtr = data_get(&DAT_004e8080, 9, 2, 0);
                if (pAtr != 0) {
                    pAtr->flag &= ~2;
                }
                init(&DAT_0055f830);
            }
            break;
        }
        r = pArea->mRno1;
        if (r == 0) {
            if (area071_mess_check(pArea, 0)) {
                pArea->mRno1++;
                pArea->mTimer1 = 45;
            }
        } else if ((unsigned char)r == 1) {
            if (--pArea->mTimer1 == 0) {
                set(&DAT_004f0830, 57, 255, 0);
                pArea->mRno1++;
            }
        }
        r = pArea->mRno0;
        if (r == 0) {
            if (scene_kill_cnt_get(&DAT_004e7ce0, 1) == 2) {
                pArea->mRno0++;
                set(&DAT_004f0830, 52, 255, 0);
                break;
            }
        } else if ((unsigned char)r == 1) {
            if (scene_set_num_get(&DAT_004e7ce0, 1) == scene_die_cnt_get(&DAT_004e7ce0, 1)) {
                pArea->mRno0++;
                pArea->mRno2 = 0;
                DAT_00552230 |= 0x2000;
                enemy_set_by_file(&DAT_004e7ce0, 1);
                area_rect_suspend_set(&DAT_00526f50, 0, -1, DAT_0046ec40, DAT_0046ec50);
            }
        } else if ((unsigned char)r == 2) {
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255)) {
                if (all_die_check(&DAT_0055f830, 1)) {
                    DAT_004be2f5 = 2;
                    DAT_004ea16c |= 0x8000;
                } else {
                    set(&DAT_004f0830, 55, 255, 0);
                    break;
                }
            }
        }
        MESS_CHECK_ALL(pArea)
        break;
    case 1:
        r = pArea->mRno0;
        if (r == 0) {
            pArea->mRno0++;
        } else if ((unsigned char)r == 1) {
            pArea->mRno0++;
            set(&DAT_004f0830, 58, 255, 0);
        } else {
            if (all_kill_check(&DAT_0055f830, 1)) {
                DAT_004be2f5 = 0;
                DAT_004be2ea = 113;
                DAT_004be2e4 = 2;
                DAT_004ea16c |= 0x8000;
            }
            MESS_CHECK_ALL(pArea)
        }
        break;
    case 2:
        r = pArea->mRno0;
        if (r == 0) {
            pArea->mRno0++;
            pArea->mTimer0 = 5;
        } else if ((unsigned char)r == 1) {
            if (--pArea->mTimer0 == 0) {
                pArea->mRno0++;
                Set_onmemory_stream(&DAT_00555680, 3, 0);
                bgm_play_start(&DAT_00555680, 3, 0, 0, 0.0f, 0x9500, 0);
            }
        }
        break;
    case 3:
        if (all_kill_check(&DAT_0055f830, 1)) {
            DAT_005558d0 = 1;
            pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
            if (pPl->m6c3 == 0) {
                gain_career(&DAT_00551c00, 17, 1);
            }
            area_jump_req_set(&DAT_004ea0d0, 5, 113, 0, 255);
        }
        MESS_CHECK_ALL(pArea)
        break;
    }
    move(&DAT_004fe920);
}

#endif
