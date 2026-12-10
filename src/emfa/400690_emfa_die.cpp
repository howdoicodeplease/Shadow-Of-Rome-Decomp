extern "C" void retail_kill_set__14classENEMY_MANFP15classEMNPC_CORE(void*, void*);
extern unsigned char DAT_004e7ce0;

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char state;
};

void emfa_die(classEMNPC_EX* pEm)
{
    *(unsigned long *)(((char*)pEm + 0x30)) = *(unsigned long *)(((char*)pEm + 0x30)) | 0x400000000;
    switch (pEm->state) {
    case 0:
        retail_kill_set__14classENEMY_MANFP15classEMNPC_CORE((void*)(&DAT_004e7ce0), (void*)(pEm));
        break;
    }
    return;
}
