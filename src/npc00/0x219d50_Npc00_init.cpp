extern "C" void ext_002565b0(void*);
extern "C" void ext_0024fac0(void*, void*);
extern "C" void FUN_00219ce0();
extern "C" void FUN_00219a10();

class classEMNPC_CORE;
void Npc00_init(classEMNPC_CORE* p)
{
    ext_002565b0((void*)(p));
    *(void **)(((char*)p + 0x698)) = (void*)(FUN_00219ce0);
    ext_0024fac0((void*)(p), (void*)(FUN_00219a10));
    *(unsigned char *)(((char*)p + 0x15)) = 1;
    *(unsigned char *)(((char*)p + 0x16)) = 0;
    *(unsigned char *)(((char*)p + 0x17)) = 0;
    return;
}
