class classEM_CTRLCODE;
class classEMNPC_CORE;

void Em01_init(classEMNPC_CORE* pEm);
void em21_emc_preset_func(classEM_CTRLCODE*, int, int, int, int, int);

class classEM_CTRLCODE {
public:
    void preset_func_entry(void* func);
};

class classEMNPC_CORE {
public:
    unsigned char pad0[0x75e];
    signed char m75e;
    unsigned char pad1[0xa00 - 0x75f];
    classEM_CTRLCODE* mpCtrlCode;
};

void Em21_init(classEMNPC_CORE* pEm)
{
    Em01_init(pEm);
    classEM_CTRLCODE* pCode = *(classEM_CTRLCODE**)((char*)pEm + 0xa00);
    pCode->preset_func_entry((void*)em21_emc_preset_func);
    *(signed char*)((char*)pEm + 0x75e) = -1;
}
