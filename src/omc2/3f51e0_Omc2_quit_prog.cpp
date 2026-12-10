extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);
extern unsigned char DAT_004c8a60;

class classOM;
void Omc2_quit_prog(classOM* pOm)
{
  int* p = (int *)(*(void **)(((char*)pOm + 0x76c)));
  int i;

  for (i = 0; i < 2; i++) {
    if (p[1] != 0) {
      retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)(&DAT_004c8a60), (void*)(p));
      p[1] = 0;
    }
    p = (int *)((char*)p + 12);
  }
  return;

}
