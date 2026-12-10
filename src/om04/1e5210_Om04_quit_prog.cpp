extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern "C" void area_rect_suspend_set__16classWORLD_ROUTEFiiPA4_fPfPf(void*, int, int, void*, void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;
extern unsigned char DAT_004e8080;
extern unsigned char DAT_00526f50;

struct OM_TAIL {
    void* f0;
    void* f4;
    void* f8;
    void* f12;
    union { unsigned char flag16; unsigned int word16; };
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};

void Om04_quit_prog(classOM* pOm)
{
  OM_TAIL* tail = &pOm->tail;
  float b[4];
  float a[4];

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  OM_TAIL* t = &pOm->tail;
  if (*(unsigned char *)(((char*)pOm + 0x790)) != '\0') {
    if (pOm->p76c != (void *)0x0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), pOm->p76c);
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)pOm->p76c + 12));
      t->flag16 = 0;
    }
  }
  b[0] = -97.0f;
  b[1] = 0.0f;
  b[2] = -12.0f;
  b[3] = 1.0f;
  a[0] = 97.0f;
  a[1] = 298.0f;
  a[2] = 12.0f;
  a[3] = 1.0f;
  area_rect_suspend_set__16classWORLD_ROUTEFiiPA4_fPfPf((void*)(&DAT_00526f50), (int)(0), (int)(-1), (void*)(*(void **)(((char*)pOm + 0xe0))), (void*)(b), (void*)(a));
  if (tail->f8 != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), tail->f8);
  }
  if (tail->f12 != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), tail->f12);
  }
  return;

}
