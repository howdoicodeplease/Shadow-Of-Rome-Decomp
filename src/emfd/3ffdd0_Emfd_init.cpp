class classEMNPC_CORE;
class classEMNPC_EX;

void Em4c_init(classEMNPC_CORE* p);
void emfd_damage(classEMNPC_EX* p);
void emfd_damage_set(classEMNPC_EX* p, int value);
void emfd_die(classEMNPC_EX* p);
void se_call(unsigned int a, unsigned int b, float* c, unsigned int d,
             signed char e, unsigned char f);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x69c];
    void (*m69c)(classEMNPC_EX*);
    void (*m6a0)(classEMNPC_EX*);
    unsigned char pad1[0x6c8 - 0x6a4];
    void (*m6c8)(classEMNPC_EX*, int);
    unsigned char pad2[0x714 - 0x6cc];
    int m714;
    unsigned char pad3[0xa00 - 0x718];
    char* m_a00;
};

void Emfd_init(classEMNPC_CORE* pEm)
{
    Em4c_init(pEm);
    pEm->m69c = emfd_damage;
    pEm->m6c8 = emfd_damage_set;
    pEm->m6a0 = emfd_die;
    pEm->m714 |= 0x20;
    if (pEm->m_a00 != 0) {
        *(short*)((char*)pEm->m_a00 + 0x666) = 40;
    }
    se_call(0x204c090a, (unsigned int)pEm, (float*)((char*)pEm + 0x90),
            0, 0, 0);
}
