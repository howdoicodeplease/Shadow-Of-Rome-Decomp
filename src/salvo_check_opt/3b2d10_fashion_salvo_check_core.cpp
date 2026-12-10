// Recovered from salvo_check_opt.cpp: fashion_salvo_check_core at 0x3b2d10, 1180 bytes.
// group3 clean C

#ifndef RECOVERED_FASHION_SALVO_CHECK_CORE_CPP
#define RECOVERED_FASHION_SALVO_CHECK_CORE_CPP

class classCHARACTER;

class classWEAPON {
public:
    char pad0[2];
    unsigned char mId;
    char pad3[0x4e8 - 3];
    unsigned long mFlag;
};

class classSALVO_CHECK {
public:
    void *salvo_check_work_open(int, classCHARACTER *);
};

extern classSALVO_CHECK Salvo_check;
extern unsigned char DAT_00551410;

struct SALVO_WSET_WORK { int m0; int m4; classCHARACTER *m8; };
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }
#define OPEN(no) { SALVO_WSET_WORK *w = (SALVO_WSET_WORK *)Salvo_check.salvo_check_work_open(no, 0); WSET(w, PNULL) }

void fashion_salvo_check_core(classWEAPON *pWep_h, classWEAPON *pWep_r, classWEAPON *pWep_l)
{
    if (pWep_h && pWep_r) {
        switch (pWep_h->mId) {
        case 0x42: case 0x43: case 0x4e: case 0x4f:
            switch (pWep_r->mId) {
            case 3: case 4: case 0xd6: case 0xd7:
                OPEN(0x70);
                return;
            }
        }
    }
    if (pWep_h && !pWep_r && pWep_l) {
        switch (pWep_h->mId) {
        case 0x51: case 0x52: case 0x54: case 0x55:
            if (pWep_l->mId == 6) {
                OPEN(0x71);
                return;
            }
        }
    }
    if (!pWep_h && pWep_r && pWep_l
        && (pWep_r->mFlag & 0x0400000000000000UL) && pWep_l->mId == 0x25 && DAT_00551410 == 0) {
        OPEN(0x72);
        return;
    }
    if (pWep_h && pWep_r && pWep_l && pWep_h->mId == 0x37
        && (pWep_r->mId == 1 || pWep_r->mId == 0xd4) && pWep_l->mId == 0x31) {
        OPEN(0x73);
        return;
    }
    if (pWep_r && pWep_l && (pWep_r->mId == 0 || pWep_r->mId == 0x2d) && pWep_l->mId == 0x31) {
        if (!pWep_h) {
            OPEN(0x74);
            return;
        }
        if (pWep_h->mId == 0x37) {
            OPEN(0x75);
            return;
        }
    }
    if (pWep_h && pWep_r && pWep_l
        && pWep_h->mId == 0x36 && pWep_r->mId == 2 && pWep_l->mId == 0x30) {
        OPEN(0x76);
        return;
    }
    if (!pWep_h && pWep_r && pWep_l && pWep_l->mId == 6) {
        switch (pWep_r->mId) {
        case 0: case 1: case 0x2d: case 0xd4:
            OPEN(0x77);
            return;
        }
    }
    if (pWep_h && !pWep_r && pWep_l && pWep_h->mId == 0x42 && pWep_l->mId == 0x31) {
        OPEN(0x78);
        return;
    }
    if (pWep_h && !pWep_r && pWep_l && (pWep_h->mId == 0x33 || pWep_h->mId == 0x35)
        && (pWep_l->mFlag & 0x200000000000UL)) {
        OPEN(0x79);
        return;
    }
    if (pWep_h && pWep_r && !pWep_l && (pWep_h->mId == 0x54 || pWep_h->mId == 0x55)
        && (pWep_r->mFlag & 0x4000000000000UL)) {
        OPEN(0x7b);
        return;
    }
end:
    ;
}

#endif
