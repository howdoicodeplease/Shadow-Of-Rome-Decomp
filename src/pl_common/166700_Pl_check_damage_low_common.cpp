extern "C" int retail_Pl_wait_param_set__FP11classPLAYERi(void*, int);
extern "C" int retail_Pl_check_cancel_common__FP11classPLAYERi(void*, int);

class classPLAYER;
unsigned int Pl_check_damage_low_common(classPLAYER* pPl)
{

  unsigned int uVar1;
  
  if ((*(char *)(((char*)pPl + 0x66d)) == '\0') && (uVar1 = retail_Pl_check_cancel_common__FP11classPLAYERi((void*)(pPl), (int)(1)), uVar1 != 0)) {
    if ((int)uVar1 > 0) {
      retail_Pl_wait_param_set__FP11classPLAYERi((void*)(pPl), (int)(0));
    }
    *(unsigned char *)(((char*)pPl + 0x66f)) = 0;
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;

}
