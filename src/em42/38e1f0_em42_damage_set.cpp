// Recovered from em42.cpp: em42_damage_set at 0x38e1f0, 716 bytes.
// group2 clean C: sparse switch, cases in declaration order, RNO_SET word store

// em42_damage_set at 0x38e1f0, 716 bytes.

#ifndef RECOVERED_EM42_DAMAGE_SET_CPP
#define RECOVERED_EM42_DAMAGE_SET_CPP

struct EM42_SHARE {
    unsigned char _pad_0[0x27];
    unsigned char m27;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1164];
    signed char mHold_damage_flag; // +0x48c
    unsigned char _pad_48d[683];
    unsigned char mEmnpc_rno0; // +0x738
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    unsigned char _pad_73c[612];
    unsigned char mEmnpc_free[1]; // +0x9a0
};

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mEmnpc_rno0 = (v))

extern EM42_SHARE *DAT_004b1f0c __attribute__((section(".sdata")));

extern "C" void Human_damage_set_prepare(classEMNPC_EX *);

int em42_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    DAT_004b1f0c = (EM42_SHARE *)pEm->mEmnpc_free;
    switch (dmg_id) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 3:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 259);
            return 1;
        }
        break;
    case 4:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 259);
            return 1;
        }
        break;
    case 5:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 15:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 259);
            return 1;
        }
        break;
    case 16:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 18:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 19:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 20:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 8:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 9:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 6:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 7:
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 10:
        break;
    case 11:
        break;
    case 12:
        break;
    case 13:
        pEm->mHold_damage_flag = 0;
        if (DAT_004b1f0c->m27) {
            RNO_SET(pEm, 3);
            return 1;
        }
        break;
    case 32:
        RNO_SET(pEm, 1);
        break;
    case 128:
        break;
    }
    Human_damage_set_prepare(pEm);
    return 0;
}

#endif
