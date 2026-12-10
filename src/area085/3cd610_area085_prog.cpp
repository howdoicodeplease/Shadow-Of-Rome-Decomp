// Recovered from area085.cpp: area085_prog at 0x3cd610, 2384 bytes.
// Fable clean C

// area085_prog at 0x3cd610, 2384 bytes (templates: area076_prog,
// area043_prog).
// Area 085 script (arena). Starting the area sets which arena gates are
// closed for the game step and puts the fighters in. Each frame it checks
// the exit: with every enemy dead the next game step starts, else a message
// is shown. In the last step the arena models fade in over two minutes, and
// after the winner demo the carried weapons are cleared and the area changes.

#ifndef RECOVERED_AREA085_PROG_CPP
#define RECOVERED_AREA085_PROG_CPP

struct ACT_ATR_PARAM;
struct COLOSSEUM_INFO;
struct EM_APPEND_INFO;
struct MOD_GROUP_TBL;
class classACT_ATR;
class classMESSAGE;
class classCOLOSSEUM;
class classWORLD_ROUTE;
class classWORK_MAN;

struct MD_PARTS_WORK {
    unsigned char _pad_0[0x180];
};

struct MOD_GROUP {
    unsigned char _pad_0[0x30];
    MOD_GROUP_TBL *pTbl;           // +0x30
    unsigned char _pad_34[0x50 - 0x34];
};

class classMODEL_DATA {
public:
    unsigned char _pad_0[0x78];
    MOD_GROUP *mpGroup;            // +0x78
    MD_PARTS_WORK *mpParts;        // +0x7c
};

class classAREA {
public:
    unsigned char mMode;            // +0x0
    unsigned char mRno;             // +0x1
    unsigned char _pad_2[6];
    short mTimer;                   // +0x8
};

class classWORK {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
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
    unsigned char _pad_e2[0xf5 - 0xe2];
    unsigned char mF5;             // +0xf5
    unsigned char _pad_f6[6];
    unsigned char mFlag;           // +0xfc
    unsigned char _pad_fd[0x138 - 0xfd];
    PL_KEEP mPl[4];                // +0x138
    unsigned char _pad_358[2];
    short m35a;                    // +0x35a
};

extern "C" {
ACT_ATR_PARAM *act_atr_check(classACT_ATR *, unsigned char, unsigned char, unsigned char,
                             unsigned char);
int area_jump_req_set(classAREA *, unsigned char, unsigned short, unsigned char, unsigned char);
int queue(classMESSAGE *, short, unsigned char, unsigned int);
void area_escape_disable(classWORLD_ROUTE *, int, unsigned char *);
void area_rect_suspend_set(classWORLD_ROUTE *, int, int, float *, float *);
void area_init(classCOLOSSEUM *, COLOSSEUM_INFO *, int);
void em_append_info_reentry(classCOLOSSEUM *, EM_APPEND_INFO *);
int all_die_check(classCOLOSSEUM *, int);
void move(classCOLOSSEUM *, int);
int pl_winner_demo(classCOLOSSEUM *);
void RoundEdge_SE_Controler_085(int);
classWORK *malloc(classWORK_MAN *, int, int, int, int);
void vert_color_ofs_chg_parts(MD_PARTS_WORK *, MOD_GROUP_TBL *, int, float, int);
}

extern classACT_ATR DAT_004e8080;
extern classMESSAGE DAT_004f0830;
extern classCOLOSSEUM DAT_0055f830;
extern classWORLD_ROUTE DAT_00526f50;
extern classWORK_MAN DAT_004e69e0;
extern GAME_WORK DAT_004be200;
extern unsigned int DAT_004ea16c;
extern unsigned char DAT_004ea14a;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_0055f8e7;
extern void *DAT_0055f8ec;
extern short DAT_0055f8f4;
extern unsigned char DAT_00485250[];
extern COLOSSEUM_INFO DAT_00485220;
extern unsigned char DAT_00476c30[];
extern EM_APPEND_INFO DAT_00479350;
extern EM_APPEND_INFO DAT_00479440;
extern EM_APPEND_INFO DAT_004794c0;
extern classMODEL_DATA *DAT_004c45c0;
extern classMODEL_DATA *DAT_004c67e0;
extern float DAT_00485180[4];
extern float DAT_00485190[4];
extern float DAT_004851a0[4];
extern float DAT_004851b0[4];
extern float DAT_004851c0[4];
extern float DAT_004851d0[4];
extern float DAT_004851e0[4];
extern float DAT_004851f0[4];
extern float DAT_00485200[4];
extern float DAT_00485210[4];

static inline unsigned char pl_item_lv(PL_KEEP *p)
{
    int kind = (p->mKind >> 4) & 0xf;
    bool main = true;

    if (kind != 0 && kind != 3) {
        main = false;
    }
    return main ? 0 : (kind == 1 ? 1 : 2);
}

