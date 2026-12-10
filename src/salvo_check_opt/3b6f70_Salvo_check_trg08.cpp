// Recovered from salvo_check_opt.cpp: Salvo_check_trg08 at 0x3b6f70, 408 bytes.
// Fable clean C

#ifndef RECOVERED_SALVO_CHECK_TRG08_CPP
#define RECOVERED_SALVO_CHECK_TRG08_CPP

class classCHARACTER;

struct WEAPON_WORK {
    unsigned char _pad_0;
    unsigned char mType;           // +0x1
    unsigned char _pad_2[0x4e8 - 2];
    unsigned long mAttr;           // +0x4e8
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1[0x20 - 1];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    unsigned long m30;             // +0x30
    unsigned char _pad_38[0x47c - 0x38];
    WEAPON_WORK *mpWep_l;          // +0x47c
    unsigned char _pad_480[0x664 - 0x480];
    signed char m664;              // +0x664
    unsigned char _pad_665[0x753 - 0x665];
    signed char m753;              // +0x753
};

struct SALVO_CHECK_WORK {
    unsigned char _pad_0[2];
    signed char mStep;             // +0x2
    unsigned char _pad_3;
    short mTimer;                  // +0x4
    unsigned short mFlag;          // +0x6
    classEMNPC_CORE *mpEm;         // +0x8
};

class classSALVO_CHECK {
public:
    SALVO_CHECK_WORK *salvo_check_work_open(int no, classCHARACTER *pChr);
};

#define WSET(w, p) if (w) { if (p) { (w)->mpEm = (p); } }

extern classSALVO_CHECK DAT_0055fd00;
int Pr_atck_by_pl_check(classEMNPC_CORE *pEm, unsigned long attr, int mode);

static inline int flag_two(int flag, unsigned long kind) { return (kind == 2) | flag; }

int Salvo_check_trg08(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork, classEMNPC_CORE *pEm)
{
    int flag = 0;
    WEAPON_WORK *pWep;
    SALVO_CHECK_WORK *w;
    unsigned long kind;

    if (pEm->m30 & 8) {
        return 0;
    }
    if (Pr_atck_by_pl_check(pEm, 1, 0)) {
        if (pEm->mCondition & 0x120000000UL) {
            return 0;
        }
        if (pEm->m753 == 13 && pEm->m664 != 23) {
            return 0;
        }
        pWep = pEm->mpWep_l;
        if (pWep != 0 && pWep->mType == 4) {
            kind = pWep->mAttr & 3;
            switch (kind) {
            case 2:
                flag = 128;
            case 1:
            case 3:
                w = DAT_0055fd00.salvo_check_work_open(8, (classCHARACTER *)pEm);
                WSET(w, pEm)
                if (w) {
                    flag = flag_two(flag, kind);
                    w->mFlag = flag;
                    w = DAT_0055fd00.salvo_check_work_open(23, (classCHARACTER *)pEm);
                    WSET(w, pEm)
                    if (w) {
                        w->mFlag = flag;
                    }
                    return 0;
                }
                break;
            default:
                return 0;
            }
        }
    }
    return 0;
}

#endif
