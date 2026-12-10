extern "C" void retail_free__8classHITFv(void*);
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
    void* f12;
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};

void Om1a_quit_prog(classOM* pOm)
{
  OM_TAIL* tail = &pOm->tail;

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  if (tail->f4 != (void *)0x0) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), tail->f4);
    tail->f4 = (void *)0x0;
  }
  if (tail->f0 != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), tail->f0);
  }
  if (tail->f12 != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), tail->f12);
    tail->f12 = (void *)0x0;
  }
  unsigned char* end = (unsigned char*)(((char*)pOm + 0x780));
  if (*(unsigned char *)(((char*)pOm + 0x788)) != '\0') {
    void* ptr = pOm->p76c;
    if (ptr != (void *)0x0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), ptr);
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((char*)ptr + 12));
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((char*)ptr + 24));
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((char*)ptr + 36));
      end[8] = 0;
    }
  }
  return;

}
