// Salvo_check_trgb0  0x3b21b0  (224 bytes)  from salvo_check_opt.cpp
// Salvo_check_trgb0.  Only for NPC mode 34: bit 49 of +0x30 opens salvo work
// 176 and, when decius_nail_counter_up(pSalvo) returns 8, work 220; bit 50
// opens 221 and bit 51 opens 222.  Always returns 0.
//
// The mode test has to wrap the whole body (`if (m2 == 34) { ... } return 0;`)
// so the reject path branches to the trailing shared return-0.  The masks are
// lui 2/4/8 + dsll32, i.e. 0x0002/0x0004/0x0008 << 48, and +0x30 is reloaded
// before each test.  Both post-open gaps are filled with a dead WSET null test.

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
};

class classEMNPC_CORE {
public:
    char pad2[2];
    unsigned char m2;
    char pad30[0x30 - 3];
    unsigned long long m30;
};

extern unsigned char DAT_0055fd00[];

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);
extern "C" int decius_nail_counter_up__FP16classSALVO_CHECK(
    classSALVO_CHECK *);

int Salvo_check_trgb0(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    if (pEm->m2 == 34) {
        if ((pEm->m30 & 0x0002000000000000ULL) != 0) {
            {
                SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 176, 0);
                WSET(w_, PNULL)
            }
            if (decius_nail_counter_up__FP16classSALVO_CHECK(pSalvo) == 8) {
                {
                    SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 220, 0);
                    WSET(w_, PNULL)
                }
            }
        }
        if ((pEm->m30 & 0x0004000000000000ULL) != 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 221, 0);
        }
        if ((pEm->m30 & 0x0008000000000000ULL) != 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 222, 0);
        }
    }
    return 0;
}
