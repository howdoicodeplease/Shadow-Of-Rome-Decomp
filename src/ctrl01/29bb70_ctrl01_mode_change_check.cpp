// Recovered from ctrl01.cpp: ctrl01_mode_change_check at 0x29bb70, 896 bytes.
// small clean C

// ctrl01_mode_change_check at 0x29bb70, 896 bytes.

#ifndef RECOVERED_CTRL01_MODE_CHANGE_CHECK_CPP
#define RECOVERED_CTRL01_MODE_CHANGE_CHECK_CPP

#define ABS(x) ((x) < 0 ? -(x) : (x))

class classPRINT {
public:
    void set_draw_page(unsigned char);
    void mm(short, short, unsigned short, const char *, ...);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2; // +0x30
    unsigned char _pad_38[0x58];
    float mPos[4]; // +0x90
    unsigned char _pad_a0[0x2e2];
    short mLife; // +0x382
    unsigned char _pad_384[0x198];
    void *m51c; // +0x51c
};

struct RACE_ROUTE_NODE {
    short mNo;
};

class classCTRL;

class CTRL01_FREE {
public:
    classCTRL *pRace_ctrl;
    classCHARACTER *pChar; // +0x4
    unsigned char _pad_8[0xc];
    classCTRL *pTarget_ctrl; // +0x14
    classCHARACTER *pTarget_char; // +0x18
    unsigned char _pad_1c[0x10];
    signed char mode; // +0x2c
    unsigned char _pad_2d[7];
    int life_r; // +0x34
    int life_l; // +0x38
    unsigned char _pad_3c[0x1f];
    unsigned char straight_flg; // +0x5b
    unsigned char _pad_5c[8];
    RACE_ROUTE_NODE *pNode; // +0x64
    float total_dist; // +0x68
    unsigned char _pad_6c[5];
    unsigned char m71; // +0x71
};

class classCTRL {
public:
    unsigned char _pad_0[2];
    unsigned char mId; // +0x2
    unsigned char _pad_3[0xaf];
    short mb2; // +0xb2
    unsigned char _pad_b4[0x194];
    float mSpd; // +0x248
    unsigned char _pad_24c[0x158];
    CTRL01_FREE *mpFree; // +0x3a4
};

class WORK_MAN_LIST {
public:
    WORK_MAN_LIST *pNext;
    classCTRL *pWork;
};

extern int DAT_004b1d0c __attribute__((section(".sdata")));
extern volatile int DAT_00552548;
extern classPRINT DAT_004c3520;
extern WORK_MAN_LIST *DAT_004e6a10;
extern char DAT_004a04f0[];

extern float Vu0_distance(float *, float *);
extern int Dir_diff_get(int, int);

void ctrl01_mode_change_check(classCTRL *pCtrl)
{
    int mode;
    float dist;
    float dist_max;
    float spd_min;
    CTRL01_FREE *pCf;
    classCHARACTER *pChar;
    classCTRL *pTarget_ctrl;
    classCHARACTER *pTarget_char;
    WORK_MAN_LIST *pList;
    float diff;

    mode = 0;
    pCf = pCtrl->mpFree;
    pChar = pCf->pChar;
    if (DAT_00552548 & 8)
        pChar = 0;
    if (!pChar || !pChar->m51c || pChar->mLife < 0 || pCf->total_dist < 20000.0f) {
        pCf->pTarget_ctrl = 0;
        pCf->pTarget_char = 0;
        pCf->mode = 0;
        return;
    }
    if (DAT_004b1d0c && pCf->straight_flg) {
        DAT_004c3520.set_draw_page(160);
        DAT_004c3520.mm(300, 256, 0, DAT_004a04f0, pCf->pNode->mNo);
    }
    if (DAT_004b1d0c && pCf->mode && pCf->life_r > 0 && pCf->life_l > 0 && pCf->straight_flg &&
        pCf->pTarget_ctrl && !pCf->pTarget_ctrl->mpFree->m71) {
        pTarget_char = pCf->pTarget_char;
        if (pTarget_char && !(pTarget_char->mCondition2 & 0x1000000000UL) &&
            Vu0_distance(pTarget_char->mPos, pChar->mPos) < 800.0f) {
            diff = pCf->pTarget_ctrl->mSpd - pCtrl->mSpd;
            if (ABS(diff) < 20.0f)
                return;
        }
    }
    pCf->pTarget_ctrl = 0;
    pCf->pTarget_char = 0;
    if (pCf->mode == 0) {
        dist_max = 600.0f;
        spd_min = 15.0f;
    } else {
        dist_max = 800.0f;
        spd_min = 10.0f;
    }
    for (pList = DAT_004e6a10; pList; pList = pList->pNext) {
        pTarget_ctrl = pList->pWork;
        pTarget_char = pTarget_ctrl->mpFree->pChar;
        if (pCf->straight_flg && pCf->life_r > 0 && pCf->life_l > 0 && !pTarget_ctrl->mpFree->m71 &&
            pTarget_ctrl != pCtrl && pTarget_ctrl->mId == pCtrl->mId && pTarget_char &&
            pTarget_char->mLife >= 0 && pTarget_ctrl->mSpd > spd_min && pCtrl->mSpd > spd_min &&
            ABS(Dir_diff_get(pTarget_ctrl->mb2, pCtrl->mb2)) < 1024) {
            diff = pTarget_ctrl->mSpd - pCtrl->mSpd;
            if (ABS(diff) < 15.0f) {
                dist = Vu0_distance(pTarget_char->mPos, pChar->mPos);
                if (dist_max > dist) {
                    pCf->pTarget_ctrl = pTarget_ctrl;
                    dist_max = dist;
                    pCf->pTarget_char = pTarget_char;
                    mode = 1;
                }
            }
        }
    }
    pCf->mode = mode;
}

#endif
