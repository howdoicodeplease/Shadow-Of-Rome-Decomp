// Salvo_checkfe  0x3b1010  (324 bytes)  from salvo_check_opt.cpp
// Salvo_checkfe.  Steps the work timer at +4 through three states: 0 sets 180
// and advances to 1; 1 decrements and rejects on a negative timer or the
// player's +0x30 0x4fe bits, and moves to state 2 when the +0x20/+0x28
// 0x2000000 bits differ; 2 first returns 1 after opening work 7 when the
// salvo byte +6 is set, otherwise repeats state 1's checks plus the +5 gate.
// The player pointer is the global at 0x4e6e60.
//
// The counter test must be `int v = m4 - 1; m4 = v; if ((long)(short)v < 0)`
// so MWCC emits retail's single dsll32/dsra32 sign-extension pair.  The flag
// and +5 rejects share `ret3`, which must be placed before `ret0` via
// `goto ret0` after the switch; that reproduces retail's ret3-before-ret0
// layout and the `bnez -> ret3` / `beqz -> ret0` branches.

class classPLAYER {
public:
    char pad20[0x20];
    unsigned long long m20;
    unsigned long long m28;
    unsigned long long m30;
};

class classSALVO_CHECK {
public:
    char pad5[5];
    signed char m5;
    signed char m6;
};

class SALVO_CHECK_WORK {
public:
    char pad2[2];
    signed char m2;
    short m4;
};

extern classPLAYER *DAT_004e6e60;
extern unsigned char DAT_0055fd00[];

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_checkfe(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classPLAYER *pPl = DAT_004e6e60;
    switch (pWork->m2) {
    case 0:
        pWork->m4 = 180;
        pWork->m2 = 1;
        break;
    case 1:
        {
            int v = pWork->m4 - 1;
            pWork->m4 = v;
            if ((long)(short)v < 0) {
                return 3;
            }
            if ((pPl->m30 & 0x4fe) != 0) {
                return 3;
            }
            if (((pPl->m20 & 0x2000000ULL) &
                 ~(pPl->m28 & 0x2000000ULL)) != 0) {
                pWork->m4 = 180;
                pWork->m2 = 2;
            }
        }
        break;
    case 2:
        if (pSalvo->m6 != 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 7, 0);
            return 1;
        }
        {
            int v2 = pWork->m4 - 1;
            pWork->m4 = v2;
            if ((long)(short)v2 < 0) {
                return 3;
            }
            if ((pPl->m30 & 0x4fe) != 0) {
                goto ret3;
            }
            if (pSalvo->m5 != 0) {
                goto ret3;
            }
        }
        break;
    }
    goto ret0;
ret3:
    return 3;
ret0:
    return 0;
}
