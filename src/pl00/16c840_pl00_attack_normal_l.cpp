// Recovered from pl00.cpp: pl00_attack_normal_l at 0x16c840, 848 bytes.
// group2: sibling of pl00_attack_normal_r; early break per weapon bit

// pl00_attack_normal_l at 0x16c840, 848 bytes.

#ifndef RECOVERED_PL00_ATTACK_NORMAL_L_CPP
#define RECOVERED_PL00_ATTACK_NORMAL_L_CPP

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x4e8 - 3];
    unsigned long mAttr;            // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char _pad_16[0x4cc - 0x16];
    signed char m4cc;               // +0x4cc
    unsigned char _pad_4cd[0x4e3 - 0x4cd];
    unsigned char mWep_type_r;      // +0x4e3
    unsigned char mWep_type_l;      // +0x4e4
    unsigned char _pad_4e5[0x51c - 0x4e5];
    classWEAPON *mpWeapon[2];       // +0x51c
    unsigned char _pad_524[0x6c5 - 0x524];
    unsigned char mAttack_rno1;     // +0x6c5
    unsigned char _pad_6c6[0x6cc - 0x6c6];
    unsigned int mAttack_ctrl_flag; // +0x6cc
};

extern "C" void com_attack_init(classPLAYER *, int, int, int);
extern "C" int com_attack_move(classPLAYER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);

unsigned int pl00_attack_normal_l(classPLAYER *p)
{
    classWEAPON *pWep;

    if (p->mAttack_rno1 == 0) {
        pWep = p->mpWeapon[0];
        if (pWep && (pWep->mAttr & 0x3ff) == 3) {
            switch (p->mWep_type_r) {
            case 2:
                switch (pWep->mId) {
                case 3:
                case 214:
                case 176:
                    com_attack_init(p, 7, 0, 0);
                    break;
                default:
                    com_attack_init(p, 9, 0, 0);
                    break;
                }
                break;
            case 3:
                com_attack_init(p, 13, 0, 0);
                break;
            case 11:
                com_attack_init(p, 11, 0, 0);
                break;
            default:
                com_attack_init(p, 1, 0, 0);
                break;
            }
        } else {
            switch (p->mWep_type_l) {
            case 4:
                com_attack_init(p, 17, 0, 0);
                break;
            case 6:
                com_attack_init(p, 18, 0, 0);
                break;
            case 7:
                com_attack_init(p, 16, 0, 0);
                break;
            case 9:
                com_attack_init(p, 19, 0, 0);
                break;
            case 12:
                com_attack_init(p, 20, 0, 0);
                break;
            default:
                pWep = p->mpWeapon[1];
                if (pWep) {
                    if (pWep->mAttr & 0x80000000000000) {
                        com_attack_init(p, 34, 0, 0);
                        break;
                    }
                    if (pWep->mAttr & 0x100000000000000) {
                        com_attack_init(p, 35, 0, 0);
                        break;
                    }
                }
                com_attack_init(p, 1, 0, 0);
                break;
            }
        }
        p->mAttack_rno1++;
    }
    if (com_attack_move(p)) {
        switch (p->mWep_type_l) {
        case 9:
            if (p->m4cc > 0) {
                if (p->mRno1 != 43)
                    Pl_wait_param_set(p, 0);
            } else {
                *(unsigned int *)&p->mRno0 = p->mRno0 + 0x4002800;
            }
            break;
        case 12:
            if (p->mRno1 != 43)
                Pl_wait_param_set(p, 0);
            break;
        default:
            Pl_wait_param_set(p, 0);
            break;
        }
        p->mAttack_ctrl_flag = 0;
        return 1;
    }
    return 0;
}

#endif
