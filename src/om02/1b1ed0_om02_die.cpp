extern unsigned char g_addr_4e8080[];
extern "C" int retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);

class classOM;
void om02_die(classOM* pOm)
{

  retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)((void*)(void*)g_addr_4e8080), (void*)(*(void **)(((char*)pOm + 0x78c))));
  *(unsigned char *)(((char*)pOm + 0x14)) = 2;
  *(unsigned char *)(((char*)pOm + 0x15)) = 1;
  *(unsigned char *)(((char*)pOm + 0x16)) = 0;
  *(unsigned char *)(((char*)pOm + 0x17)) = 0;
  return;

}
