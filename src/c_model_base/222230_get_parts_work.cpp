class classMODEL_BASE {
public:
    unsigned char* get_parts_work(unsigned char* pBuf);
};

unsigned char* classMODEL_BASE::get_parts_work(unsigned char* pBuf)
{
  int iVar6;
  int iVar5;
  int iVar4;
  unsigned int uVar3;
  unsigned int uVar2;
  int iVar1;

  iVar4 = *(int *)(((char*)this + 0x7c));
  uVar3 = (unsigned int)*(unsigned short *)(((char*)this + 0x68));
  iVar6 = *(int *)(((char*)this + 0x78)) + 0x10;
  do {
    *(void **)(iVar4 + 0x14) = pBuf;
    iVar5 = *(int *)(iVar6 + 0x20);
    uVar2 = (unsigned int)*(unsigned char *)(iVar6 + 0x24);
    do {
      iVar1 = 0;
      do {
        iVar1 = iVar1 + 1;
        *(int *)pBuf = iVar5;
        pBuf += 4;
      } while (iVar1 < 2);
      uVar2 = uVar2 - 1;
      iVar5 = iVar5 + 0x1c;
    } while (0 < (int)uVar2);
    uVar3 = uVar3 - 1;
    iVar4 = iVar4 + 0x180;
    iVar6 = iVar6 + 0x50;
  } while (0 < (int)uVar3);
  return pBuf;
}
