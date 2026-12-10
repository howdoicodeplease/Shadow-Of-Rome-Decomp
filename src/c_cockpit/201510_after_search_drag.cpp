extern "C" void* retail_get_pl_work_adr__13classWORK_MANFiPA4_f(void*, int, void*);
extern "C" void retail_com_damage_hold_param_set__14classCHARACTERFP14classCHARACTERii(void*, void*, int, int);
extern unsigned char DAT_004e69e0;
extern unsigned char DAT_004ff884;

void after_search_drag()
{
    void *pvVar1;
    void *pvVar2;

    pvVar2 = retail_get_pl_work_adr__13classWORK_MANFiPA4_f((void*)(&DAT_004e69e0), (int)(0), (void*)0);
    pvVar1 = *(void **)((char *)&DAT_004ff884 + *(signed char*)0x4ff879 * 0x10);
    if ((((pvVar2 != (void *)0x0) && (pvVar1 != (void *)0x0)) &&
        ((*(unsigned long *)(((char*)pvVar2 + 0x20)) & 0x2000000000) == 0)) &&
       ((*(unsigned long *)(((char*)pvVar1 + 0x30)) & 0x100000000) != 0)) {
        *(unsigned int *)(((char*)pvVar2 + 0x14)) = *(unsigned char *)(((char*)pvVar2 + 0x14)) + 0xb00;
        retail_com_damage_hold_param_set__14classCHARACTERFP14classCHARACTERii((void*)(pvVar2), (void*)(pvVar1), (int)(0), (int)(0));
    }
    return;
}
