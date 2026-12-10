extern unsigned char g_addr_4e69e0[];
extern "C" void* retail_set_no_work_get__13classWORK_MANFiUi(void*, int, int);

class classEMNPC_EX;
void emf3_init(classEMNPC_EX* pEm)
{

  void *pvVar1;
  
  *(unsigned int *)(((char*)pEm + 0x738)) = 0x101;
  pvVar1 = retail_set_no_work_get__13classWORK_MANFiUi((void*)((void*)(void*)g_addr_4e69e0), (int)(2), (int)(1));
  if (pvVar1 != (void *)0x0) {
    *(void **)(((char*)pEm + 0x514)) = pvVar1;
  }
  return;

}