void area085_prog(classAREA *pArea, int rno)
{
    classWORK *pWork;
    classMODEL_DATA **pp;
    int cnt;
    MD_PARTS_WORK *pSw;
    MOD_GROUP *pCtrl;
    int i;
    int j;

    if (rno == 0) {
        area_escape_disable(&DAT_00526f50, -1, DAT_00485250);
        switch (DAT_004be200.mStep) {
        case 0:
            area_init(&DAT_0055f830, &DAT_00485220, 1);
            area_rect_suspend_set(&DAT_00526f50, 0, -1, DAT_00485180, DAT_00485190);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851a0, DAT_004851b0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851c0, DAT_004851d0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851e0, DAT_004851f0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_00485200, DAT_00485210);
            DAT_0055f8f4 = 0;
            DAT_0055f8ec = DAT_00476c30;
            DAT_0055f8e7 = 0;
            break;
        case 1:
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_00485180, DAT_00485190);
            area_rect_suspend_set(&DAT_00526f50, 0, -1, DAT_004851a0, DAT_004851b0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851c0, DAT_004851d0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851e0, DAT_004851f0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_00485200, DAT_00485210);
            em_append_info_reentry(&DAT_0055f830, &DAT_00479350);
            DAT_0055f8e7 = 0;
            DAT_0055f8ec = DAT_00476c30;
            DAT_0055f8f4 = 1;
            RoundEdge_SE_Controler_085(rno);
            break;
        case 2:
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_00485180, DAT_00485190);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851a0, DAT_004851b0);
            area_rect_suspend_set(&DAT_00526f50, 0, -1, DAT_004851c0, DAT_004851d0);
            area_rect_suspend_set(&DAT_00526f50, 0, -1, DAT_004851e0, DAT_004851f0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_00485200, DAT_00485210);
            em_append_info_reentry(&DAT_0055f830, &DAT_00479440);
            DAT_0055f8e7 = 0;
            DAT_0055f8ec = DAT_00476c30;
            DAT_0055f8f4 = 2;
            RoundEdge_SE_Controler_085(rno);
            break;
        case 3:
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_00485180, DAT_00485190);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851a0, DAT_004851b0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851c0, DAT_004851d0);
            area_rect_suspend_set(&DAT_00526f50, 1, -1, DAT_004851e0, DAT_004851f0);
            area_rect_suspend_set(&DAT_00526f50, 0, -1, DAT_00485200, DAT_00485210);
            em_append_info_reentry(&DAT_0055f830, &DAT_004794c0);
            DAT_0055f8e7 = 0;
            DAT_0055f8ec = DAT_00476c30;
            DAT_0055f8f4 = 3;
            pWork = malloc(&DAT_004e69e0, 12, 52, 1, 0);
            pWork->mPos[0] = 6895.0f;
            pWork->mPos[1] = 102.34f;
            pWork->mPos[2] = 4905.0f;
            pWork->mPos[3] = 1.0f;
            break;
        }
    } else {
        switch (DAT_004be200.mStep) {
        case 0:
            if (act_atr_check(&DAT_004e8080, 1, 5, 0, 255) != 0) {
                if (all_die_check(&DAT_0055f830, 1)) {
                    DAT_004be200.mF5 = 2;
                    DAT_004ea16c |= 0x8000;
                } else {
                    queue(&DAT_004f0830, 729, DAT_0055140f ? 3 : 0, 0);
                }
            }
            break;
        case 1:
            if (act_atr_check(&DAT_004e8080, 1, 5, 1, 255) != 0) {
                if (all_die_check(&DAT_0055f830, 1)) {
                    DAT_004be200.mF5 = 4;
                    DAT_004ea16c |= 0x8000;
                } else {
                    queue(&DAT_004f0830, 729, DAT_0055140f ? 3 : 0, 0);
                }
            }
            RoundEdge_SE_Controler_085(rno);
            break;
        case 2:
            if (act_atr_check(&DAT_004e8080, 1, 5, 2, 255) != 0) {
                if (all_die_check(&DAT_0055f830, 1)) {
                    DAT_004be200.mF5 = 6;
                    DAT_004ea16c |= 0x8000;
                } else {
                    queue(&DAT_004f0830, 729, DAT_0055140f ? 3 : 0, 0);
                }
            }
            break;
        case 3:
            if (pArea->mRno == 0 && all_die_check(&DAT_0055f830, 1)) {
                pArea->mMode++;
                pArea->mRno++;
            }
            if (++pArea->mTimer > 7200) {
                pArea->mTimer = 7200;
            }
            pp = &DAT_004c45c0;
            cnt = 0;
            do {
                pSw = &(*pp)->mpParts[cnt];
                pCtrl = &(*pp)->mpGroup[cnt];
                vert_color_ofs_chg_parts(pSw, pCtrl->pTbl, 0, (float)pArea->mTimer / 7200.0f, DAT_004ea14a);
            } while (++cnt <= 9);
            pSw = &DAT_004c67e0->mpParts[0];
            pCtrl = &DAT_004c67e0->mpGroup[0];
            vert_color_ofs_chg_parts(pSw, pCtrl->pTbl, 0, (float)pArea->mTimer / 7200.0f, DAT_004ea14a);
            break;
        }
        if (pArea->mMode == 0) {
            move(&DAT_0055f830, 0);
        } else if (pl_winner_demo(&DAT_0055f830)) {
            DAT_004ea16c &= ~4;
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
            area_jump_req_set(pArea, 4, 7, 27, 255);
        } else {
            DAT_004ea16c |= 4;
        }
    }
}

#endif
