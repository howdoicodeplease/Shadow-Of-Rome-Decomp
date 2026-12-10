extern "C" void retail_run_thread_resume_flag_reset__16classEM_CTRLCODEFv(void*);
extern "C" void retail_ctrl_resume__18classEM_CONTROLLERFv(void*);
extern "C" void retail_talk_quit__15classEMNPC_COREFv(void*);

class classEMNPC_EX;
void Human_talk_end(classEMNPC_EX* pEm)
{

  void *pvVar1;
  
  pvVar1 = *(void **)(((char*)pEm + 0xa00));
  retail_talk_quit__15classEMNPC_COREFv((void*)(pEm));
  if (pvVar1 != (void *)0x0) {
    retail_ctrl_resume__18classEM_CONTROLLERFv((void*)(pvVar1));
    retail_run_thread_resume_flag_reset__16classEM_CTRLCODEFv((void*)(pvVar1));
  }
  return;

}
