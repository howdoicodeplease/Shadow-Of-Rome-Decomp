extern "C" void retail_thread_unmask__16classEM_CTRLCODEFi(void*, int);
extern "C" void retail_thread_all_suspend__16classEM_CTRLCODEFv(void*);
extern "C" void retail_sensor_suspend__18classEM_CONTROLLERFv(void*);

class classEMNPC_EX;
void Human_damage_set_prepare(classEMNPC_EX* pEm)
{

  void *pvVar1;
  
  pvVar1 = *(void **)(((char*)pEm + 0xa00));
  if (pvVar1 != (void *)0x0) {
    retail_thread_unmask__16classEM_CTRLCODEFi((void*)(pvVar1), (int)(0));
    *(unsigned char *)(((char*)pvVar1 + 0x698)) = 1;
    retail_thread_all_suspend__16classEM_CTRLCODEFv((void*)(pvVar1));
    retail_sensor_suspend__18classEM_CONTROLLERFv((void*)(pvVar1));
  }
  return;

}
