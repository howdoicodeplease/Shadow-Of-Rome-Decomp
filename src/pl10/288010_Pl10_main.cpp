#ifndef RECOVERED_PL10_MAIN_CPP
#define RECOVERED_PL10_MAIN_CPP

// Recovered from pl10.cpp: Pl10_main at 0x288010, 168 bytes.
// Three table dispatches on the player state: the move table (+0x15) only when
// the +0x16 byte is set, the check table (+0x15) always, and the attack table
// (+0x6c4) when mAttack_ctrl_flag has bits 0/1, after OR-ing bit 30 into
// mCondition.  The tables are defsym'd arrays at 0x4598a0/0x4599c0/0x459af0.

class classPLAYER;

typedef void (*PL10_FUNC)(classPLAYER *);

extern PL10_FUNC pl10_move_tbl[];
extern PL10_FUNC pl10_check_tbl[];
extern PL10_FUNC pl10_attack_tbl[];

class classPLAYER {
public:
    char pad0[0x15];
    unsigned char mRno1;
    unsigned char mRno2;
    char pad1[0x20 - 0x17];
    unsigned long mCondition;
    char pad2[0x6c4 - 0x28];
    unsigned char mAttack_rno0;
    char pad3[0x6cc - 0x6c5];
    unsigned int mAttack_ctrl_flag;
};

void Pl10_main(classPLAYER *pPl)
{
    if (pPl->mRno2 != 0)
        pl10_move_tbl[pPl->mRno1](pPl);
    pl10_check_tbl[pPl->mRno1](pPl);
    if ((pPl->mAttack_ctrl_flag & 3) != 0) {
        pPl->mCondition |= 0x40000000UL;
        pl10_attack_tbl[pPl->mAttack_rno0](pPl);
    }
}

#endif
