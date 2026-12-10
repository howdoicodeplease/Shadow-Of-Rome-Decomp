class classEMNPC_CORE;
class classEMNPC_EX;

void Npc01_init(classEMNPC_CORE* p);
void em27_move(classEMNPC_EX* p);
void Human_each_move_func_entry(classEMNPC_EX* p, void* func);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x710];
    int m710;
    int m714;
};

void Em27_init(classEMNPC_CORE* pEm)
{
    Npc01_init(pEm);
    pEm->m714 |= 0x80;
    Human_each_move_func_entry((classEMNPC_EX*)pEm, (void*)em27_move);
    pEm->m710 &= 0xfdffffff;
}
