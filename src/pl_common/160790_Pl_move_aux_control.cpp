class classPLAYER;
unsigned int Pl_move_aux_control(classPLAYER* pPl)
{

  unsigned int uVar1;
  
  *(unsigned long *)(((char*)pPl + 0x20)) = *(unsigned long *)(((char*)pPl + 0x20)) | 0x20000000000000;
  uVar1 = 0;
  if (*(void **)(((char*)pPl + 0x580)) != (void *)0x0) {
    uVar1 = ((int (*)(void))*(void **)(((char*)pPl + 0x580)))();
  }
  return uVar1;

}
