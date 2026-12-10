extern "C" int retail_Pl_wait_param_set__FP11classPLAYERi(void*, int);
extern "C" int retail_Pl_check_cancel_common__FP11classPLAYERi(void*, int);

class classPLAYER;
unsigned int Pl_check_equip_exchange(classPLAYER* pPl)
{

  unsigned int uVar1;
  
  if ((*(int *)(((char*)pPl + 0x550)) == 0) && (uVar1 = retail_Pl_check_cancel_common__FP11classPLAYERi((void*)(pPl), (int)(0)), uVar1 != 0)) {
    if ((int)uVar1 > 0) {
      retail_Pl_wait_param_set__FP11classPLAYERi((void*)(pPl), (int)(0));
    }
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;

}
