// Recovered from pl03.cpp: pl03_attack_normal_r at 0x2ad000, 320 bytes.
// pl03_attack_normal_r: Pl_lockon_ck inline (bit set gives 0), packed rno word

#ifndef RECOVERED_PL03_ATTACK_NORMAL_R_CPP
#define RECOVERED_PL03_ATTACK_NORMAL_R_CPP

// pl03_attack_normal_r (0x2ad000): pl03's right-hand normal attack. It
// starts the attack for the held weapon kind, and when the attack ends it
// goes back to the lock-on stance (if locked on) or to waiting.

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;                  // +0x02
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;           // +0x20
    unsigned char _pad_28[0x514 - 0x28];
    void *mpLockon;                     // +0x514
    unsigned char _pad_518[0x51c - 0x518];
    classWEAPON *mpWeapon[2];           // +0x51c
    unsigned char _pad_524[0x622 - 0x524];
    short mAttack_dir;                  // +0x622
    unsigned char _pad_624[0x6c5 - 0x624];
    unsigned char mAttack_rno1;         // +0x6c5
    unsigned char _pad_6c6[0x6cc - 0x6c6];
    unsigned int mAttack_ctrl_flag;     // +0x6cc
};

extern "C" void com_attack_init(classPLAYER *, int, int, int);
extern "C" int com_attack_move(classPLAYER *);

static inline int Pl_lockon_ck(classPLAYER *pPl)
{
    if (pPl->mCondition & 0x20000000000000) {
        return 0;
    }
    if (pPl->mpLockon) {
        return 1;
    }
    return 0;
}

unsigned int pl03_attack_normal_r(classPLAYER *pPl)
{
    if (pPl->mAttack_rno1 == 0) {
        switch (pPl->mpWeapon[0]->mId) {
        case 18:
        case 225:
            com_attack_init(pPl, 28, 0, pPl->mAttack_dir);
            break;
        case 20:
            com_attack_init(pPl, 28, 1, pPl->mAttack_dir);
            break;
        default:
            com_attack_init(pPl, 27, 0, pPl->mAttack_dir);
            break;
        }
        pPl->mAttack_rno1++;
    }
    if (com_attack_move(pPl)) {
        if (Pl_lockon_ck(pPl)) {
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x3001900;
        } else {
            *(unsigned int *)&pPl->mRno0 = pPl->mRno0;
        }
        pPl->mAttack_ctrl_flag = 0;
        return 1;
    }
    return 0;
}

#endif
