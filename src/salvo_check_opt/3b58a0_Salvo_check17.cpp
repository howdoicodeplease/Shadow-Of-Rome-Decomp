// Recovered from salvo_check_opt.cpp: Salvo_check17 at 0x3b58a0, 312 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK17_CPP
#define RECOVERED_SALVO_CHECK17_CPP

class classCHARACTER;

class classEMNPC_CORE;

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[2];
    signed char mStep;             // +0x2
    signed char mCount;            // +0x3
    short mTimer;                  // +0x4
    short mFlag;                   // +0x6
    classEMNPC_CORE *mpEm;         // +0x8
};

class classSALVO_CHECK {
public:
    unsigned char _pad_0[0x720];
    unsigned char m720;            // +0x720
    SALVO_CHECK_WORK *salvo_check_work_open(int no, classCHARACTER *pChr);
};

#define PNULL ((classEMNPC_CORE *)0)
#define WSET(w, p) if (w) { if (p) { (w)->mpEm = (p); } }
#define SOPEN(no, p) { SALVO_CHECK_WORK *w_ = DAT_0055fd00.salvo_check_work_open(no, (classCHARACTER *)(p)); WSET(w_, p) }

extern classSALVO_CHECK DAT_0055fd00;
extern unsigned int DAT_00560730;
int salvo_check17_core(SALVO_CHECK_WORK *pWork);

int Salvo_check17(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    int ret = 0;
    classEMNPC_CORE *pEm = pWork->mpEm;

    switch (pWork->mStep) {
    case 0:
        pWork->mStep = 1;
        pWork->mCount = 0;
    case 1:
        pWork->mTimer = 90;
        pWork->mStep = 2;
        break;
    case 2:
        switch (ret = salvo_check17_core(pWork)) {
        case 1:
            if (pWork->mCount > 0) {
                SALVO_CHECK_WORK *w;
                SOPEN(7, PNULL)
                pSalvo->m720 = 3;
                w = DAT_0055fd00.salvo_check_work_open(24, (classCHARACTER *)pEm);
                WSET(w, pEm)
                if (w) {
                    DAT_00560730 |= 0x800000;
                }
                ret = 1;
            } else {
                pWork->mCount++;
                ret = 0;
                pWork->mStep = 1;
                return ret;
            }
            break;
        }
        break;
    }
    return ret;
}

#endif
