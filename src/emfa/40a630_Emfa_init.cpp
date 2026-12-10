class classEMNPC_CORE;
class classEMNPC_EX;

void Human_init(classEMNPC_EX* p);
void Human_init_last(classEMNPC_EX* p);
void emfa_move(classEMNPC_EX* p);
void emfa_damage(classEMNPC_EX* p);
void emfa_damage_set(classEMNPC_EX* p, int value);
void emfa_die(classEMNPC_EX* p);
void Hp_bar_init(unsigned char value);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x448];
    unsigned long long m448;
    unsigned char pad1[0x67c - 0x450];
    signed char m67c;
    unsigned char pad2[0x698 - 0x67d];
    void (*m698)(classEMNPC_EX*);
    void (*m69c)(classEMNPC_EX*);
    void (*m6a0)(classEMNPC_EX*);
    unsigned char pad3[0x6c8 - 0x6a4];
    void (*m6c8)(classEMNPC_EX*, int);
    unsigned char pad4[0x710 - 0x6cc];
    int m710;
    unsigned char pad5[0x75e - 0x714];
    signed char m75e;
    unsigned char pad6[0x9b8 - 0x75f];
    int m9b8;
    unsigned char pad7[0xa24 - 0x9bc];
    int m_a24;
};

void Emfa_init(classEMNPC_CORE* pEm)
{
    Human_init((classEMNPC_EX*)pEm);
    pEm->m698 = emfa_move;
    pEm->m69c = emfa_damage;
    pEm->m6c8 = emfa_damage_set;
    pEm->m6a0 = emfa_die;
    pEm->m75e = -1;
    pEm->m_a24 = 5;
    Human_init_last((classEMNPC_EX*)pEm);
    pEm->m710 |= 0x600;
    pEm->m448 |= 0x77000000000ULL;
    pEm->m9b8 = 0;
    pEm->m67c = 1;
    Hp_bar_init(1);
}
