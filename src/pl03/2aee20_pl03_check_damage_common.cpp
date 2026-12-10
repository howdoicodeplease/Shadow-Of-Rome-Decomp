extern "C" int retail_pl03_check_cancel_common__FP11classPLAYER(void*);

class classPLAYER;
unsigned int pl03_check_damage_common(classPLAYER* pPl)
{

  unsigned int uVar1;
  
  uVar1 = retail_pl03_check_cancel_common__FP11classPLAYER((void*)(pPl));
  if (uVar1 != 0) {
    *(unsigned char *)(((char*)pPl + 0x66f)) = 0;
    return 1;
  }
  return 0;

}
