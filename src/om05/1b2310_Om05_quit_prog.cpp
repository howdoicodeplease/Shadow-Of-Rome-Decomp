extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern "C" void area_rect_suspend_set__16classWORLD_ROUTEFiiPA4_fPfPf(void*, int, int, void*, void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_00437560;
extern unsigned char DAT_00437570;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;
extern unsigned char DAT_004e8080;
extern unsigned char DAT_00526f50;

struct OM_TAIL {
    void* f0;
    void* f4;
    void* f8;
    void* f12;
    void* f16;
    void* f20;
    unsigned char pad24[2];
    unsigned char flag1a;
    unsigned char pad27;
    unsigned char flag1c;
    unsigned char pad29[3];
};

class classOM {
public:
    unsigned char pad0[0x1a];
    unsigned char flag1a;
    unsigned char pad1[0x76c - 0x1b];
    void* p76c;
    unsigned char pad2[0x10];
    OM_TAIL tail;
};

void Om05_quit_prog(classOM* pOm)
{
  OM_TAIL* tail = &pOm->tail;

  if (tail->f20 != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), tail->f20);
    tail->f20 = (void *)0x0;
  }
  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  if (*(unsigned char *)(((char*)pOm + 0x1a)) != '\0') {
    if (pOm->p76c != (void *)0x0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), pOm->p76c);
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)pOm->p76c + 12));
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((char*)pOm->p76c + 24));
      pOm->flag1a = 0;
    }
  }
  if (tail->flag1c != '\0') {
    tail->flag1c = 0;
    area_rect_suspend_set__16classWORLD_ROUTEFiiPA4_fPfPf((void*)(&DAT_00526f50), (int)(0), (int)(-1), (void*)(*(void **)(((char*)pOm + 0xe0))), (void*)(&DAT_00437560), (void*)(&DAT_00437570));
  }
  if (tail->f16 != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), tail->f16);
  }
  return;

}
