// Recovered from area043.cpp: area043_prog at 0x3153d0, 3256 bytes.
// bgm_play_end takes (no, track, vol): the track argument 1 is the a2 the compare constants were coalesced with

// area043_prog at 0x3153d0, 3256 bytes. Area 043 script (templates:
// area040_prog, area0a4_prog). Starting the area sets the story step, the
// door actions, the waterfall sounds and the enemies for the game step; the
// escape step also clears every character's carried weapons. Each frame it
// runs the scene's exits, the music changes and the soldier fall event.

#ifndef RECOVERED_AREA043_PROG_CPP
#define RECOVERED_AREA043_PROG_CPP

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag;           // +0x4
};

class classACT_ATR;
class classMESSAGE;
class classCOLOSSEUM;
class classSAVEDATA;
class classWORK_MAN;
class classBGM_TASK;
class classMODEL_BASE;
struct KILL_FLOOR_TBL;

class classAREA {
public:
    unsigned char mMode;            // +0x0
    unsigned char mRno;             // +0x1
    unsigned char _pad_2[8];
    short mTimer;                   // +0xa
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0xe];
    short mUnit;                    // +0xe
};

class classPLAYER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mStatus_flag;     // +0x30
};

struct KEEP_WEAPON {
    short id;                      // +0x0
    unsigned short type;           // +0x2
    short _pad_4;
    unsigned short life;           // +0x6
};

struct PL_KEEP {
    unsigned short mKind;          // +0x0
    unsigned char _pad_2[26];
    KEEP_WEAPON mWeapon[13];       // +0x1c
    unsigned char _pad_84[4];
};

struct GAME_WORK {
    unsigned char _pad_0[0xe0];
    short mStep;                   // +0xe0
    unsigned char _pad_e2[2];
    short mE4;                     // +0xe4
    unsigned char _pad_e6[2];
    unsigned short mStage;         // +0xe8
    short mEa;                     // +0xea
    unsigned char _pad_ec[8];
    unsigned char mF4;             // +0xf4
    unsigned char mF5;             // +0xf5
    unsigned char _pad_f6[2];
    unsigned char mF8;             // +0xf8
    unsigned char mF9;             // +0xf9
    unsigned char mFa;             // +0xfa
    unsigned char _pad_fb;
    unsigned char mFlag;           // +0xfc
    unsigned char _pad_fd[0x105 - 0xfd];
    unsigned char m105;            // +0x105
    unsigned char _pad_106;
    unsigned char m107;            // +0x107
    unsigned char _pad_108[0x138 - 0x108];
    PL_KEEP mPl[4];                // +0x138
    unsigned char _pad_358[2];
    short m35a;                    // +0x35a
};

struct SCENARIO_WORK {
    unsigned int mFlag[181];       // +0x0
    unsigned char mSub;            // +0x2d4
    unsigned char mStep;           // +0x2d5
};

extern "C" {
ACT_ATR_PARAM *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char,
                             unsigned char);
ACT_ATR_PARAM *data_get(classACT_ATR *, unsigned char, unsigned char, unsigned char);
int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
int queue(classMESSAGE *, short, unsigned char, unsigned int);
void unit_call(classENEMY_MAN *, int, int, int);
int enemy_set_by_file(classENEMY_MAN *, int);
int unit_set_area_by_file(classENEMY_MAN *, int, int, int);
void battle_ctrl_set(classCOLOSSEUM *, int);
void battle_ctrl(classCOLOSSEUM *);
unsigned short get_scene_no(classSAVEDATA *, unsigned short);
void set_scene_no(classSAVEDATA *, unsigned short, unsigned short);
classPLAYER *get_pl_work_adr(classWORK_MAN *, int, void *);
void parts_disp_off(classMODEL_BASE *, int);
void parts_disp_on(classMODEL_BASE *, int);
void bgm_play_start(classBGM_TASK *, unsigned char, unsigned char, unsigned short, float,
                    unsigned short, char *);
void bgm_play_end(classBGM_TASK *, unsigned char, unsigned char, float);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Torch_SE_Controler_043(int);
void NPC_Gauge_on(unsigned char);
signed char Get_Npc_situation(unsigned char, unsigned char, unsigned int, unsigned char);
void Pl_wep_set(unsigned char, unsigned char, unsigned char);
void Kill_floor_set(KILL_FLOOR_TBL *, KILL_FLOOR_TBL *, int);
void Roman_soldier_fall_down(unsigned char *);
}

