extern unsigned char g_addr_4bd6c0[];
extern unsigned char g_addr_4e8080[];
extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);

class classOM;
void Om55_quit_prog(classOM* pOm)
{
  void** p = (void**)(((char*)pOm + 0x780));
  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  if (p[0] != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)((void*)(void*)g_addr_4bd6c0), p[0]);
  }
  if (p[1] != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)((void*)(void*)g_addr_4e8080), p[1]);
  }
  return;

}
