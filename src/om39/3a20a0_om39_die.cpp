extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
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

void om39_die(classOM* pOm)
{
  OM_TAIL* tail = &pOm->tail;

  if ((tail->word8 != 0) && (pOm->p76c != (void *)0x0)) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), pOm->p76c);
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)pOm->p76c + 12));
    tail->word8 = 0;
  }
  *(unsigned char *)(((char*)pOm + 0x14)) = 2;
  *(unsigned char *)(((char*)pOm + 0x15)) = 0;
  *(unsigned char *)(((char*)pOm + 0x16)) = 0;
  *(unsigned char *)(((char*)pOm + 0x17)) = 0;
  return;

}
