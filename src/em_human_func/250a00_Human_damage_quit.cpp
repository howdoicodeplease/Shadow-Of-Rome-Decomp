extern "C" void retail_thread_chg_reserve_cancel__16classEM_CTRLCODEFv(void*);
extern "C" void retail_ctrl_resume__18classEM_CONTROLLERFv(void*);
extern "C" void retail_damage_quit__15classEMNPC_COREFi(void*, int);

class classEMNPC_EX;
void Human_damage_quit(classEMNPC_EX* pEm)
{

  void *pvVar1;
  
  pvVar1 = *(void **)(((char*)pEm + 0xa00));
  if (pvVar1 != (void *)0x0) {
    if (*(char *)(((char*)pEm + 0x78b)) == '\0') {
      retail_thread_chg_reserve_cancel__16classEM_CTRLCODEFv((void*)(pvVar1));
    }
    retail_ctrl_resume__18classEM_CONTROLLERFv((void*)(pvVar1));
  }
  retail_damage_quit__15classEMNPC_COREFi((void*)(pEm), (int)(1));
  return;

}