extern classAREA DAT_004ea0d0;
extern classACT_ATR DAT_004e8080;
extern classENEMY_MAN DAT_004e7ce0;
extern classCOLOSSEUM DAT_0055f830;
extern classWORK_MAN DAT_004e69e0;
extern classSAVEDATA DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern classBGM_TASK DAT_00555680;
extern classMODEL_BASE DAT_004c45d0;
extern KILL_FLOOR_TBL DAT_0046a520;
extern KILL_FLOOR_TBL DAT_0046a530;
extern GAME_WORK DAT_004be200;
extern SCENARIO_WORK DAT_00552230;
#define DAT_00552234 (*(volatile unsigned int *)&DAT_00552230.mFlag[1])
#define DAT_00552238 DAT_00552230.mFlag[2]
#define DAT_00552240 (*(volatile unsigned int *)&DAT_00552230.mFlag[4])
#define DAT_00552504 DAT_00552230.mSub
#define DAT_00552505 DAT_00552230.mStep
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea16c;
extern int DAT_005558d0;
extern unsigned short DAT_0053e320;
extern unsigned char DAT_005556b0;
extern short DAT_00552678;
extern unsigned char DAT_004b1e20 __attribute__((section(".sdata")));

#define STEP_SET(step, sub) \
    if (DAT_00552505 < (step)) { \
        DAT_00552505 = (step); \
        DAT_00552504 = (sub); \
        DAT_00552234 &= ~0x100000; \
        DAT_00552234 &= ~0x200000; \
        DAT_00552234 &= ~0x400000; \
        DAT_00552234 &= ~0x800000; \
        DAT_00552234 &= ~0x1000000; \
        DAT_00552234 &= ~0x2000000; \
    } else if (DAT_00552505 == (step) && DAT_00552504 < (sub)) { \
        DAT_00552504 = (sub); \
        DAT_00552234 &= ~0x2000000; \
    }

static inline unsigned char pl_item_lv(PL_KEEP *p)
{
    int kind = (p->mKind >> 4) & 0xf;
    bool main = true;

    if (kind != 0 && kind != 3) {
        main = false;
    }
    return main ? 0 : (kind == 1 ? 1 : 2);
}

