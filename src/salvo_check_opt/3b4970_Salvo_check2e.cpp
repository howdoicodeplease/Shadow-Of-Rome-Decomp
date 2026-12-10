// Recovered from salvo_check_opt.cpp: Salvo_check2e at 0x3b4970, 468 bytes.
// Fable clean C

#ifndef RECOVERED_SALVO_CHECK2E_CPP
#define RECOVERED_SALVO_CHECK2E_CPP

class classCHARACTER;

class classMOTION_SPLINE {
public:
    unsigned char motion_no_get(unsigned int work_attr);
};

struct PARTNER_WORK {
    unsigned char _pad_0[0x30];
    unsigned long m30;             // +0x30
    unsigned char _pad_38[0x448 - 0x38];
    unsigned long m448;            // +0x448
};

struct PLAYER_WORK {
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long m30;             // +0x30
    unsigned long m38;             // +0x38
    unsigned char _pad_40[0x21c - 0x40];
    classMOTION_SPLINE *mpMotion;  // +0x21c
    unsigned char _pad_220[0x484 - 0x220];
    PARTNER_WORK *mpPartner;       // +0x484
};

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[2];
    signed char mStep;             // +0x2
    unsigned char _pad_3;
    short mTimer;                  // +0x4
    short mFlag;                   // +0x6
    PARTNER_WORK *mpEm;            // +0x8
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x75e];
    unsigned char m75e;            // +0x75e
    SALVO_CHECK_WORK *salvo_check_work_open(int no, classCHARACTER *pChr);
};

#define PNULL ((PARTNER_WORK *)0)
#define WSET(w, p) if (w) { if (p) { (w)->mpEm = (p); } }
#define SOPEN(no) { SALVO_CHECK_WORK *w_ = DAT_0055fd00.salvo_check_work_open(no, 0); WSET(w_, PNULL) }
#define EOPEN(no, p) { SALVO_CHECK_WORK *w_ = DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)(p)); WSET(w_, p) }

extern PLAYER_WORK *DAT_004e6e60;
extern unsigned char DAT_00551410;
extern classSALVO_CHECK DAT_0055fd00;

int Salvo_check2e(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    PLAYER_WORK *pPl;
    PARTNER_WORK *pPt;
    unsigned char mot;

    pPl = *(PLAYER_WORK * volatile *)&DAT_004e6e60;
    pPt = pPl->mpPartner;
    switch (pWork->mStep) {
    case 0:
        if (!(pPl->mCondition & 0x200000)) {
            return 3;
        }
        if (DAT_00551410 && ((pPl->m30 & 0x40000000000000UL) & ~(pPl->m38 & 0x40000000000000UL))
            && (pPt->m448 & 7) == 3) {
            DAT_0055fd00.salvo_check_work_open(153, 0);
        }
        mot = pPl->mpMotion->motion_no_get(0);
        switch (mot) {
        case 130:
        case 107:
            pWork->mStep = 1;
            break;
        }
        break;
    case 1:
        if ((pPl->m30 & 1) || pPt == 0) {
            return 3;
        }
        if (pPt->m30 & 4) {
            EOPEN(77, pPt)
            SOPEN(7)
            if (pSalvo->m75e == 4) {
                DAT_0055fd00.salvo_check_work_open(102, 0);
            }
            SOPEN(7)
            return 1;
        }
        break;
    }
    return 0;
}

#endif
