extern unsigned char g_addr_503b80[];
extern "C" void retail_remove__10classLIGHTFP10LIGHT_WORK(void*, void*);
extern "C" void retail_Se_kill__FUiUi(int, int);

class classWEAPON;
void Wp10_quit_prog(classWEAPON* pWep)
{
  unsigned char* pWep_p540 = (unsigned char*)pWep + 0x540;

  void *pvVar1;
  
  *(unsigned char *)(((char*)pWep + 0x1b)) = 1;
  retail_Se_kill__FUiUi((int)(0x5100600), (int)((unsigned int)pWep));
  pvVar1 = *(void **)((pWep_p540));
  if (pvVar1 != (void *)0x0) {
    retail_remove__10classLIGHTFP10LIGHT_WORK((void*)((void*)(void*)g_addr_503b80), (void*)(pvVar1));
    *(unsigned int *)((pWep_p540)) = 0;
  }
  return;

}
