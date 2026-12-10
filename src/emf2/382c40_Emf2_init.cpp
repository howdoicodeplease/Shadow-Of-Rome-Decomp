class classEMNPC_CORE;
class classEMNPC_EX;

void Human_init(classEMNPC_EX* p);
void Human_init_last(classEMNPC_EX* p);
void emf2_move(classEMNPC_CORE* p);
void emf2_damage(classEMNPC_EX* p);
void emf2_damage_set(classEMNPC_EX* p, int value);
void emf2_die(classEMNPC_EX* p);
void emf2_last_func(classEMNPC_CORE* p);
void Hp_bar_init(unsigned char value);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x448];
    unsigned long long m448;
    unsigned char pad1[0x67c - 0x450];
    signed char m67c;
    unsigned char pad2[0x698 - 0x67d];
    void (*m698)(classEMNPC_CORE*);
    void (*m69c)(classEMNPC_EX*);
    void (*m6a0)(classEMNPC_EX*);
    unsigned char pad3[0x6b8 - 0x6a4];
    void (*m6b8)(classEMNPC_CORE*);
    unsigned char pad4[0x6c8 - 0x6bc];
    void (*m6c8)(classEMNPC_EX*, int);
    unsigned char pad5[0x710 - 0x6cc];
    int m710;
    unsigned char pad6[0x75e - 0x714];
    signed char m75e;
};

void Emf2_init(classEMNPC_CORE* pEm)
{
    Human_init((classEMNPC_EX*)pEm);
    pEm->m698 = emf2_move;
    pEm->m69c = emf2_damage;
    pEm->m6c8 = emf2_damage_set;
    pEm->m6a0 = emf2_die;
    pEm->m6b8 = emf2_last_func;
    pEm->m710 &= 0xfff7ffff;
    pEm->m448 |= 0x77000000000ULL;
    pEm->m67c = 1;
    pEm->m75e = -1;
    Human_init_last((classEMNPC_EX*)pEm);
    Hp_bar_init(1);
}
