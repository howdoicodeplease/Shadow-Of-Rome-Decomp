extern "C" int retail_emc_main_exec_core__16classEM_CTRLCODEFi(void*, int);
extern "C" void retail_after__18classEM_CONTROLLERFv(void*);
extern "C" void retail_prepare__18classEM_CONTROLLERFv(void*);
extern "C" void retail_Human_task__FP13classEMNPC_EX(void*);

class classEMNPC_EX;
void Npc00_move(classEMNPC_EX* pNpc)
{

  void *pvVar1;
  
  pvVar1 = *(void **)(((char*)pNpc + 0xa00));
  retail_prepare__18classEM_CONTROLLERFv((void*)(pvVar1));
  retail_emc_main_exec_core__16classEM_CTRLCODEFi((void*)(pvVar1), (int)(2));
  retail_emc_main_exec_core__16classEM_CTRLCODEFi((void*)(pvVar1), (int)(3));
  retail_after__18classEM_CONTROLLERFv((void*)(pvVar1));
  retail_Human_task__FP13classEMNPC_EX((void*)(pNpc));
  *(unsigned int *)(((char*)pNpc + 0x514)) = *(unsigned int *)(((char*)pvVar1 + 0x69c));
  return;

}
