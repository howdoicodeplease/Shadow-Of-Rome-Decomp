class classEMNPC_CORE;
class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE {
public:
    void preset_func_entry(void* func);
};
class IFace {
public:
    virtual void v0();
    virtual void v1();
    virtual void target(int, unsigned int);
};

class classLOCKON {
public:
    void* get_hit_work_adr(int idx);
};

void Human_init(classEMNPC_EX* p);
void Human_motion_set_func_entry(classEMNPC_EX* p, void* func);
void em2b_mot_set(classEMNPC_EX*, int, unsigned int, unsigned int);
void Human_each_move_func_entry(classEMNPC_EX* p, void* func);
void em2b_move(classEMNPC_EX* p);
void Human_action_ex_func_entry(classEMNPC_EX* p, void* func);
void em2b_action_ex_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void Human_attack_func_entry(classEMNPC_EX* p, void* func);
void em2b_attack_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void em2b_emc_preset_func(classEM_CTRLCODE*, int, int, int, int, int);
void em2b_damage(classEMNPC_EX* p);
void em2b_damage_set(classEMNPC_EX* p, int value);
void Human_init_last(classEMNPC_EX* p);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x21c];
    void* mpVtblObj;
    unsigned char pad1[0x43c - 0x220];
    unsigned char mLockOn[4];
    unsigned char pad2[0x69c - 0x440];
    void (*m69c)(classEMNPC_EX*);
    unsigned char pad3[0x6c8 - 0x6a0];
    void (*m6c8)(classEMNPC_EX*, int);
    unsigned char pad4[0xa00 - 0x6cc];
    classEM_CTRLCODE* mpCtrlCode;
};

void Em2b_init(classEMNPC_CORE* pEm)
{
    Human_init((classEMNPC_EX*)pEm);
    Human_motion_set_func_entry((classEMNPC_EX*)pEm, (void*)em2b_mot_set);
    Human_each_move_func_entry((classEMNPC_EX*)pEm, (void*)em2b_move);
    Human_action_ex_func_entry((classEMNPC_EX*)pEm, (void*)em2b_action_ex_entrypoint);
    Human_attack_func_entry((classEMNPC_EX*)pEm, (void*)em2b_attack_entrypoint);
    pEm->mpCtrlCode->preset_func_entry((void*)em2b_emc_preset_func);
    pEm->m69c = em2b_damage;
    pEm->m6c8 = em2b_damage_set;
    Human_init_last((classEMNPC_EX*)pEm);
    void* obj = *(void**)((char*)pEm + 0x21c);
    ((IFace*)obj)->target(9, 0x40);
    void* hit = ((classLOCKON*)((char*)pEm + 0x43c))->get_hit_work_adr(0);
    if (hit != 0) {
        *(float*)((char*)hit + 0x30) = 300.0f;
    }
}
