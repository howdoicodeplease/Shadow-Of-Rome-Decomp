extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);

class classOM;
void Om54_quit_prog(classOM* pOm)
{

  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  if (*(void **)(((char*)pOm + 0x780)) != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), (void*)(*(void **)(((char*)pOm + 0x780))));
  }
  return;

}
