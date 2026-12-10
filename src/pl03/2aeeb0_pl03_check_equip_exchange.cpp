extern "C" int retail_pl03_check_cancel_common__FP11classPLAYER(void*);

class classPLAYER;
unsigned int pl03_check_equip_exchange(classPLAYER* pPl)
{

  unsigned int uVar1;
  
  uVar1 = retail_pl03_check_cancel_common__FP11classPLAYER((void*)(pPl));
  return (unsigned int)(uVar1 != 0);

}
