// Recovered from salvo_check_opt.cpp: Salvo_check_trg37 at 0x3b4480, 412 bytes.
// Fable clean C

#ifndef RECOVERED_SALVO_CHECK_TRG37_CPP
#define RECOVERED_SALVO_CHECK_TRG37_CPP

class classCHARACTER;

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;           // +0x4e8
};

struct PARTNER_WORK {
    unsigned char _pad_0[0x51c];
    classWEAPON *mpWep;            // +0x51c
};

struct PLAYER_WORK {
    unsigned char _pad_0[0x20];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x484 - 0x28];
    PARTNER_WORK *mpPartner;       // +0x484
    unsigned char _pad_488[0x520 - 0x488];
    classWEAPON *mpWep_l;          // +0x520
    unsigned char _pad_524[0x544 - 0x524];
    classWEAPON *mpWep_h;          // +0x544
    unsigned char _pad_548[0x620 - 0x548];
    signed char m620;              // +0x620
};

struct SALVO_WSET_WORK { int m0; int m4; PARTNER_WORK *m8; };

class classSALVO_CHECK {
public:
    SALVO_WSET_WORK *salvo_check_work_open(int no, classCHARACTER *pChr);
};

#define PNULL ((PARTNER_WORK *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define SOPEN(no) { SALVO_WSET_WORK *w_ = DAT_0055fd00.salvo_check_work_open(no, 0); WSET(w_, PNULL) }

extern PLAYER_WORK *DAT_004e6e60;
extern unsigned char DAT_00551410;
extern classSALVO_CHECK DAT_0055fd00;
void fashion_salvo_check_core(classWEAPON *pWep_h, classWEAPON *pWep_r, classWEAPON *pWep_l);

void Salvo_check_trg37(classSALVO_CHECK *pSalvo)
{
    PLAYER_WORK *pPl = *(PLAYER_WORK * volatile *)&DAT_004e6e60;
    PARTNER_WORK *pPt;
    classWEAPON *pWep_r;
    classWEAPON *pWep_h = pPl->mpWep_h;
    classWEAPON *pWep_l = pPl->mpWep_l;
    unsigned long attr;
    int hit = 0;

    if ((pPl->mCondition & 0x80800000) == 0x80800000 && pPl->m620 == 38
        && (pPt = pPl->mpPartner) != 0 && (pWep_r = pPt->mpWep) != 0) {
        attr = pWep_r->mAttr;
        if ((attr & 0x400000000000000UL) && DAT_00551410 == 0) {
            SOPEN(149)
            hit = 1;
        } else {
            unsigned long kind = attr & 3;
            if (kind == 1) {
                DAT_0055fd00.salvo_check_work_open(55, 0);
                hit = 1;
            }
            if (kind == 3) {
                if (attr & 0x4000000000000UL) {
                    SOPEN(57)
                } else {
                    SOPEN(56)
                }
                hit = 1;
            }
        }
        if (hit) {
            SALVO_WSET_WORK *w;
            fashion_salvo_check_core(pWep_h, pWep_r, pWep_l);
            w = DAT_0055fd00.salvo_check_work_open(77, (classCHARACTER *)pPt);
            WSET(w, pPt)
        }
    }
}

#endif
