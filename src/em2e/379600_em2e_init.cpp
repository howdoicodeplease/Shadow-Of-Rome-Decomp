extern unsigned char g_addr_4e69e0[];
extern "C" void* retail_set_no_work_get__13classWORK_MANFiUi(void*, int, int);
extern "C" void* retail_weapon_equip__14classCHARACTERFiiiiPA4_fi(void*, int, int, int, int, void*, int);

class classEMNPC_EX;
void em2e_init(classEMNPC_EX* pEm)
{

  void *pvVar1;
  
  *(unsigned int *)(((char*)pEm + 0x738)) = 0x101;
  retail_weapon_equip__14classCHARACTERFiiiiPA4_fi((void*)(pEm), (int)(0xda), (int)(0), (int)(0), (int)(1), (void*)0, (int)(-1));
  pvVar1 = retail_set_no_work_get__13classWORK_MANFiUi((void*)((void*)(void*)g_addr_4e69e0), (int)(2), (int)(0));
  *(void **)(((char*)pEm + 0x9e8)) = pvVar1;
  return;

}
