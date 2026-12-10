// Salvo_check02  0x3b7a10  (200 bytes)  from salvo_check_opt.cpp
// Salvo_check02.  With the NPC bit 0x2000000000 clear, opens salvo work 3
// with the NPC as argument, stores the NPC into the work's +8 slot when both
// are non-null and remembers the work pointer; with the bit set it opens work
// 145 when the NPC byte at +0x77d is clear.  When a work was opened it ORs 4
// into the global flags word at 0x560730, then always opens work 7 and
// returns 1.
//
// The work pointer must be a typed SALVO_CHECK_WORK* and the result has to go
// through a separate `w` local that `pWork2` is assigned from after the null
// checks; assigning the call result straight to pWork2 moves it out of v0 too
// early (13 words off).  Variant layout that matches: pWork2 declared before
// pEm and initialised to 0, and the mask test written as `== 0` so the work-3
// arm stays inline and the 0x77d arm is out of line.  A trailing a dead WSET null test
// supplies retail's post-call scheduling gap before the epilogue.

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
    char pad30[0x30];
    unsigned long long m30;
    char pad77d[0x77d - 0x38];
    signed char m77d;
};

class SALVO_CHECK_WORK {
public:
    int m0;
    short m4;
    short pad6;
    classEMNPC_CORE *m8;
};

extern unsigned char DAT_0055fd00[];
extern unsigned int DAT_00560730;

extern "C" SALVO_CHECK_WORK *
salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check02(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    SALVO_CHECK_WORK *pWork2 = 0;
    classEMNPC_CORE *pEm = (classEMNPC_CORE *)pWork->m8;
    if ((pEm->m30 & 0x2000000000ULL) == 0) {
        SALVO_CHECK_WORK *w =
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 3, pEm);
        if (w != 0 && pEm != 0) {
            w->m8 = pEm;
        }
        pWork2 = w;
    } else {
        if (pEm->m77d == 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 145, 0);
        }
    }
    if (pWork2 != 0) {
        DAT_00560730 |= 4;
    }
    {
        SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
        DAT_0055fd00, 7, 0);
        WSET(w_, PNULL)
    }
    return 1;
}
