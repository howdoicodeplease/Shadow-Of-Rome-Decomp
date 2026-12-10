extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void*, void*);

class classWEAPON;
void Wpa8_quit_prog(classWEAPON* pWep)
{

  if (*(void **)(((char*)pWep + 0x540)) != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), (void*)(*(void **)(((char*)pWep + 0x540))));
    *(unsigned int *)(((char*)pWep + 0x540)) = 0;
  }
  return;

}
