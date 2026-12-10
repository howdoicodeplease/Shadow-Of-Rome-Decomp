extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern "C" void area_rect_suspend_set__16classWORLD_ROUTEFiiPA4_fPfPf(void*, int, int, void*, void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_00438100;
extern unsigned char DAT_00438110;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;
extern unsigned char DAT_004e8080;
extern unsigned char DAT_00526f50;

struct OM_FLAGS {
    unsigned char flag8;
    unsigned char flag9;
    unsigned char pad[2];
};

struct OM_TAIL {
    void* f0;
    void* f4;
    union { OM_FLAGS flags; unsigned int word8; };
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};

void Om03_quit_prog(classOM* pOm)
{
  OM_TAIL* tail = &pOm->tail;

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  OM_TAIL* t = &pOm->tail;
  if (*(unsigned char *)(((char*)pOm + 0x788)) != '\0') {
    if (pOm->p76c != (void *)0x0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), pOm->p76c);
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)pOm->p76c + 12));
      t->flags.flag8 = 0;
    }
  }
  if (tail->flags.flag9 != '\0') {
    tail->flags.flag9 = 0;
    void* p1 = (void*)(&DAT_00438100);
    void* p2 = (void*)(&DAT_00438110);
    area_rect_suspend_set__16classWORLD_ROUTEFiiPA4_fPfPf((void*)(&DAT_00526f50), (int)(0), (int)(-1), (void*)((char*)pOm + 0x60), p1, p2);
  }
  if (tail->f0 != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), tail->f0);
  }
  if (tail->f4 != (void *)0x0) {
    retail_hit_delete__12classACT_ATRFP13ACT_ATR_PARAM((void*)(&DAT_004e8080), tail->f4);
  }
  return;

}
