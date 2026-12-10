extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern "C" void retail_free__12classADJ_OBJFv(void*);
extern "C" void retail_free__8classHITFv(void*);
extern "C" void retail_free__11classLOCKONFv(void*);
extern unsigned char DAT_004c8a60;
struct OM_TAIL {
    unsigned int unk0;
    unsigned int unk4;
    union { unsigned char flag8; unsigned int word8; };
    union { unsigned char flag12; unsigned int word12; };
};


class classOM;
void Om53_quit_prog(classOM* pOm)
{

  retail_free__8classHITFv((void*)((void *)(((char*)pOm + 0x430))));
  retail_free__12classADJ_OBJFv((void*)((void *)(((char*)pOm + 0x280))));
  retail_free__11classLOCKONFv((void*)((void *)(((char*)pOm + 0x43c))));
    OM_TAIL* tail = (OM_TAIL*)((char*)pOm + 0x780);
  if ((tail->flag8 != '\0') && (*(void **)(((char*)pOm + 0x76c)) != (void *)0x0)
     ) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)(*(void **)(((char*)pOm + 0x76c))));
    tail->flag8 = 0;
  }
  return;

}
