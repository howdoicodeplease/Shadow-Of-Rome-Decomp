// Recovered from c_salvo_check.cpp: Salvo_check_trg09 at 0x3b6c20, 272 bytes.

#ifndef RECOVERED_SALVO_CHECK_TRG09_CPP
#define RECOVERED_SALVO_CHECK_TRG09_CPP

class classPLAYER;
class classSALVO_CHECK;
class classEMNPC_CORE {
public:
    char pad0[0x20];
    unsigned long long m20;
    unsigned long long m28;
    char pad1[0x664 - 0x30];
    signed char m664;
    char pad2[0x753 - 0x665];
    signed char m753;
};
class classOM {
public:
    char pad0[8];
    classEMNPC_CORE *m8;
};

extern unsigned char DAT_0055fd00;
extern "C" int Pr_atck_by_pl_check(classEMNPC_CORE *, unsigned long, int);
extern "C" classOM *Pr_throw_atck_by_pl_check(classEMNPC_CORE *, unsigned long,
                                              int);
extern "C" classOM *FUN_003afb80(void *, int, classEMNPC_CORE *);

int Salvo_check_trg09(classSALVO_CHECK *pSalvo, classPLAYER *pPlayer,
                      classEMNPC_CORE *pEm)
{
    if (Pr_atck_by_pl_check(pEm, 1, 0) != 0 ||
            Pr_throw_atck_by_pl_check(pEm, 1, 0) != 0) {
        if (pEm->m753 == 13 && pEm->m664 != 23)
            return 0;
        if (((pEm->m20 | pEm->m28) & 0x2000000000000000ULL) != 0) {
            switch (pEm->m664) {
            case 19:
            case 20:
            case 21:
            case 22:
                return 0;
            }
            classOM *w = FUN_003afb80(&DAT_0055fd00, 9, pEm);
            if (w != 0 && pEm != 0)
                w->m8 = pEm;
            return 0;
        }
    }
    return 0;
}

#endif
