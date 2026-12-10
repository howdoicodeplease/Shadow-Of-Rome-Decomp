extern "C" void retail_se_call__FUiUiPfUiScUc(int, int, void*, int, int, int);
extern "C" void retail_damage_quit__15classEMNPC_COREFi(void*, int);

class classEMNPC_CORE;
void em0f_damage(classEMNPC_CORE* pEm)
{

  retail_se_call__FUiUiPfUiScUc((int)(0x50f090d), (int)((unsigned int)pEm), (void*)((void *)(((char*)pEm + 0x90))), (int)(0), (int)(0), (int)(0));
  retail_damage_quit__15classEMNPC_COREFi((void*)(pEm), (int)(1));
  return;

}
