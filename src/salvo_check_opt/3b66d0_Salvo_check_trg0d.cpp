// Salvo_check_trg0d  0x3b66d0  (196 bytes)  from salvo_check_opt.cpp
// Salvo_check_trg0d.  For an NPC with the +0x30 bit 0x2000000000 set, bit
// 0x80 in +0x30|+0x38, mode byte +0x48d equal to 6 and +0x484 equal to the
// global player at 0x4e6e60, opens salvo work 13 with the NPC as the third
// argument, links the NPC into the work's +8 slot, and opens work 103 when
// the salvo byte at +0x73d is 4.  Always returns 0.
//
// Two details matter: the work-13 call passes pEm (not null) as the argument
// (retail never writes a2 there because it still holds pEm), and the if body
// ends with a redundant `return 0;` (line 1943) in addition to the function's
// final one, which gives retail's two separate return-0 blocks.

class classSALVO_CHECK {
public:
    char pad73d[0x73d];
    unsigned char m73d;
};

class classPLAYER {
};

class classEMNPC_CORE {
public:
    char pad30[0x30];
    unsigned long long m30;
    unsigned long long m38;
    char pad484[0x484 - 0x40];
    int m484;
    char pad48d[0x48d - 0x488];
    signed char m48d;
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

int Salvo_check_trg0d(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    if ((pEm->m30 & 0x2000000000ULL) != 0 &&
        ((pEm->m30 | pEm->m38) & 0x80) != 0 &&
        pEm->m48d == 6 &&
        pEm->m484 == (int)DAT_004e6e60) {
        SALVO_CHECK_WORK *w =
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 13, pEm);
        if (w != 0 && pEm != 0) {
            w->m8 = pEm;
        }
        if (pSalvo->m73d == 4) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 103, 0);
        }
        return 0;
    }
    return 0;
}
