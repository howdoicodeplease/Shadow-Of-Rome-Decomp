// em2e_battle_mode_ck  0x3792b0  (332 B)  from em2e.cpp
// Same-file build (tu_build_function.py): retail keeps pEm in a0 and pFree
// in v0 across the em2e_set_action calls because the callee is static and
// leaves them alone. A one-function build spills both to saved registers.

class classTARGET {
public:
    char pad0[2];
    unsigned char m2;
};

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad1[0x4cd - 0x18];
    signed char m4cd;
    char pad2[0x520 - 0x4ce];
    classTARGET *m520;
    char pad3[0x738 - 0x524];
    unsigned char m738;
    unsigned char m739;
    char pad4[0x9a0 - 0x73a];
    char m9a0[0x60];
};

static void em2e_set_action(classEMNPC_EX *p, unsigned char action)
{
    char *q = p->m9a0;
    if (action == 39) {
        action = 39;
    }
    if (*(unsigned char *)(q + 0x28) != 1) {
        *(unsigned char *)(q + 0x29) = action;
    }
    else {
        *(unsigned char *)(q + 0x29) = p->m16;
    }
    *(unsigned char *)(q + 0x28) = 1;
    if (p->m4cd < 0) {
        p->m4cd = 1;
    }
    *(unsigned char *)(q + 0x3a) = 0;
    *(unsigned char *)(q + 0x2a) = 0;
    *(unsigned char *)(q + 0x2b) = 0;
    p->m16 = action;
    p->m17 = 0;
    p->m739 = 0;
}

unsigned char em2e_battle_mode_ck(classEMNPC_EX *pEm)
{
    unsigned char *pFree = (unsigned char *)pEm->m9a0;
    unsigned char check_mode = 0;
    if (pEm->m16 == 42) {
        return 0;
    }
    if (pEm->m520 == 0) {
        check_mode = 1;
    }
    else if (pEm->m520->m2 != 218) {
        check_mode = 1;
    }
    if (check_mode) {
        if (pEm->m738 == 1 || pEm->m738 == 3) {
            if (pFree[0x4c] == 0) {
                em2e_set_action(pEm, 0);
                *(int *)&pEm->m738 = 0x102;
                ((signed char *)pFree)[0x4d] = -1;
                ((signed char *)pFree)[0x2d] = -1;
            }
            else {
                em2e_set_action(pEm, 7);
                *(int *)&pEm->m738 = 0x104;
            }
            *(short *)(pFree + 0x18) = 600;
            *(short *)(pFree + 0x1a) = 60;
            return 1;
        }
    }
    else if (pEm->m738 == 2 || pEm->m738 == 4) {
        if (pFree[0x4c] == 0) {
            em2e_set_action(pEm, 0);
            *(int *)&pEm->m738 = 0x101;
            *(short *)(pFree + 0x1a) = 120;
            ((signed char *)pFree)[0x4d] = -1;
            ((signed char *)pFree)[0x2d] = -1;
        }
        else {
            em2e_set_action(pEm, 7);
            *(int *)&pEm->m738 = 0x103;
        }
        return 1;
    }
    return 0;
}
