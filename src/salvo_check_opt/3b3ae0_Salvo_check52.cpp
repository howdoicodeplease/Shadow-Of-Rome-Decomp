// Salvo_check52  0x3b3ae0  (272 bytes)  from salvo_check_opt.cpp
// Salvo_check52.  State 0 just advances the work state to 1 and returns 0.
// Otherwise the player's +0x30 bit 3 selects the reject path: clearing bit 17
// of pSalvo's +0xa38 flags and returning 3.  With bit 3 set, bits 0 and 4 must
// both be set and the controller at player+0x478 must have byte +1 == 2 and
// (+0x448 & 7) == 3; that opens work 82 (clearing +0xa38 bit 17 when the open
// returns 0), then work 7, and returns 1.  Every other path returns 0.
//
// The player pointer must be loaded before the state check so MWCC sinks the
// global load into the bnez delay slot and saves pSalvo first.

class classCHARACTER;
struct SALVO_WSET_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

class classSALVO_CHECK {
public:
    char padA38[0xa38];
    int m0a38;
};

class classCTRL {
public:
    char pad1[1];
    unsigned char m1;
    char pad448[0x448 - 2];
    unsigned long long m448;
};

class classPLAYER {
public:
    char pad30[0x30];
    unsigned long long m30;
    char pad478[0x478 - 0x38];
    classCTRL *m478;
};

class SALVO_CHECK_WORK {
public:
    short f0;
    signed char state;
    unsigned char pad;
    short timer;
};

extern unsigned char DAT_0055fd00[];
extern classPLAYER *DAT_004e6e60;

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check52(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classPLAYER *pPl = DAT_004e6e60;
    if (pWork->state == 0) {
        pWork->state = pWork->state + 1;
        return 0;
    }
    if ((pPl->m30 & 8) == 0) {
        pSalvo->m0a38 = pSalvo->m0a38 & 0xfffdffff;
        return 3;
    }
    if ((pPl->m30 & 1) != 0 && (pPl->m30 & 0x10) != 0) {
        classCTRL *pCtrl = pPl->m478;
        if (pCtrl != 0 && pCtrl->m1 == 2 &&
            (pCtrl->m448 & 7) == 3) {
            if (salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 82, 0) == 0) {
                pSalvo->m0a38 = pSalvo->m0a38 & 0xfffdffff;
            }
            {
                SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 7, 0);
                WSET(w_, PNULL)
            }
            return 1;
        }
    }
    return 0;
}
