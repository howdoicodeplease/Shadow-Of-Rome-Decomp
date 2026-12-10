extern "C" int retail_Pl_check_wait__FP11classPLAYER(void*);
extern "C" int retail_frame_no_get__18classMOTION_SPLINEFUi(void*, int);

class classPLAYER;
unsigned int pl10_check_run_shift(classPLAYER* pPl)
{

  unsigned int uVar1;
  
  if ((*(unsigned char *)(((char*)pPl + 0x17)) == '\0') &&
     (uVar1 = retail_frame_no_get__18classMOTION_SPLINEFUi((void*)(*(void **)(((char*)pPl + 0x21c))), (int)(0)), 0x1c < uVar1)) {
    uVar1 = retail_Pl_check_wait__FP11classPLAYER((void*)(pPl));
  }
  else {
    uVar1 = 0;
  }
  return uVar1;

}
