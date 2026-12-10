// Recovered from em07.cpp: em07_damage_set at 0x2e91a0, 224 bytes.
// exact; em2b_damage_set sibling

#ifndef RECOVERED_EM07_DAMAGE_SET_CPP
#define RECOVERED_EM07_DAMAGE_SET_CPP

// em07_damage_set (0x2e91a0): em2b_damage_set sibling; the case chain runs
// in reverse source order.

class classEMNPC_EX {
public:
    char pad0[0x4cd];
    unsigned char m4cd;
    char pad4ce[0x71e - 0x4ce];
    unsigned char m71e;
    char pad71f[0x738 - 0x71f];
    unsigned char mEmnpc_rno0;
};

void Human_damage_set_prepare(classEMNPC_EX *);

int em07_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    Human_damage_set_prepare(pEm);
    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
        pEm->m4cd = 6;
        *(unsigned int *)&pEm->mEmnpc_rno0 = 0;
        break;
    case 5:
        break;
    case 15:
        pEm->m71e = 3;
        break;
    case 16:
        break;
    case 8:
        *(unsigned int *)&pEm->mEmnpc_rno0 = 1;
        break;
    case 9:
        break;
    case 6:
    case 7:
        *(unsigned int *)&pEm->mEmnpc_rno0 = 2;
        break;
    case 128:
        break;
    }
    return 1;
}

#endif
