extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern unsigned char DAT_004c8a60;
extern unsigned char DAT_004c8ad0;

struct OM_TAIL {
    unsigned int unk0;
    union { unsigned char flag4; unsigned int word4; };
};

class classOM {
public:
    unsigned char pad0[0x76c];
    void* p76c;
    unsigned char pad1[0x10];
    OM_TAIL tail;
};

void Oma4_quit_prog(classOM* pOm)
{

  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  OM_TAIL* tail = &pOm->tail;
  if ((tail->flag4 != '\0') && (pOm->p76c != (void *)0x0)) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), pOm->p76c);
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8ad0), (void*)((char*)pOm->p76c + 12));
    tail->flag4 = 0;
  }
  return;

}
