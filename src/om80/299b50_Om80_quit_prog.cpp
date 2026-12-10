extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_free__11classLOCKONFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;
extern unsigned char DAT_004e8080;

struct OM_TAIL {
    unsigned char pad[0x1a];
    unsigned char flag1a;
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};
void Om80_quit_prog(classOM* pOm)
{
  void** p = (void**)(((char*)pOm + 0x780));
  if ((*(int *)(((char*)pOm + 0x794)) & 1) != 0) {
    retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
    retail_free__11classLOCKONFv((void*)((void *)(((char*)pOm + 0x43c))));
  }
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  OM_TAIL* tail = &pOm->tail;
  void* ptr = pOm->p76c;
  void* arg = (char*)ptr + 16;
  if ((tail->flag1a != '\0') && (ptr != (void *)0x0)) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), arg);
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)arg + 12));
    tail->flag1a = 0;
  }
  if (p[0] != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), p[0]);
  }
  if (p[1] != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), p[1]);
  }
  return;

}
