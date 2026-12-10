class classEMNPC_CORE;
class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE {
public:
    void preset_func_entry(void* func);
};

void Human_init(classEMNPC_EX* p);
void Human_motion_set_func_entry(classEMNPC_EX* p, void* func);
void em2a_mot_set(classEMNPC_EX*, int, unsigned int, unsigned int);
void Human_each_move_func_entry(classEMNPC_EX* p, void* func);
void em2a_move(classEMNPC_EX* p);
void Human_action_ex_func_entry(classEMNPC_EX* p, void* func);
void em2a_action_ex_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void Human_attack_func_entry(classEMNPC_EX* p, void* func);
void em2a_attack_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void em2a_emc_preset_func(classEM_CTRLCODE*, int, int, int, int, int);
void em2a_damage(classEMNPC_EX* p);
void em2a_damage_set(classEMNPC_EX* p, int value);
void Human_init_last(classEMNPC_EX* p);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x69c];
    void (*m69c)(classEMNPC_EX*);
    unsigned char pad1[0x6c8 - 0x6a0];
    void (*m6c8)(classEMNPC_EX*, int);
    unsigned char pad2[0x710 - 0x6cc];
    int m710;
    unsigned char pad3[0xa00 - 0x714];
    classEM_CTRLCODE* mpCtrlCode;
    unsigned char pad4[0xa24 - 0xa04];
    int m_a24;
};

void Em2a_init(classEMNPC_CORE* pEm)
{
    Human_init((classEMNPC_EX*)pEm);
    Human_motion_set_func_entry((classEMNPC_EX*)pEm, (void*)em2a_mot_set);
    Human_each_move_func_entry((classEMNPC_EX*)pEm, (void*)em2a_move);
    Human_action_ex_func_entry((classEMNPC_EX*)pEm, (void*)em2a_action_ex_entrypoint);
    Human_attack_func_entry((classEMNPC_EX*)pEm, (void*)em2a_attack_entrypoint);
    pEm->mpCtrlCode->preset_func_entry((void*)em2a_emc_preset_func);
    pEm->m69c = em2a_damage;
    pEm->m6c8 = em2a_damage_set;
    pEm->m_a24 = 5;
    pEm->m710 |= 8;
    Human_init_last((classEMNPC_EX*)pEm);
}
