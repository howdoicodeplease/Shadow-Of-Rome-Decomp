// Recovered from c_salvo_check.cpp: pl_trg_check at 0x3af9e0, 412 bytes.
// classSALVO_CHECK::pl_trg_check: per-frame salvo trigger checks, scene switch

#ifndef RECOVERED_PL_TRG_CHECK_CPP
#define RECOVERED_PL_TRG_CHECK_CPP

class classCHARACTER;

class classPLAYER {
public:
    char pad0[0x20];
    unsigned long mFlag;
    char pad28[8];
    unsigned long mFlag2;
};

class classSALVO_CHECK {
public:
    char pad0[0x711];
    signed char m711;
    char pad712[0x71f - 0x712];
    unsigned char m71f;
    void salvo_check_work_open(int, classCHARACTER *);
    void pl_trg_check(void);
};

extern classPLAYER *DAT_004e6e60;
extern unsigned short DAT_004be2e8;

void Salvo_check_trg00(classSALVO_CHECK *);
void Salvo_check_trg56(classSALVO_CHECK *, classPLAYER *);
void Salvo_check_trg21(classSALVO_CHECK *);
void Salvo_check_trg2e(void);
void Salvo_check_trg1a(classSALVO_CHECK *);
void Salvo_check_trg37(classSALVO_CHECK *);
void Salvo_check_trg60(classSALVO_CHECK *, classPLAYER *);
void Salvo_check_trg70(classSALVO_CHECK *, classPLAYER *);
void Salvo_check_trgb2(classSALVO_CHECK *);
void Salvo_check_trgb4(classSALVO_CHECK *);
void Salvo_check_trgd2(classSALVO_CHECK *);
void Salvo_check_trg4c(classSALVO_CHECK *, classPLAYER *);

void classSALVO_CHECK::pl_trg_check(void)
{
    classPLAYER *pPl = DAT_004e6e60;

    if (pPl->mFlag & 0x2000000)
        salvo_check_work_open(10, 0);
    if (pPl->mFlag2 & 0x40001) {
        m71f = 1;
        Salvo_check_trg00(this);
    }
    if (pPl->mFlag & 0x10080000000UL)
        Salvo_check_trg56(this, pPl);
    Salvo_check_trg21(this);
    Salvo_check_trg2e();
    Salvo_check_trg1a(this);
    Salvo_check_trg37(this);
    Salvo_check_trg60(this, pPl);
    Salvo_check_trg70(this, pPl);
    switch (DAT_004be2e8) {
    case 119:
        Salvo_check_trgb2(this);
        break;
    case 135:
    case 258:
        Salvo_check_trgb4(this);
        break;
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
        Salvo_check_trgd2(this);
        break;
    }
    if (m711 == 0)
        Salvo_check_trg4c(this, pPl);
}

#endif
