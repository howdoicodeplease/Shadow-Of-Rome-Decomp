class classEMNPC_CORE;
class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE {
public:
    void preset_func_entry(void* func);
};

void Em01_init(classEMNPC_CORE* p);
void em05_emc_preset_func(classEM_CTRLCODE*, int, int, int, int, int);
void em05_action_ex_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void Human_action_ex_func_entry(classEMNPC_EX* p, void* func);
void Em05_die_052(classEMNPC_EX* p);

class classEMNPC_CORE {
public:
    unsigned char pad0[0x10];
    unsigned char m10;
    unsigned char pad1[0x6a0 - 0x11];
    void (*m6a0)(classEMNPC_EX*);
    unsigned char pad2[0xa00 - 0x6a4];
    classEM_CTRLCODE* mpCtrlCode;
};

void Em05_init(classEMNPC_CORE* pEm)
{
    Em01_init(pEm);
    pEm->mpCtrlCode->preset_func_entry((void*)em05_emc_preset_func);
    Human_action_ex_func_entry((classEMNPC_EX*)pEm, (void*)em05_action_ex_entrypoint);
    if (*(unsigned char*)((char*)pEm + 0x10) == 0xe0) {
        pEm->m6a0 = Em05_die_052;
    }
}
