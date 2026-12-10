extern unsigned char g_addr_4e69e0[];
extern unsigned int DAT_004b1f58 __attribute__((section(".sdata")));
extern "C" void* retail_get_pl_work_adr__13classWORK_MANFiPA4_f(void*, int, void*);

class classEMNPC_CORE;
void emf6_last_func(classEMNPC_CORE* pEm)
{
    retail_get_pl_work_adr__13classWORK_MANFiPA4_f((void*)((void*)(void*)g_addr_4e69e0), (int)(0), (void*)0);
    DAT_004b1f58 = (unsigned int)((char*)pEm + 0x9a0);
    *(short *)(((char*)pEm + 0x382)) = *(short *)(((char*)pEm + 0x380));
    return;
}
