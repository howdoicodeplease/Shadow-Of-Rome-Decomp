// Salvo_checked  0x3b1940  (188 bytes)  from salvo_check_opt.cpp
// Salvo_checked.  When the work state byte at +3 is non-zero it opens work 7
// and returns 1.  Otherwise it reads the NPC at work+8, tests bit 50 of its
// +0x30 qword for hit_flag, runs salvo_check47_core(p, work, hit_flag) and, when
// that returns exactly 1, opens work 71 with the NPC as third argument, links
// the returned object's +8 slot to the NPC, increments the work state and
// returns 0.  On a core result other than 1 it returns that result.
//
// The if must be written `if (pWork->m3 == 0) { main } else { open 7; rep = 1; }`
// so MWCC places the else block out of line and emits retail's
// `bnez m3, else`; the `!= 0` order puts the then block inline.

class classSALVO_CHECK {
};

class classEMNPC_CORE {
public:
    char pad0[0x30];
    unsigned long long m30;
};

class SALVO_CHECK_WORK {
public:
    char pad0[3];
    signed char m3;
    char pad1[4];
    classEMNPC_CORE *m8;
};

extern unsigned char DAT_0055fd00[];

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);
extern "C" int salvo_check47_core__FP16classSALVO_CHECKP16SALVO_CHECK_WORKi(
    void *, void *, int);

int Salvo_checked(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classEMNPC_CORE *pEm = pWork->m8;
    int hit_flag = 0;
    int rep;
    if (pWork->m3 == 0) {
        if ((pEm->m30 & 0x4000000000000ULL) != 0) {
            hit_flag = 1;
        }
        rep = salvo_check47_core__FP16classSALVO_CHECKP16SALVO_CHECK_WORKi(
            pSalvo, pWork, hit_flag);
        if (rep == 1) {
            void *q =
                salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 71, pEm);
            if (q != 0 && pEm != 0) {
                *(classEMNPC_CORE **)((char *)q + 8) = pEm;
            }
            pWork->m3++;
            rep = 0;
        }
    } else {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 7, 0);
        rep = 1;
    }
    return rep;
}
