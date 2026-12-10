class classPLAYER;
unsigned int pl10_check_drag_shift(classPLAYER* pPl)
{
  unsigned int uVar1;
  if (((*(int *)((char*)pPl + 0x484) == 0) ||
      ((*(unsigned long *)(*(int *)((char*)pPl + 0x484) + 0x30) & 0x80) == 0)) &&
     (*(unsigned char *)((char*)pPl + 0x17) == '\0')) {
    *(unsigned int *)((char*)pPl + 0x14) = *(unsigned char *)((char*)pPl + 0x14) + 0x1000b00;
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