void area043_prog(classAREA *pArea, int rno)
{
    classPLAYER *pPl;
    ACT_ATR_PARAM *ptr;
    signed char npc_state;
    int i;
    int j;
    float pos[4];

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    pos[0] = 889.0f;
    pos[1] = 55.0f;
    pos[2] = 2707.0f;
    pos[3] = 1.0f;

    if (rno == 0) {
        switch (DAT_004be200.mStep) {
        case 0:
            if (DAT_00552505 == 21) {
                DAT_00552234 |= 0x200000;
            }
            STEP_SET(21, 2)
            se_call(0x220c00, 1072, 0, 0, 0, 0);
            se_call(0x8020c00, 1073, pos, 0, 0, 0);
            Torch_SE_Controler_043(rno);
        case 2:
            parts_disp_off(&DAT_004c45d0, 0);
            DAT_00552240 |= 0x100;
            DAT_00552240 &= ~0x200;
            if ((ptr = data_get(&DAT_004e8080, 5, 0, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = data_get(&DAT_004e8080, 3, 0, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            if ((ptr = data_get(&DAT_004e8080, 3, 1, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
            if (!(DAT_00552238 & 0x10)) {
                enemy_set_by_file(&DAT_004e7ce0, 0);
            } else {
                pArea->mRno = 4;
                bgm_play_start(&DAT_00555680, 0, 8, 234, 0.0f, 0xae38, 0);
            }
            DAT_004b1e20 = 0;
            break;
        case 4:
            DAT_004ea168 |= 0x800;
            parts_disp_on(&DAT_004c45d0, 0);
            se_call(0x220c00, 1072, 0, 0, 0, 0);
            se_call(0x8020c00, 1073, pos, 0, 0, 0);
            Torch_SE_Controler_043(rno);
            if ((ptr = data_get(&DAT_004e8080, 5, 0, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            if ((ptr = data_get(&DAT_004e8080, 3, 0, 255)) != 0) {
                ptr->mFlag &= ~2;
            }
            if ((ptr = data_get(&DAT_004e8080, 3, 1, 255)) != 0) {
                ptr->mFlag |= 2;
            }
            STEP_SET(22, 0)
            DAT_00552230.mFlag[4] &= ~0x100;
            DAT_004e7ce0.mUnit = -1;
            DAT_005558d0 = 1;
            DAT_00552240 |= 0x200;
            NPC_Gauge_on(1);
            if (DAT_004be200.m107) {
                unit_set_area_by_file(&DAT_004e7ce0, 2, -1, 1);
                DAT_004be200.m107 = 0;
            } else if (DAT_004be200.m105) {
                unit_set_area_by_file(&DAT_004e7ce0, 2, -1, 1);
            } else {
                switch (DAT_004be200.mF4) {
                case 0:
                    unit_call(&DAT_004e7ce0, 4, 66, 0);
                    break;
                case 5:
                    unit_set_area_by_file(&DAT_004e7ce0, 2, -1, 1);
                    for (j = 0; j < 4; j++) {
                        for (i = 0; i < 13; i++) {
                            DAT_004be200.mPl[j].mWeapon[i].id = -1;
                            DAT_004be200.mPl[j].mWeapon[i].type = 0;
                            DAT_004be200.mPl[j].mWeapon[i].life = 0xffff;
                        }
                        if (pl_item_lv(&DAT_004be200.mPl[j]) == 1) {
                            DAT_004be200.mPl[j].mWeapon[12].id = DAT_004be200.m35a;
                            DAT_004be200.mPl[j].mWeapon[12].type = 0;
                            DAT_004be200.mPl[j].mWeapon[12].life = 0xffff;
                        }
                    }
                    DAT_004be200.mFlag = 0;
                    Pl_wep_set(0, 0, 0);
                    break;
                }
            }
            battle_ctrl_set(&DAT_0055f830, 6);
            DAT_00552238 |= 0x10;
            break;
        }
        Kill_floor_set(&DAT_0046a520, &DAT_0046a530, 0);
    } else {
        se_call(0x8020c00, 1073, pos, 4, 0, 0);
        switch (get_scene_no(&DAT_00551c00, DAT_004be200.mStage)) {
        case 0:
            if (act_atr_check(&DAT_004e8080, 0, 5, 2, 255) != 0) {
                DAT_004be200.mF5 = 2;
                DAT_004ea16c |= 0x8000;
            }
            Torch_SE_Controler_043(rno);
            break;
        case 1:
            if (pArea->mRno == 0) {
                if (DAT_0053e320 == 110) {
                    pArea->mRno++;
                    bgm_play_end(&DAT_00555680, 0, 1, 2.0f);
                    se_call(0x2170c00, DAT_004be200.mStage, 0, 0, 0, 0);
                }
            } else if ((pArea->mRno & 0xff) == 1) {
                if (DAT_005556b0 == 0) {
                    pArea->mRno++;
                    bgm_play_start(&DAT_00555680, 0, 8, 235, 0.0f, 0xa000, 0);
                }
            }
            Torch_SE_Controler_043(rno);
            break;
        case 2:
            if (pArea->mRno == 0) {
                if (DAT_00552238 & 0x10) {
                    pArea->mRno++;
                    pArea->mTimer = 150;
                }
            } else if ((pArea->mRno & 0xff) == 1) {
                if (--pArea->mTimer == 0) {
                    pArea->mRno++;
                    bgm_play_end(&DAT_00555680, 0, 1, 2.0f);
                    if (!(pPl->mStatus_flag & 0x400000000)) {
                        se_call(0x3170c00, DAT_004be200.mStage, 0, 0, 0, 0);
                    }
                }
            } else if ((pArea->mRno & 0xff) == 2) {
                if (DAT_005556b0 == 0) {
                    pArea->mRno++;
                    if (!(pPl->mStatus_flag & 0x400000000)) {
                        if (DAT_00552678 >= 0) {
                            bgm_play_start(&DAT_00555680, 0, 8, 234, 0.0f, 0xae38, 0);
                        }
                    }
                }
            }
            if (DAT_00552238 & 0x10) {
                if (DAT_00552505 == 21) {
                    DAT_00552234 |= 0x400000;
                }
                if (!DAT_004b1e20) {
                    DAT_004b1e20 = 1;
                }
            }
            if (act_atr_check(&DAT_004e8080, 0, 5, 0, 255) != 0) {
                DAT_004be200.mEa = 67;
                DAT_004be200.mF5 = 5;
                DAT_004be200.mE4 = 3;
                DAT_004ea16c |= 0x8000;
                if ((ptr = data_get(&DAT_004e8080, 5, 0, 255)) != 0) {
                    ptr->mFlag |= 2;
                }
                set_scene_no(&DAT_00551c00, 66, 1);
                set_scene_no(&DAT_00551c00, 65, 1);
                set_scene_no(&DAT_00551c00, 64, 3);
            }
            if (act_atr_check(&DAT_004e8080, 0, 5, 1, 255) != 0) {
                area_jump_req_set(&DAT_004ea0d0, 1, 66, 1, 255);
            }
            if (DAT_004b1e20) {
                Roman_soldier_fall_down(&DAT_004b1e20);
            }
            Torch_SE_Controler_043(rno);
            break;
        case 4:
            battle_ctrl(&DAT_0055f830);
            Torch_SE_Controler_043(rno);
            npc_state = Get_Npc_situation(2, 245, 500, 255);
            if (npc_state == -1) {
                DAT_004ea16c |= 0x800;
                DAT_004be200.mF8 = 2;
                DAT_004be200.mF9 = 6;
                DAT_004be200.mFa = 3;
            }
            if (act_atr_check(&DAT_004e8080, 0, 5, 1, 255) != 0) {
                if (npc_state == 1) {
                    area_jump_req_set(&DAT_004ea0d0, 1, 66, 1, 255);
                } else {
                    queue(&DAT_004f0830, 15, 255, 0);
                }
            }
            break;
        }
    }
}

#endif
