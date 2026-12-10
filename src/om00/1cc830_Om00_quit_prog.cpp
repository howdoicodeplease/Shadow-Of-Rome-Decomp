extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8a60;

struct OM_TAIL {
    void* f0;
    void* f4;
    unsigned int unk8;
    void* f12;
    void* f16;
    void* f20;
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};

void Om00_quit_prog(classOM* pOm)
{
  void** p = (void**)(((char*)pOm + 0x780));

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  if (p[3] != (void *)0x0) {
    if (*(int *)(p[3]) != 0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), p[3]);
    }
  }
  if (p[4] != (void *)0x0) {
    if (*(int *)(p[4]) != 0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), p[4]);
    }
  }
  if (p[5] != (void *)0x0) {
    if (*(int *)(p[5]) != 0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), p[5]);
    }
  }
  return;

}
