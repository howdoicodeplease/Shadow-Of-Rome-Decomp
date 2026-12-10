extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void*, void*);

class classOM;
void Om3e_quit_prog(classOM* pOm)
{

  if (*(void **)(((char*)pOm + 0x780)) != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), (void*)(*(void **)(((char*)pOm + 0x780))));
  }
  return;

}
