class classEMNPC_CORE;
class classEMNPC_EX;
class classEM_CONTROLLER;

void Em01_init(classEMNPC_CORE* p);
void em34_mot_set(classEMNPC_EX*, int, unsigned int, unsigned int);
void em34_action_ex_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void Human_motion_set_func_entry(classEMNPC_EX* p, void* func);
void Human_action_ex_func_entry(classEMNPC_EX* p, void* func);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x710];
    int m710;
    int m714;
};

void Em34_init(classEMNPC_CORE* pEm)
{
    Em01_init(pEm);
    Human_motion_set_func_entry((classEMNPC_EX*)pEm, (void*)em34_mot_set);
    Human_action_ex_func_entry((classEMNPC_EX*)pEm, (void*)em34_action_ex_entrypoint);
    pEm->m710 &= 0xfff7ffff;
    pEm->m714 |= 8;
}
