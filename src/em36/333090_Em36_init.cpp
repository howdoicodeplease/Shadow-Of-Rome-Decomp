class classEMNPC_CORE;

void Em36_move(classEMNPC_CORE* pEm);
void em36_damage(classEMNPC_CORE* pEm);
void em36_damage_set(classEMNPC_CORE* pEm, int value);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x15];
    unsigned char m15;
    unsigned char m16;
    unsigned char m17;
    unsigned char pad1[0x380 - 0x18];
    short m380;
    short m382;
    unsigned char pad2[0x4cd - 0x384];
    signed char m4cd;
    unsigned char pad3[0x4d3 - 0x4ce];
    signed char m4d3;
    unsigned char pad4[0x698 - 0x4d4];
    void (*m698)(classEMNPC_CORE*);
    void (*m69c)(classEMNPC_CORE*);
    unsigned char pad5[0x6c8 - 0x6a0];
    void (*m6c8)(classEMNPC_CORE*, int);
    unsigned char pad6[0x710 - 0x6cc];
    int m710;
};

void Em36_init(classEMNPC_CORE* pEm)
{
    pEm->m698 = Em36_move;
    pEm->m69c = em36_damage;
    pEm->m6c8 = em36_damage_set;
    pEm->m710 |= 1;
    pEm->m4cd = -1;
    pEm->m380 = -1;
    pEm->m382 = -1;
    pEm->m4d3 = 0;
    pEm->m15 = 1;
    pEm->m16 = 0;
    pEm->m17 = 0;
}
