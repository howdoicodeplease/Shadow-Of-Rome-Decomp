// Salvo_check_trg0e  0x3b65c0  (224 bytes)  from salvo_check_opt.cpp
// Salvo_check_trg0e.  For NPC +0x30 bit 0 and +0x484 equal to the player at
// 0x4e6e60: mode +0x664 == 21 opens work 14 with the NPC as argument and
// returns 0; otherwise with +0x30 bit 7 set, a +0x48d value of 5 opens work 72
// with the NPC and returns 0.  All other paths return 0.
//
// The two outer guards are one `&&` so they share the trailing return-0.  The
// work-72 test must be a one-case `switch (pEm->m48d)` whose case body ends in
// `return 0;`: that places the case out of line after the switch default's
// `b` to the outer return, matching retail's two zero blocks.  A plain nested
// if (even with an inner return) merges one of them.

class classSALVO_CHECK {
};

class classPLAYER {
};

class classEMNPC_CORE {
public:
    char pad30[0x30];
    unsigned long long m30;
    char pad484[0x484 - 0x38];
    int m484;
    char pad48d[0x48d - 0x488];
    signed char m48d;
    char pad664[0x664 - 0x48e];
    signed char m664;
};

class SALVO_CHECK_WORK {
public:
    int m0;
    int m4;
    classEMNPC_CORE *m8;
};

extern unsigned char DAT_0055fd00[];
extern classPLAYER *DAT_004e6e60;

extern "C" SALVO_CHECK_WORK *
salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check_trg0e(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    if ((pEm->m30 & 1) != 0 && pEm->m484 == (int)DAT_004e6e60) {
        if (pEm->m664 == 21) {
            SALVO_CHECK_WORK *w =
                salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 14, pEm);
            if (w != 0 && pEm != 0) {
                w->m8 = pEm;
            }
            return 0;
        }
        if ((pEm->m30 & 0x80) != 0) {
            switch (pEm->m48d) {
            case 5:
                {
                    SALVO_CHECK_WORK *w =
                        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                            DAT_0055fd00, 72, pEm);
                    if (w != 0 && pEm != 0) {
                        w->m8 = pEm;
                    }
                    return 0;
                }
            }
        }
    }
    return 0;
}
