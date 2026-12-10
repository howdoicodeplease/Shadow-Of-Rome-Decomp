class classEMNPC_CORE;
class classEMNPC_EX;
class classEM_CONTROLLER;
class classEM_CTRLCODE {
public:
    void preset_func_entry(void* func);
};

void Em01_init(classEMNPC_CORE* p);
void em04_emc_preset_func(classEM_CTRLCODE*, int, int, int, int, int);
void em04_action_ex_entrypoint(classEMNPC_EX*, classEM_CONTROLLER*, int);
void Human_action_ex_func_entry(classEMNPC_EX* p, void* func);
void Em04_pushed_check(classEMNPC_EX* p);

class classEMNPC_CORE {
public:
    unsigned char pad0[2];
    unsigned char m2;
    unsigned char pad1[0x6d8 - 0x3];
    void (*m6d8)(classEMNPC_EX*);
    unsigned char pad2[0x710 - 0x6dc];
    int m710;
    unsigned char pad3[0xa00 - 0x714];
    classEM_CTRLCODE* mpCtrlCode;
};

void Em04_init(classEMNPC_CORE* pEm)
{
    Em01_init(pEm);
    pEm->mpCtrlCode->preset_func_entry((void*)em04_emc_preset_func);
    Human_action_ex_func_entry((classEMNPC_EX*)pEm, (void*)em04_action_ex_entrypoint);
    pEm->m6d8 = Em04_pushed_check;
    if (*(unsigned char*)((char*)pEm + 2) == 58) {
        pEm->m710 &= 0xffefffff;
    }
}
