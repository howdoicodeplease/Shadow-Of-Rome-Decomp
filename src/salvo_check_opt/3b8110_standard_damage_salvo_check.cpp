// Recovered from salvo_check_opt.cpp: standard_damage_salvo_check at 0x3b8110, 680 bytes.
// group3 clean C

#ifndef RECOVERED_STANDARD_DAMAGE_SALVO_CHECK_CPP
#define RECOVERED_STANDARD_DAMAGE_SALVO_CHECK_CPP

class classCHARACTER;
class classSALVO_CHECK {
public:
    void *salvo_check_work_open(int id, classCHARACTER *pCh);
    char pad0[0x71f];
    signed char m71f;
    char pad1[0x762 - 0x720];
    unsigned char m762;
};
class classSAVEDATA {
public:
    void gain_career(int id, int n);
};
class classPLAYER {
public:
    char pad0[0x94];
    float m94;
    char pad1[0x651 - 0x98];
    signed char m651;
};
class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char m2;
    char pad1[0x28 - 3];
    unsigned long m28;
    unsigned long m30;
    char pad2[0x94 - 0x38];
    float m94;
    char pad3[0x458 - 0x98];
    unsigned long m458;
    unsigned long m460;
    char pad4[0x664 - 0x468];
    signed char m664;
};

struct SALVO_WSET_WORK { int m0; int m4; classCHARACTER *m8; };
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
extern classSALVO_CHECK DAT_0055fd00;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_00551410;

int standard_damage_salvo_check(classSALVO_CHECK *pSalvo, classPLAYER *pPl, classEMNPC_CORE *pEm)
{
    if (pSalvo->m71f == 0) {
        DAT_0055fd00.salvo_check_work_open(53, 0);
        pSalvo->m71f = 1;
    }
    if ((pEm->m30 & 0x20000000000ULL) || (pEm->m30 & 0x10000000000ULL)) {
        SALVO_WSET_WORK *w;
        if (pEm->m30 & 0x10000000000ULL) {
            DAT_00551c00.gain_career(33, 1);
        }
        w = (SALVO_WSET_WORK *)DAT_0055fd00.salvo_check_work_open(50, 0);
        WSET(w, PNULL)
        if (w) {
            if (pEm->m30 & 0x10000000000ULL) {
                if (pEm->m2 == 46) DAT_0055fd00.salvo_check_work_open(234, 0);
                if (pEm->m2 == 48) DAT_0055fd00.salvo_check_work_open(239, 0);
            }
            if (pSalvo->m762 == 4) DAT_0055fd00.salvo_check_work_open(100, 0);
        }
    }
    if (pEm->m28 & 0x4000000000000000ULL) DAT_0055fd00.salvo_check_work_open(29, 0);
    if ((pEm->m30 & 0x1000) && (pEm->m460 & 0x10000000000ULL)) DAT_0055fd00.salvo_check_work_open(62, 0);
    if (pEm->m28 & 0x20) {
        DAT_0055fd00.salvo_check_work_open(74, 0);
        if (DAT_00551410 && (pEm->m28 & 0x100000000000000ULL) && (pEm->m460 & 0x1000000000000ULL)
            && pEm->m94 <= pPl->m94) {
            DAT_0055fd00.salvo_check_work_open(152, 0);
        }
    }
    if (pEm->m28 & 0x8000000000ULL) DAT_0055fd00.salvo_check_work_open(170, 0);
    if (((pEm->m458 & 0x40000000000ULL) && pPl->m651 > 0) || pEm->m664 == 23) {
        DAT_0055fd00.salvo_check_work_open(94, 0);
    }
    return 0;
}

#endif
