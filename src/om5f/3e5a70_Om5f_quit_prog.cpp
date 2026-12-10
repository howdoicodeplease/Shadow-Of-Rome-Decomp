extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004bd6c0;
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;

struct OM_TAIL {
    void* f0;
    void* f4;
    void* f8;
    void* f12;
    unsigned int word16;
    unsigned char flag14;
    unsigned char flag15;
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};

void Om5f_quit_prog(classOM* pOm)
{
  OM_TAIL* tail = &pOm->tail;
  int i;

  if (tail->word16 != 0) {
    if (pOm->p76c != (void *)0x0) {
      for (i = 0; i < tail->flag14; i++) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)pOm->p76c + i * 12));
      }
      for (i = 0; i < tail->flag15; i++) {
        retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)((char*)pOm->p76c + i * 12 + tail->flag14 * 12));
      }
      tail->word16 = 0;
    }
  }
  if (tail->f0 != (void *)0x0) {
    retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), tail->f0);
  }
  return;

}
