extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004e8080;

class classOM {
public:
    unsigned char pad0[0x1b];
    unsigned char flag1b;
    unsigned char pad1[0x76c - 0x1c];
    void* p76c;
};
void Om10_quit_prog(classOM* pOm)
{
  void** p = (void**)(((char*)pOm + 0x780));

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  if (p[0] != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), p[0]);
  }
  if (p[1] != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), p[1]);
  }
  if (pOm->flag1b != '\0') {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)(pOm->p76c));
    pOm->flag1b = 0;
  }
  return;

}
