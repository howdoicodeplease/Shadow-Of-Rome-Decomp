extern unsigned char g_addr_4bd6c0[];
extern "C" void retail_free__9classHEAPFPv(void*, void*);

class classEMNPC_EX;
void Human_quit_myself(classEMNPC_EX* pEm)
{

  if (*(void **)(((char*)pEm + 0xa00)) != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), (void*)(*(void **)(((char*)pEm + 0xa00))));
  }
  return;

}
