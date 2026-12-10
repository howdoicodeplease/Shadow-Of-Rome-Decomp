// Recovered from pl03.cpp: pl03_move_damage_low_common at 0x2ad680, 368 bytes.
// pl03_move_damage_low_common

#ifndef RECOVERED_PL03_MOVE_DAMAGE_LOW_COMMON_CPP
#define RECOVERED_PL03_MOVE_DAMAGE_LOW_COMMON_CPP

class classCHARACTER {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1_;
    unsigned char mRno2_;
    unsigned char mRno3_;
    char pad18[8];
    unsigned long mFlag;
    char pad28[0x240 - 0x28];
    int m240;
    char pad244[0x514 - 0x244];
    void *mp514;
    void com_damage_init(int, int, int, int, signed char);
    int com_damage_move();
};

class classPLAYER : public classCHARACTER {
};

extern int DAT_005233a4;

static inline int pl03_ck_b(classPLAYER *pPl)
{
    if (pPl->mFlag & 0x20000000000000UL)
        return 0;
    if (pPl->mp514)
        return 1;
    return 0;
}

unsigned int pl03_move_damage_low_common(classPLAYER *pPl)
{
    unsigned int ret_flag;

    DAT_005233a4 = 0;
    ret_flag = 0;
    switch (pPl->mRno2_) {
    case 0:
        if (pPl->mRno1_ == 0x34) {
            if (pPl->mRno3_ < 2)
                pPl->com_damage_init(27, pPl->mRno3_, 0, 6, 0);
            else
                pPl->com_damage_init(27, pPl->mRno3_, 0, 0, 0);
        } else {
            pPl->com_damage_init(28, pPl->mRno3_, 0, 6, 0);
        }
        pPl->m240 = 0;
        pPl->mRno2_++;
    case 1:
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
