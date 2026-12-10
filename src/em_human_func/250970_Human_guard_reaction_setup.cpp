extern "C" int retail_sys_call_thread_exec__18classEM_CONTROLLERFi(void*, int);

class classEMNPC_EX;
int Human_guard_reaction_setup(classEMNPC_EX* pEm)
{

  int iVar1;
  
  if (*(void **)(((char*)pEm + 0xa00)) == (void *)0x0) {
    iVar1 = 0;
  }
  else {
    iVar1 = retail_sys_call_thread_exec__18classEM_CONTROLLERFi((void*)(*(void **)(((char*)pEm + 0xa00))), (int)(5));
  }
  return iVar1;

}
