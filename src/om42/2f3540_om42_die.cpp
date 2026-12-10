extern "C" int retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);
extern unsigned char DAT_004e8080;

class classOM;
void om42_die(classOM* pOm)
{

  if (*(void **)(((char*)pOm + 0x780)) != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), (void*)(*(void **)(((char*)pOm + 0x780))));
  }
  *(unsigned char *)(((char*)pOm + 0x14)) = 2;
  *(unsigned char *)(((char*)pOm + 0x15)) = 1;
  *(unsigned char *)(((char*)pOm + 0x16)) = 0;
  *(unsigned char *)(((char*)pOm + 0x17)) = 0;
  return;

}
