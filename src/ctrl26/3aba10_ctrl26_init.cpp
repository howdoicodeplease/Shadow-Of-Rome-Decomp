extern unsigned char g_addr_4e69e0[];
extern "C" void* retail_list_search__13classWORK_MANFUcUcUcP13WORK_MAN_LIST(void*, int, int, int, void*);
extern "C" void* retail_get_pl_work_adr__13classWORK_MANFiPA4_f(void*, int, void*);

class classCTRL;
void ctrl26_init(classCTRL* pCtrl)
{

  unsigned int *puVar1;
  void *pvVar2;
  
  puVar1 = *(unsigned int **)((char*)pCtrl + 0x3a4);
  *(unsigned char *)((char*)pCtrl + 0x14) = 1;
  *(unsigned char *)((char*)pCtrl + 0x15) = 0;
  *(unsigned char *)((char*)pCtrl + 0x16) = 0;
  *(unsigned char *)((char*)pCtrl + 0x17) = 0;
  puVar1[1] = 0;
  *puVar1 = 0;
  puVar1[3] = 0;
  puVar1[2] = 0;
  pvVar2 = retail_get_pl_work_adr__13classWORK_MANFiPA4_f((void*)((void*)(void*)g_addr_4e69e0), (int)(0), (void*)0);
  *puVar1 = (unsigned int)(pvVar2);
  pvVar2 = retail_list_search__13classWORK_MANFUcUcUcP13WORK_MAN_LIST((void*)((void*)(void*)g_addr_4e69e0), (int)(2), (int)(0xf6), (int)(0), (void*)0);
  if (pvVar2 != (void *)0x0) {
    puVar1[1] = *(unsigned int *)(((char*)pvVar2 + 4));
  }
  pvVar2 = retail_list_search__13classWORK_MANFUcUcUcP13WORK_MAN_LIST((void*)((void*)(void*)g_addr_4e69e0), (int)(2), (int)(0x31), (int)(0), (void*)0);
  if (pvVar2 != (void *)0x0) {
    puVar1[2] = *(unsigned int *)(((char*)pvVar2 + 4));
  }
  pvVar2 = retail_list_search__13classWORK_MANFUcUcUcP13WORK_MAN_LIST((void*)((void*)(void*)g_addr_4e69e0), (int)(2), (int)(0x32), (int)(0), (void*)0);
  if (pvVar2 != (void *)0x0) {
    puVar1[3] = *(unsigned int *)(((char*)pvVar2 + 4));
  }
  return;

}
