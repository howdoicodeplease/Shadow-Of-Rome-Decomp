// Recovered from salvo_check_opt.cpp: Salvo_check_trg00 at 0x3b8c10, 348 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK_TRG00_CPP
#define RECOVERED_SALVO_CHECK_TRG00_CPP

class classCHARACTER;
struct SALVO_WSET_WORK { int m0; int m4; classCHARACTER *m8; };
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0xa38];
    unsigned int ma38;
    SALVO_WSET_WORK *salvo_check_work_open(int no, classCHARACTER *pChr);
};

struct WEAPON_WORK {
    unsigned char _pad_0;
    unsigned char mType;           // +0x1
    unsigned char _pad_2[0x448 - 2];
    unsigned long m448;            // +0x448
};

struct PLAYER_WORK {
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long m30;             // +0x30
    unsigned char _pad_38[0x460 - 0x38];
    unsigned long m460;            // +0x460
    unsigned char _pad_468[0x478 - 0x468];
    WEAPON_WORK *mpWeapon;         // +0x478
};

extern PLAYER_WORK *DAT_004e6e60;
extern unsigned char DAT_00551410;
extern classSALVO_CHECK DAT_0055fd00;
#define SOPEN(no) { SALVO_WSET_WORK *w_ = DAT_0055fd00.salvo_check_work_open(no, 0); WSET(w_, PNULL) }

int Salvo_check_trg00(classSALVO_CHECK *pSalvo)
{
    PLAYER_WORK *pPl = DAT_004e6e60;
    WEAPON_WORK *pWep;
    SALVO_WSET_WORK *w;

    if (pPl->mCondition & 0x20000000) {
        if (pPl->mCondition & 0x200000) {
            SOPEN(66)
            return 0;
        }
        SOPEN(0)
    } else {
        if ((pPl->m30 & 0x10) && (pWep = pPl->mpWeapon) != 0 && pWep->mType == 2 && (pWep->m448 & 7) == 3) {
            w = DAT_0055fd00.salvo_check_work_open(81, 0);
            WSET(w, PNULL)
            if (w && DAT_0055fd00.salvo_check_work_open(82, 0)) {
                pSalvo->ma38 |= 0x20000;
            }
        }
        if (DAT_00551410 && (pPl->m460 & 0x10000000000000UL)) {
            DAT_0055fd00.salvo_check_work_open(158, 0);
        }
    }
    return 0;
}

#endif
