// Recovered from pl03.cpp: pl03_move_guard_reaction at 0x2ad910, 360 bytes.
// pl03_move_guard_reaction

#ifndef RECOVERED_PL03_MOVE_GUARD_REACTION_CPP
#define RECOVERED_PL03_MOVE_GUARD_REACTION_CPP

struct VIB_WORK;

class classTGT {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
};

class classCHARACTER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1_;
    unsigned char mRno2_;
    unsigned char mRno3_;
    char pad18[8];
    unsigned long mFlag;
    char pad28[0x4c9 - 0x28];
    signed char m4c9;
    char pad4ca[0x514 - 0x4ca];
    void *mp514;
    char pad518[0x51c - 0x518];
    classTGT *mp51c;
    char pad520[0x6c2 - 0x520];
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

signed char set_common_vib(VIB_WORK *, unsigned char, int, int);

static inline int pl03_ck_b(classPLAYER *pPl)
{
    if (pPl->mFlag & 0x20000000000000UL)
        return 0;
    if (pPl->mp514)
        return 1;
    return 0;
}

unsigned int pl03_move_guard_reaction(classPLAYER *pPl)
{
    unsigned int ret_flag;

    ret_flag = 0;
    switch (pPl->mRno2_) {
    case 0:
        pPl->com_damage_init(30, 0, 0, 10, 0);
        set_common_vib(&DAT_004b1ba4, pPl->m6c2, 1, 4);
        pPl->mRno2_++;
    case 1:
        if ((pPl->m7ec & 0x40000) && pPl->mp51c && (pPl->mp51c->m4e8 & 0x400000000UL))
            pPl->m4c9 = pPl->guard_flag_get();
        if (pPl->com_damage_move()) {
            if (pl03_ck_b(pPl))
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x3001900;
            else
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0;
            ret_flag = 1;
        }
        break;
    }
    if (pPl->mp514)
        pPl->mFlag |= 0x40;
    return ret_flag;
}

#endif
