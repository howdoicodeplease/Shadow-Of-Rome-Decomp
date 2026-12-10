// Recovered from area0a4.cpp: area0a4_prog at 0x312e50, 1604 bytes.
// fable2 clean C

// Recovered from area0a4.cpp: area0a4_prog at 0x312e50, 1604 bytes.
// Arena area 0a4 script. On entry it starts the texture animation, and by
// game step either clears every character's carried weapons and sets up the
// fight, or resets the player's body. Each frame it runs the fight and, when
// every enemy of the scene is down, advances the story step and leaves.

#ifndef RECOVERED_AREA0A4_PROG_CPP
#define RECOVERED_AREA0A4_PROG_CPP

class classCOLOSSEUM;
class classENEMY_MAN;
class classMODEL_BASE;
class classSAVEDATA;
class classTEX_ANM;
struct TEX_ANM_INIT_TBL;
struct TEX_ANM_WORK;
struct COLOSSEUM_INFO;

class classAREA {
public:
    unsigned char mMode;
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
    unsigned char _pad_0[0xfc];
    unsigned char mFlag;           // +0xfc
    unsigned char _pad_fd[0x138 - 0xfd];
    PL_KEEP mPl[4];                // +0x138
    unsigned char _pad_358[2];
    short m35a;                    // +0x35a
};

struct classSCR {
    classMODEL_BASE *mpModel;      // +0x0
};

extern classSCR DAT_004c67e0;
extern classTEX_ANM DAT_00550100;
extern TEX_ANM_INIT_TBL DAT_0046a310;
extern COLOSSEUM_INFO DAT_0046a320;
extern GAME_WORK DAT_004be200;
extern classCOLOSSEUM DAT_0055f830;
extern classSAVEDATA DAT_00551c00;
extern classENEMY_MAN DAT_004e7ce0;
extern classAREA DAT_004ea0d0;
extern short DAT_004be2e0;
struct SCENARIO_WORK {
    unsigned int mFlag[181];       // +0x0
    unsigned char mSub;            // +0x2d4
    unsigned char mStep;           // +0x2d5
};
extern SCENARIO_WORK DAT_00552230;
#define DAT_00552234 (*(volatile unsigned int *)&DAT_00552230.mFlag[1])
#define DAT_00552504 DAT_00552230.mSub
#define DAT_00552505 DAT_00552230.mStep
extern int DAT_005558d0;

extern "C" TEX_ANM_WORK *init(classTEX_ANM *, classMODEL_BASE *, TEX_ANM_INIT_TBL *);
extern "C" void Pl_wep_set(unsigned char, unsigned char, unsigned char);
extern "C" void area_init(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
extern "C" void pl_body_reset(classSAVEDATA *);
extern "C" int move(classCOLOSSEUM *, int);
extern "C" int scene_kill_cnt_get(classENEMY_MAN *, int);
extern "C" int scene_set_num_get(classENEMY_MAN *, int);
extern "C" void secall_clear(unsigned char);
extern "C" int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
extern "C" void FUN_002e8280(classTEX_ANM *);

inline void flag_on(unsigned int *tbl, unsigned int no)
{
    tbl[no >> 5] |= 1 << (no & 31);
}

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

static inline bool pl_kind_is_main(PL_KEEP *p)
{
    return ((p->mKind >> 4) & 0xf) == 0 || ((p->mKind >> 4) & 0xf) == 3;
}

static inline unsigned char pl_item_lv(PL_KEEP *p)
{
    return pl_kind_is_main(p) ? 0 : (((p->mKind >> 4) & 0xf) == 1 ? 1 : 2);
}

void area0a4_prog(classAREA *pArea, int rno)
{
    classSCR *pSw = &DAT_004c67e0;
    int i;
    int j;

    if (rno == 0) {
        init(&DAT_00550100, pSw->mpModel, &DAT_0046a310);
        DAT_00552230.mFlag[0] &= ~0x2000000;
        switch (DAT_004be2e0) {
        case 1:
            DAT_005558d0 = 1;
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
            area_init(&DAT_0055f830, &DAT_0046a320, 1);
            STEP_SET(20, 0)
            break;
        case 3:
            pl_body_reset(&DAT_00551c00);
            area_init(&DAT_0055f830, &DAT_0046a320, 1);
            break;
        }
    } else {
        switch (DAT_004be2e0) {
        case 1:
            move(&DAT_0055f830, 0);
            if (scene_kill_cnt_get(&DAT_004e7ce0, 1) == scene_set_num_get(&DAT_004e7ce0, 1)) {
                if (DAT_00552505 == 20) {
                    DAT_00552234 |= 0x100000;
                }
                STEP_SET(20, 1)
                secall_clear(1);
                area_jump_req_set(&DAT_004ea0d0, 5, 164, 0, 255);
            }
            break;
        case 3:
            move(&DAT_0055f830, 0);
            if (scene_kill_cnt_get(&DAT_004e7ce0, 1) == scene_set_num_get(&DAT_004e7ce0, 1)) {
                area_jump_req_set(&DAT_004ea0d0, 5, 164, 0, 255);
                STEP_SET(6, 0)
            }
            break;
        }
    }
    FUN_002e8280(&DAT_00550100);
}

#endif
