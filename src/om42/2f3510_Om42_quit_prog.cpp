extern unsigned char g_addr_4e8080[];
extern "C" int retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);

class classOM;
void Om42_quit_prog(classOM* pOm)
{

  if (*(void **)(((char*)pOm + 0x780)) != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)((void*)(void*)g_addr_4e8080), (void*)(*(void **)(((char*)pOm + 0x780))));
  }
  return;

}
