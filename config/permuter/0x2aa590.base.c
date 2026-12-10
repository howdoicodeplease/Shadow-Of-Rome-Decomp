extern unsigned char g_addr_4e69e0[];
extern void* retail_malloc__13classWORK_MANFUiUiUiUi(void*, int, int, int, int);

int ev_work_pull_id(void *this);

int ev_work_pull_id(void *this)
{
    unsigned int* self = (unsigned int*)this;

    unsigned char bVar1;
    unsigned char uVar2;
    unsigned char uVar3;
    unsigned char *pbVar4;
    unsigned char *puVar5;
    void *pvVar6;
    
    *(int *)(((char*)self + 0x2b0)) = *(int *)(((char*)self + 0x2b0)) + 1;
    pbVar4 = *(unsigned char **)(((char*)self + 0x2b0));
    *(unsigned char **)(((char*)self + 0x2b0)) = pbVar4 + 1;
    bVar1 = *pbVar4;
    puVar5 = *(unsigned char **)(((char*)self + 0x2b0));
    *(unsigned char **)(((char*)self + 0x2b0)) = puVar5 + 1;
    uVar2 = *puVar5;
    puVar5 = *(unsigned char **)(((char*)self + 0x2b0));
    *(unsigned char **)(((char*)self + 0x2b0)) = puVar5 + 1;
    uVar3 = *puVar5;
    *(int *)(((char*)self + 0x2b0)) = *(int *)(((char*)self + 0x2b0)) + 1;
    *(unsigned int *)(((char*)self + 0x2b8)) = 0;
    if (((*(unsigned int *)(((char*)self + 0x284)) & 0x802) == 0) &&
       (*(int *)((int)self + (unsigned int)bVar1 * 4 + 0x2c0) != -1)) {
        *(unsigned char *)(((char*)self + 0x2be)) = *(unsigned char *)(((char*)self + 0x2be)) + '';
        pvVar6 = retail_malloc__13classWORK_MANFUiUiUiUi((void*)((void*)(void*)g_addr_4e69e0), (int)(3), (int)(0), (int)(0), (int)(0));
        *(void **)((int)self + (unsigned int)bVar1 * 4 + 0x2c0) = pvVar6;
        *(void **)(((char*)self + 0x2b8)) = pvVar6;
        *(unsigned char *)(*(int *)(((char*)self + 0x2b8)) + 0x18) = 0;
        *(unsigned char *)(*(int *)(((char*)self + 0x2b8)) + 0x18) = 0x81;
        *(unsigned char *)(((char*)pvVar6 + 8)) = uVar2;
        *(unsigned char *)(((char*)pvVar6 + 9)) = uVar3;
    }
    return 1;
}
