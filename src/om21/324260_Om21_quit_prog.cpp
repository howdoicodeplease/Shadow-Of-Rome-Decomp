extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;
extern unsigned char DAT_004e8080;

struct OM_TAIL {
    void* f0;
    void* f4;
    union { unsigned char flag8; unsigned int word8; };
};

class classOM {
public:
    unsigned char pad0[0x18];
    unsigned char flag18;
    unsigned char pad1[0x76c - 0x19];
    void* p76c;
    unsigned char pad2[0x10];
    OM_TAIL tail;
};

void Om21_quit_prog(classOM* pOm)
{
  OM_TAIL* tail = &pOm->tail;

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  if (tail->f0 != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), tail->f0);
  }
  if (tail->f4 != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), tail->f4);
  }
  if (tail->word8 != 0) {
    if (pOm->flag18 != '\0') {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), pOm->p76c);
    }
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((char*)pOm->p76c + 12));
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)pOm->p76c + 24));
    tail->word8 = 0;
  }
  return;

}
