// Recovered from em06.cpp: em06_normal_run at 0x2b5c10, 384 bytes.
// em06_normal_run: follows em06_battle_run macros

#ifndef RECOVERED_EM06_NORMAL_RUN_CPP
#define RECOVERED_EM06_NORMAL_RUN_CPP

// em06_normal_run (0x2b5c10): an em06 racer running normally. On entry it
// starts the run control, picks its target speed from the difficulty table
// (the leader's slot when the race mode is 1, otherwise its own) and a
// random 268-331 frame timer; when the timer runs out it re-enters. Any
// battle flag switches to the battle run (0x500), a race event to 0x200.

struct CTRL_INFO {
    unsigned char _pad_0[0x2c];
    signed char m2c;
    unsigned char _pad_2d[0x48 - 0x2d];
    signed char m48;
};

struct CTRL_OM {
    unsigned char _pad_0[0x19];
    unsigned char m19;
    unsigned char _pad_1a[0x3a4 - 0x1a];
    CTRL_INFO *m3a4;
};

struct EM06_FREE {
    CTRL_OM *m0;
    unsigned char _pad_4[0x10 - 4];
    float m10;
    unsigned char _pad_14[2];
    short m16;
    unsigned char _pad_18[0x22 - 0x18];
    unsigned char m22;
};

struct CTRL_WORK {
    unsigned char _pad_0[0x630];
    unsigned char m630;
    unsigned char m631;
    unsigned char m632;
    unsigned char m633;
    unsigned char _pad_634[0x698 - 0x634];
    signed char m698;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x270];
    short mTimer0; // +0x270
    unsigned char _pad_272[0x738 - 0x272];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    unsigned char _pad_73c[0x9a0 - 0x73c];
    CTRL_OM *m9a0;
    unsigned char _pad_9a4[0xa00 - 0x9a4];
    CTRL_WORK *mpCtrl;
};

#define RNO2(p) ((p)->mEmnpc_rno2)

extern CTRL_OM * DAT_004b1d84 __attribute__((section(".sdata")));
extern unsigned int DAT_00552548;
extern int DAT_004ec270;
extern unsigned char DAT_004be304;
extern float DAT_004655f0[][5];

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

#define CTRL_SET(p, n) { CTRL_WORK * pCtrl = (p)->mpCtrl; \
    pCtrl->m630 = n; pCtrl->m631 = 0; pCtrl->m632 = 0; pCtrl->m633 = 0; pCtrl->m698 = 0; }

void em06_normal_run(classEMNPC_EX * pEm)
{
    EM06_FREE * pFree;
    CTRL_OM * pOm;

    pFree = (EM06_FREE *)((char *)pEm + 0x9a0);
    pOm = pFree->m0;
    switch (RNO2(pEm)) {
    case 0:
        CTRL_SET(pEm, 3);
        pFree->m16 = 0;
        if (DAT_004b1d84->m3a4->m48 == 1) {
            pFree->m10 = DAT_004655f0[DAT_004be304][2];
        } else {
            pFree->m10 = DAT_004655f0[DAT_004be304][pOm->m19];
        }
        pFree->m22 = 0;
        pEm->mTimer0 = (RAND_STEP() & 0x3f) + 268;
        RNO2(pEm) = 1;
        break;
    case 1:
        if (--pEm->mTimer0 < 0) {
            RNO2(pEm) = 0;
        }
        break;
    }
    if (DAT_00552548 & 2) {
        *(int *)&pEm->mEmnpc_rno0 = pEm->mEmnpc_rno0 + 0x500;
        return;
    }
    if (pEm->m9a0->m3a4->m2c) {
        *(int *)&pEm->mEmnpc_rno0 = pEm->mEmnpc_rno0 + 0x200;
        return;
    }
}

#endif
