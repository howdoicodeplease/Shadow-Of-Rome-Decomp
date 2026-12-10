// Recovered from pl_common.cpp: Pl_move_guard at 0x1642a0, 856 bytes.
// group2 clean C: guard_ck inline from Pl_move_guard_reaction plus a lockon_ck inline

// Pl_move_guard at 0x1642a0, 856 bytes.
// Player guard: picks the guard motion from the weapons in hand, then holds
// the guard while the guard button stays down.

#ifndef RECOVERED_PL_MOVE_GUARD_CPP
#define RECOVERED_PL_MOVE_GUARD_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int no, int blend);
};

class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};

class classCHARACTER {
public:
    char pad0[0x16];
    unsigned char mRno2_;
    char pad17[0x20 - 0x17];
    unsigned long m20;
    char pad28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad220[0x448 - 0x220];
    unsigned long m448;
    char pad450[0x4c9 - 0x450];
    signed char m4c9;
    char pad4ca[0x51c - 0x4ca];
    classWEAPON *mp51c;
    classWEAPON *mp520;
    char pad524[0x7ec - 0x524];
    unsigned int m7ec;
    signed char guard_flag_get();
    void com_wep_ex_motion_set(int, int);
};

class classPLAYER : public classCHARACTER {
};

extern int DAT_005233a4;

void Pl_wait_param_set(classPLAYER *, int);

static inline int guard_ck(classPLAYER *pPl)
{
    classWEAPON *b = pPl->mp51c;
    classWEAPON *a = pPl->mp520;
    if (pPl->m448 & 0xc0)
        return 0;
    if (pPl->m7ec & 0x1000000) {
        if (!b || (b->m4e8 & 0x400000000UL) || (a && (a->m4e8 & 0x20000000)))
            return 1;
    }
    return 0;
}

static inline int lockon_ck(classPLAYER *pPl)
{
    classWEAPON *a = pPl->mp520;
    if (pPl->m7ec & 0x10000) {
        if (!(pPl->m448 & 0xc0))
            return 1;
        if (!(pPl->m7ec & 0x400000) || (a && (a->m4e8 & 0x800000000000UL)))
            return 1;
        return 2;
    }
    return 0;
}

unsigned int Pl_move_guard(classPLAYER *pPl)
{
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;

    pWep_rh = pPl->mp51c;
    pWep_lh = pPl->mp520;
    DAT_005233a4 = 2;
    switch (pPl->mRno2_) {
    case 0:
        switch (pPl->m4c9 = pPl->guard_flag_get()) {
        case 1:
            pPl->com_wep_ex_motion_set(0, 0);
            if (pWep_rh) {
                if (!(pWep_rh->m4e8 & 2)) {
                    pPl->mpMotion->set(1502, 64);
                } else {
                    pPl->mpMotion->set(1500, 64);
                }
            } else if (pWep_lh && (pWep_lh->m4e8 & 0x600000000000UL)) {
                pPl->com_wep_ex_motion_set(1, 0);
                pPl->mpMotion->set(1500, 64);
            } else {
                pPl->mpMotion->set(1500, 64);
            }
            break;
        case 2:
            pPl->com_wep_ex_motion_set(1, 0);
            if (pWep_lh) {
                if (pWep_lh->m4e8 & 0x20000000) {
                    pPl->mpMotion->set(1532, 64);
                } else {
                    pPl->mpMotion->set(1498, 64);
                }
            } else {
                pPl->mpMotion->set(1328, 64);
            }
            break;
        }
        pPl->mRno2_++;
        break;
    case 1:
        if (guard_ck(pPl)) {
            pPl->m4c9 = pPl->guard_flag_get();
        } else {
            Pl_wait_param_set(pPl, 0);
        }
        break;
    }
    if (lockon_ck(pPl)) {
        pPl->m20 |= 0x4000000;
    }
    pPl->m20 |= 0x20000001;
    return 0;
}

#endif
