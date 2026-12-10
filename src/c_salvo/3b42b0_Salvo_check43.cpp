// Recovered from c_salvo_check.cpp: Salvo_check43 at 0x3b42b0, 360 bytes.

#ifndef RECOVERED_SALVO_CHECK43_CPP
#define RECOVERED_SALVO_CHECK43_CPP

class classCHARACTER {
public:
    char pad0[0x382];
    short m382;
    char pad1[0x673 - 0x384];
    signed char m673;
};
class classPLAYER {
public:
    char pad0[0x20];
    unsigned long long m20;
    unsigned long long m28;
    unsigned long long m30;
    char pad1[0x484 - 0x38];
    classCHARACTER *m484;
};
class classSALVO_CHECK {
public:
    char pad0[0xa38];
    int m0a38;
};
struct SALVO_CHECK_WORK {
    char pad0[2];
    signed char m2;
    short m4;
};

extern classPLAYER *DAT_004e6e60;
extern unsigned char DAT_0055fd00;
extern int DAT_00560738;
extern "C" int FUN_003afb80(void *, int, int);

struct SALVO_W_ { unsigned char _pad_0[8]; void *mpEm; };
#define PNULL ((void *)0)
#define WSET(w, p) if (w) { if (p) { (w)->mpEm = (p); } }
#define SOPEN(no) { SALVO_W_ *w_ = (SALVO_W_ *)FUN_003afb80(&DAT_0055fd00, no, 0); WSET(w_, PNULL) }
int Salvo_check43(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classPLAYER *pPlayer = DAT_004e6e60;
    int flag = 0;
    switch (pWork->m2) {
    case 0:
        pWork->m4 = 120;
        pWork->m2++;
        break;
    case 1:
        if ((pPlayer->m20 & 0x200000) == 0) {
            if (pPlayer->m484 != 0) {
                classCHARACTER *p = pPlayer->m484;
                if (p->m382 < 0 && p->m673 != 8)
                    FUN_003afb80(&DAT_0055fd00, 68, 0);
            }
            flag = 1;
        } else {
            if ((pPlayer->m30 & 1) != 0 &&
                    ((pPlayer->m20 & 0x20000000) &
                     ~(pPlayer->m28 & 0x20000000)) != 0) {
                if (FUN_003afb80(&DAT_0055fd00, 67, 0) != 0)
                    DAT_00560738 |= 4;
                SOPEN(7)
                SOPEN(7)
                return 1;
            }
        }
        break;
    }
    if (flag != 0) {
        pSalvo->m0a38 &= ~4;
        return 3;
    }
    return 0;
}

#endif
