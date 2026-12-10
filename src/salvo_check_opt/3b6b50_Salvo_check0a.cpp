// Salvo_check0a  0x3b6b50  (204 bytes)  from salvo_check_opt.cpp
// Salvo_check0a.  Timed two-step check: state 0 sets a 360-frame timer and
// advances to 1; state 1 decrements the timer and returns 3 at zero, then
// looks at the global pointer at 0x560750.  When that pointer is null the
// function returns 0; otherwise, if either of its +0x20/+0x28 64-bit condition
// words has bit 60 set, it opens salvo work 7 and returns 1, else returns 3.
//
// The pointer must be loaded inside case 1 (retail loads it lazily at
// 0x3b6bb8).  Keep the mask test positive (`!= 0` opens the work) and the null
// test as `if (pPl != 0) { ... }` with the fall-through `return 0`: that gives
// retail's `beqz v1 -> ret0` and `beqz v0 -> ret3` branch layout, with the
// pointer/condition word sharing v1.

class classSALVO_CHECK {
};

class classPLAYER {
public:
    char pad20[0x20];
    unsigned long long m20;
    unsigned long long m28;
};

class SALVO_CHECK_WORK {
public:
    char pad2[2];
    signed char m2;
    short m4;
};

extern classPLAYER *DAT_00560750;
extern unsigned char DAT_0055fd00[];

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check0a(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    switch (pWork->m2) {
    case 0:
        pWork->m4 = 360;
        pWork->m2 = pWork->m2 + 1;
        break;
    case 1:
        {
            short v = pWork->m4 - 1;
            pWork->m4 = v;
            if (v == 0) {
                return 3;
            }
            {
                classPLAYER *pPl = DAT_00560750;
                if (pPl != 0) {
                    if (((pPl->m20 | pPl->m28) &
                         0x1000000000000000ULL) != 0) {
                        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                            DAT_0055fd00, 7, 0);
                        return 1;
                    }
                    return 3;
                }
            }
        }
        break;
    }
    return 0;
}
