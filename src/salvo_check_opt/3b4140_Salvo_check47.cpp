// Salvo_check47  0x3b4140  (212 bytes)  from salvo_check_opt.cpp
// Salvo_check47.  NPC modes 66 and 77 open salvo work 7 and return 1.
// Otherwise the guard flag is set only when Pr_atck_by_pl_check(&npc,
// 0x2000000001, 0) is non-zero and the NPC's +0x20 condition word has neither
// bit 32 nor bit 29 set (mask 0x120000000); the flag is then passed to
// salvo_check47_core as the third argument, tail-called.  A post-call
// a dead WSET null test supplies retail's scheduling gap before the return-1 block.

class classCHARACTER;
struct SALVO_WSET_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

class classSALVO_CHECK {
};

class classEMNPC_CORE {
public:
    char pad2[2];
    unsigned char m2;
    char pad20[0x20 - 3];
    unsigned long long m20;
};

class SALVO_CHECK_WORK {
public:
    int m0;
    int m4;
    classEMNPC_CORE *m8;
};

extern unsigned char DAT_0055fd00[];

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);
extern "C" int Pr_atck_by_pl_check__FP15classEMNPC_COREUli(
    classEMNPC_CORE *, unsigned long, int);
extern "C" int salvo_check47_core__FP16classSALVO_CHECKP16SALVO_CHECK_WORKi(
    classSALVO_CHECK *, SALVO_CHECK_WORK *, int);

int Salvo_check47(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classEMNPC_CORE *pEm = (classEMNPC_CORE *)pWork->m8;
    int flag = 0;
    if (pEm->m2 == 66 || pEm->m2 == 77) {
        {
            SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 7, 0);
            WSET(w_, PNULL)
        }
        return 1;
    }
    if (Pr_atck_by_pl_check__FP15classEMNPC_COREUli(
            pEm, 0x2000000001UL, 0) != 0 &&
        (pEm->m20 & 0x120000000ULL) == 0) {
        flag = 1;
    }
    return salvo_check47_core__FP16classSALVO_CHECKP16SALVO_CHECK_WORKi(
        pSalvo, pWork, flag);
}
