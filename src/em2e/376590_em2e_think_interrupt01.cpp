// Recovered from em2e.cpp: em2e_think_interrupt01 at 0x376590, 548 bytes.

#ifndef RECOVERED_EM2E_THINK_INTERRUPT01_CPP
#define RECOVERED_EM2E_THINK_INTERRUPT01_CPP

class classCHARACTER {
public:
    char pad0[2];
    unsigned char m2;
    char pad1[0x397 - 3];
    signed char m397;
};
class classEMNPC_CORE {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x4c8 - 0x17];
    unsigned char m4c8;
    char pad2[0x514 - 0x4c9];
    int m514;
    char pad3[0x520 - 0x518];
    classCHARACTER *m520;
    char pad4[0x738 - 0x524];
    union {
        int m738;
        struct { unsigned char a, b, c, d; } m738b;
    };
    char pad5[0x9a0 - 0x73c];
    classCHARACTER *em_useful_weapon_search(float range, int type);
};
struct EM2E_WORK {
    char pad0[0x10];
    classCHARACTER *m10;
    char pad1[0x18 - 0x14];
    unsigned short m18;
    char pad2[0x1c - 0x1a];
    unsigned short m1c;
    char pad3[0x24 - 0x1e];
    unsigned char m24;
    char pad4[0x28 - 0x25];
    unsigned char m28;
    char pad5[0x2f - 0x29];
    unsigned char m2f;
    char pad6[0x31 - 0x30];
    unsigned char m31;
    char pad7[0x4c - 0x32];
    unsigned char m4c;
};
class classEMNPC_EX : public classEMNPC_CORE {
public:
    EM2E_WORK mWork;
};

void em2e_set_action(classEMNPC_EX *pEm, unsigned char act);
int em2e_guard_ck(classEMNPC_EX *pEm);

static inline bool em2e_attack_ck(classEMNPC_EX *pEm)
{
    EM2E_WORK *pWork = &pEm->mWork;
    if ((pWork->m31 & 1) || pEm->m738b.b) {
        if (pEm->m514) {
            if (pWork->m24 == 1) {
                if (pWork->m2f & 2) {
                    em2e_set_action(pEm, 6);
                    return 1;
                }
            } else if (pWork->m24 == 2) {
                if (pWork->m2f & 0x20) {
                    em2e_set_action(pEm, 6);
                    return 1;
                }
            }
        }
    }
    return 0;
}

unsigned char em2e_think_interrupt01(classEMNPC_EX *pEm)
{
    EM2E_WORK *pWork = &pEm->mWork;
    classCHARACTER *pWep;

    if (pWork->m18) pWork->m18--;
    if (pWork->m28 != 1) return 0;
    if (pEm->m16 == 48) return 0;
    if (pWork->m4c) {
        if (pEm->m738b.b == 0 && pEm->m16 == 53) return 0;
        pEm->m738 = 260;
        pEm->m4c8 = 0;
        return 1;
    }
    if (pEm->m520 && pEm->m520->m2 == 218) {
        pEm->m738 = 257;
        return 1;
    }
    if (em2e_attack_ck(pEm)) return 1;
    if (em2e_guard_ck(pEm)) return 1;
    if (pEm->m16 == 49 && pWork->m1c % 5 == 0) {
        pWep = pEm->em_useful_weapon_search(2000.0f, 17);
        if (pWep && pWep->m2 == 218 && pWep->m397 == 0) {
            pWork->m10 = pWep;
            pWork->m18 = 1800;
            em2e_set_action(pEm, 48);
            return 1;
        }
    }
    return 0;
}

#endif
