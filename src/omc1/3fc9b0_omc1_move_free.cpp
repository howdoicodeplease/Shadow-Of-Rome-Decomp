extern unsigned char g_addr_4c8ad0[];
extern "C" void retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE(void*, void*);

class classOM;
void omc1_move_free(classOM* pOm)
{
  unsigned char* pOm_p780 = (unsigned char*)pOm + 0x780;

  int *piVar1;
  
  *(unsigned char *)(((char*)pOm + 0x14)) = 2;
  *(unsigned char *)(((char*)pOm + 0x15)) = 1;
  *(unsigned char *)(((char*)pOm + 0x16)) = 0;
  *(unsigned char *)(((char*)pOm + 0x17)) = 0;
  piVar1 = *(int **)((pOm_p780));
  if ((piVar1 != (int *)0x0) && (*piVar1 != 0)) {
    retail_remove_add_model__16classADJ_SCR_MANFP19ADJ_SCR_PRIM_HANDLE((void*)((void*)(void*)g_addr_4c8ad0), (void*)(piVar1));
    *(unsigned int *)((pOm_p780)) = 0;
  }
  return;

}
