extern "C" int retail_Pl_check_cancel_common__FP11classPLAYERi(void*, int);

class classPLAYER;
unsigned int pl10_check_roll_taru(classPLAYER* pPl)
{

  unsigned int uVar1;
  
  uVar1 = retail_Pl_check_cancel_common__FP11classPLAYERi((void*)(pPl), (int)(0));
  return (unsigned int)(uVar1 != 0);

}
