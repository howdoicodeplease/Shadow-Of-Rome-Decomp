// Salvo_check_trg31  0x3b4870  (252 bytes)  from salvo_check_opt.cpp
// Salvo_check_trg31.  Runs Pr_atck_by_pl_check(npc, 1, 0); when the player has
// bit 33 in either +0x20 or +0x28, NPC +0x30 bit 4 is set and NPC +0x382 is
// negative, it grants career 15, then opens work 49 and returns 0 when the
// controller's +1 byte is 4; otherwise, when NPC +0x731 is clear and +0x77e is
// below 2, it opens work 42.  Always returns 0.
//
// Nest the guard chain as ifs inside ifs and keep a single trailing `return 0`
// so all rejects share the final zero block; the work-49 body keeps its own
// `return 0` (the second zero block).  The +0x382 test is signed (`lh`/bgez).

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

class classPLAYER {
public:
    char pad20[0x20];
    unsigned long long m20;
    unsigned long long m28;
};

class classCTRL {
public:
    char pad1[1];
    unsigned char m1;
};

class classEMNPC_CORE {
public:
    char pad30[0x30];
    unsigned long long m30;
    char pad382[0x382 - 0x38];
    short m382;
    char pad474[0x474 - 0x384];
    classCTRL *m474;
    char pad731[0x731 - 0x478];
    signed char m731;
    char pad77e[0x77e - 0x732];
    unsigned char m77e;
};

extern unsigned char DAT_0055fd00[];
extern char DAT_00551c00;

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);
extern "C" int Pr_atck_by_pl_check__FP15classEMNPC_COREUli(
    classEMNPC_CORE *, unsigned long, int);
extern "C" void gain_career__13classSAVEDATAFii(void *, int, int);

int Salvo_check_trg31(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    if (Pr_atck_by_pl_check__FP15classEMNPC_COREUli(pEm, 1, 0) != 0) {
        if ((pPl->m20 & 0x200000000ULL) != 0 ||
            (pPl->m28 & 0x200000000ULL) != 0) {
            if ((pEm->m30 & 0x10) != 0) {
                if (pEm->m382 < 0) {
                    gain_career__13classSAVEDATAFii(&DAT_00551c00, 15, 1);
                    classCTRL *pCtrl = pEm->m474;
                    if (pCtrl->m1 == 4) {
                        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                            DAT_0055fd00, 49, 0);
                        return 0;
                    }
                    if (pEm->m731 == 0) {
                        if (pEm->m77e < 2) {
                            {
                                SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                                DAT_0055fd00, 42, 0);
                                WSET(w_, PNULL)
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
