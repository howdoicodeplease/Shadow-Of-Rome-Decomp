extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;

struct OM_TAIL {
    void* f0;
    void* f4;
    union { unsigned char flag8; unsigned int word8; };
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};

void Om0e_quit_prog(classOM* pOm)
{
  void** p = (void**)(((char*)pOm + 0x780));

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  if (p[1] != (void *)0x0) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), p[1]);
    p[1] = (void *)0x0;
  }
  if (p[0] != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), p[0]);
  }
  OM_TAIL* tail = &pOm->tail;
  if ((tail->flag8 != '\0') && (pOm->p76c != (void *)0x0)) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((char*)pOm->p76c + 12));
    tail->flag8 = 0;
  }
  return;

}
