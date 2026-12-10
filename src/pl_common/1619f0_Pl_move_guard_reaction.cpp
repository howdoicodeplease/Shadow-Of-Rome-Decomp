// Recovered from pl_common.cpp: Pl_move_guard_reaction at 0x1619f0, 460 bytes.
// exact; guard_ck inline with || chain, decl order b before a

#ifndef RECOVERED_PL_MOVE_GUARD_REACTION_CPP
#define RECOVERED_PL_MOVE_GUARD_REACTION_CPP

struct VIB_WORK;

class classTGT {
public:
    char pad0[0x382];
    short m382;
    char pad384[0x4e8 - 0x384];
    unsigned long m4e8;
};

class classCHARACTER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1_;
    unsigned char mRno2_;
    unsigned char mRno3_;
    char pad18[0x448 - 0x18];
    unsigned long m448;
    char pad450[0x484 - 0x450];
    classTGT *mpHold;
    char pad488[0x4c9 - 0x488];
    signed char m4c9;
    char pad4ca[0x51c - 0x4ca];
    classTGT *mp51c;
    classTGT *mp520;
    char pad524[0x66f - 0x524];
    signed char m66f;
    char pad670[0x6c2 - 0x670];
    unsigned char m6c2;
    char pad6c3[0x7ec - 0x6c3];
    unsigned int m7ec;
    void com_damage_init(int, int, int, int, signed char);
    int com_damage_move();
    signed char guard_flag_get();
};

class classPLAYER : public classCHARACTER {
};

extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern int DAT_005233a4;

signed char set_common_vib(VIB_WORK *, unsigned char, int, int);
void Pl_wait_param_set(classPLAYER *, int);
void Pl00_drag_motion_set(classPLAYER *);

static inline int guard_ck(classPLAYER *pPl)
{
    classTGT *b = pPl->mp51c;
    classTGT *a = pPl->mp520;
    if (pPl->m448 & 0xc0)
        return 0;
    if (pPl->m7ec & 0x1000000) {
        if (!b || (b->m4e8 & 0x400000000UL) || (a && (a->m4e8 & 0x20000000)))
            return 1;
    }
    return 0;
}

unsigned int Pl_move_guard_reaction(classPLAYER *pPl)
{
    classTGT *pHold_char;
    unsigned int ret_flag;

    pHold_char = pPl->mpHold;
    ret_flag = 0;
    if (DAT_005233a4 != 4)
        DAT_005233a4 = 2;
    switch (pPl->mRno2_) {
    case 0:
        pPl->com_damage_init(16, pPl->mRno3_, 0, 10, 0);
        set_common_vib(&DAT_004b1ba4, pPl->m6c2, 1, 4);
        pPl->m66f = 0;
        pPl->mRno2_++;
    case 1:
        if (guard_ck(pPl))
            pPl->m4c9 = pPl->guard_flag_get();
        if (pPl->com_damage_move()) {
            if ((pPl->mRno3_ >> 4) != 3) {
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x1b00;
            } else if (pHold_char->m382 < 0) {
                Pl_wait_param_set(pPl, 0);
            } else {
                Pl00_drag_motion_set(pPl);
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x900;
            }
            ret_flag = 1;
        }
        break;
    }
    return ret_flag;
}

#endif
