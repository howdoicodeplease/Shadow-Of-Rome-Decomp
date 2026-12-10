extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_free__8classHITFv(void*);

class classOM;
void Om06_quit_prog(classOM* pOm)
{

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  if (*(void **)(((char*)pOm + 0x788)) != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), (void*)(*(void **)(((char*)pOm + 0x788))));
  }
  return;

}
