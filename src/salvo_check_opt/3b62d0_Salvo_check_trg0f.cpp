// Salvo_check_trg0f  0x3b62d0  (236 bytes)  from salvo_check_opt.cpp
// Salvo_check_trg0f.  Requires NPC +0x30 bit 0 and +0x20 bit 55.  When the
// controller at +0x474 has bytes +1 == 12, +2 == 8 and +0x380 equal to the
// player, it grants career 35 (gain_career on the save data at 0x551c00) and
// opens salvo work 45.  Otherwise, when +0x47c or +0x480 is non-zero, or
// +0x460 has bit 54, it opens work 15.  Always returns 0.
//
// The two outer guards must be one `&&` condition so their failures share the
// trailing return-0 block.  The masks are 0x0080000000000000 and
// 0x0040000000000000 (MWCC emits lui 0x80/0x40 + dsll32); writing them as
// 0x8000000000/0x4000000000 emits li and differs by two words.

class classSALVO_CHECK {
};

class classPLAYER {
};

class classCTRL {
public:
    char pad1[1];
    unsigned char m1;
    unsigned char m2;
    char pad380[0x380 - 3];
    int m380;
};

class classEMNPC_CORE {
public:
    char pad20[0x20];
    unsigned long long m20;
    char pad30[0x30 - 0x28];
    unsigned long long m30;
    char pad460[0x460 - 0x38];
    unsigned long long m460;
    char pad474[0x474 - 0x468];
    classCTRL *m474;
    char pad47c[0x47c - 0x478];
    int m47c;
    int m480;
};

extern unsigned char DAT_0055fd00[];
extern char DAT_00551c00;

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);
extern "C" void gain_career__13classSAVEDATAFii(void *, int, int);

int Salvo_check_trg0f(classSALVO_CHECK *pSalvo, classPLAYER *pPl,
                      classEMNPC_CORE *pEm)
{
    if ((pEm->m30 & 1) != 0 &&
        (pEm->m20 & 0x0080000000000000ULL) != 0) {
        classCTRL *pCtrl = pEm->m474;
        if (pCtrl->m1 == 12 && pCtrl->m2 == 8 &&
            pCtrl->m380 == (int)pPl) {
            gain_career__13classSAVEDATAFii(&DAT_00551c00, 35, 1);
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 45, 0);
            return 0;
        }
        if (pEm->m47c != 0 || pEm->m480 != 0 ||
            (pEm->m460 & 0x0040000000000000ULL) != 0) {
            salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 15, 0);
        }
    }
    return 0;
}
