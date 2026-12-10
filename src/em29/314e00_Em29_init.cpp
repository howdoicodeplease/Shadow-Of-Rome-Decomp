class classEMNPC_CORE;
class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE {
public:
    void preset_func_entry(void* func);
};

void Human_init(classEMNPC_EX* p);
void Human_motion_set_func_entry(classEMNPC_EX* p, void* func);
void em29_mot_set(classEMNPC_EX*, int, unsigned int, unsigned int);
void Human_each_move_func_entry(classEMNPC_EX* p, void* func);
void em29_move(classEMNPC_EX* p);
void Human_action_ex_func_entry(classEMNPC_EX* p, void* func);
void em29_action_ex_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void Human_attack_func_entry(classEMNPC_EX* p, void* func);
void em29_attack_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void em29_emc_preset_func(classEM_CTRLCODE*, int, int, int, int, int);
void em29_damage(classEMNPC_EX* p);
void em29_damage_set(classEMNPC_EX* p, int value);
void Human_init_last(classEMNPC_EX* p);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x69c];
    void (*m69c)(classEMNPC_EX*);
    unsigned char pad1[0x6c8 - 0x6a0];
    void (*m6c8)(classEMNPC_EX*, int);
    unsigned char pad2[0xa00 - 0x6cc];
    classEM_CTRLCODE* mpCtrlCode;
};

void Em29_init(classEMNPC_CORE* pEm)
{
    Human_init((classEMNPC_EX*)pEm);
    Human_motion_set_func_entry((classEMNPC_EX*)pEm, (void*)em29_mot_set);
    Human_each_move_func_entry((classEMNPC_EX*)pEm, (void*)em29_move);
    Human_action_ex_func_entry((classEMNPC_EX*)pEm, (void*)em29_action_ex_entrypoint);
    Human_attack_func_entry((classEMNPC_EX*)pEm, (void*)em29_attack_entrypoint);
    pEm->mpCtrlCode->preset_func_entry((void*)em29_emc_preset_func);
    pEm->m69c = em29_damage;
    pEm->m6c8 = em29_damage_set;
    Human_init_last((classEMNPC_EX*)pEm);
}
