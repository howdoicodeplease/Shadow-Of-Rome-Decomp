extern unsigned char g_addr_55f830[];
extern "C" int retail_demo_start__15classEMNPC_COREFv(void*);
extern "C" int retail_end_demo_check__14classCOLOSSEUMFv(void*);

class classEMNPC_EX;
void em02_move(classEMNPC_EX* pEm)
{

  int iVar1;
  
  iVar1 = retail_end_demo_check__14classCOLOSSEUMFv((void*)((void*)(void*)g_addr_55f830));
  if (iVar1 != 0) {
    retail_demo_start__15classEMNPC_COREFv((void*)(pEm));
  }
  return;

}
