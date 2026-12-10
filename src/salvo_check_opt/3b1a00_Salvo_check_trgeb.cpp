// Recovered from salvo_check_opt.cpp: Salvo_check_trgeb at 0x3b1a00, 604 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK_TRGEB_CPP
#define RECOVERED_SALVO_CHECK_TRGEB_CPP

// Salvo_check_trgeb at 0x3b1a00, 604 bytes (salvo_check_opt.cpp).
// For NPC modes 66 and 77, condition bits 48 and 49 open salvos 235 and 238;
// bit 50 opens 237 (with the NPC) when the player is in state 1 with no
// sub state; then, while the chain test is on and not done, salvo 236 opens
// when the player holds none of the four listed weapon slots. Mode 67 with
// bit 48 opens 219. Modes 35 and 250 open 241 and 243 (with the NPC) when
// bits 49 and 50 newly turn on. Returns 0.

class classCHARACTER;

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x81b];
    unsigned char m81b;            // +0x81b
    unsigned char m81c;            // +0x81c
};

class classPLAYER {
public:
    unsigned char _pad_0[0x620];
    signed char m620;              // +0x620
    unsigned char _pad_621[0x64c - 0x621];
    signed char m64c;              // +0x64c
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char m2;              // +0x2
    unsigned char _pad_3[0x30 - 3];
    unsigned long m30;             // +0x30
    unsigned long m38;             // +0x38
    unsigned char _pad_40[0x51c - 0x40];
    void *mpWeapon[4];             // +0x51c
};

class SALVO_CHECK_WORK {
public:
    int m0;
    int m4;
    classEMNPC_CORE *m8;
};

extern unsigned char DAT_0055fd00[];
extern unsigned char DAT_004b1838[4] __attribute__((section(".sdata")));

extern "C" SALVO_CHECK_WORK *
salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check_trgeb(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    if (pEm->m2 == 66 || pEm->m2 == 77) {
        if ((pEm->m30 & 0x1000000000000UL) != 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 235, 0);
        }
        if ((pEm->m30 & 0x2000000000000UL) != 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 238, 0);
        }
        if ((pEm->m30 & 0x4000000000000UL) != 0) {
            if (pPl->m620 == 1 && pPl->m64c == 0) {
                SALVO_CHECK_WORK *w =
                    salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                        DAT_0055fd00, 237, pEm);
                if (w != 0 && pEm != 0) {
                    w->m8 = pEm;
                }
            }
        }
        if (pSalvo->m81b != 0 && pSalvo->m81c == 0) {
            int i;
            int flag = 0;
            for (i = 0; i < 4; i++) {
                if (pEm->mpWeapon[DAT_004b1838[i]] != 0) {
                    flag = 1;
                }
            }
            if (flag == 0) {
                salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 236, 0);
            }
        }
    }
    if (pEm->m2 == 67) {
        if ((pEm->m30 & 0x1000000000000UL) != 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 219, 0);
        }
    }
    if (pEm->m2 == 35 || pEm->m2 == 250) {
        if (((pEm->m30 & 0x2000000000000UL) & ~(pEm->m38 & 0x2000000000000UL)) != 0) {
            SALVO_CHECK_WORK *w =
                salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 241, pEm);
            if (w != 0 && pEm != 0) {
                w->m8 = pEm;
            }
        }
        if (((pEm->m30 & 0x4000000000000UL) & ~(pEm->m38 & 0x4000000000000UL)) != 0) {
            SALVO_CHECK_WORK *w =
                salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 243, pEm);
            if (w != 0 && pEm != 0) {
                w->m8 = pEm;
            }
        }
    }
    return 0;
}

#endif
