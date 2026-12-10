class classANM_SPR {
public:
    int init();
};

int classANM_SPR::init()
{
    unsigned int* self = (unsigned int*)this;

  int iVar2;
  int iVar3;
  void *pvVar1;
  
  *(unsigned int *)self = 0;
  iVar3 = 0;
  *(unsigned int *)(((char*)self + 4)) = 0;
  *(unsigned int *)(((char*)self + 8)) = 0;
  *(unsigned int *)(((char*)self + 0x1c)) = 0;
  *(unsigned short *)(((char*)self + 0x500)) = 0;
  pvVar1 = (void*)((void*)self);
  do {
    *(unsigned int *)(((char*)pvVar1 + 0x24)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x28)) = 0;
    iVar3 = iVar3 + 8;
    *(unsigned int *)(((char*)pvVar1 + 0x2c)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x30)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x34)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x38)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x3c)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x40)) = 0;
    pvVar1 = (void*)((void *)(((char*)pvVar1 + 0x20)));
  } while (iVar3 < 0x12e);
  iVar2 = 0;
  int off = iVar3 * 4;
  *(unsigned int *)(off + (int)self + 0x24) = 0;
  *(unsigned int *)((int)self + iVar3 * 4 + 0x28) = 0;
  *(unsigned int *)((int)self + iVar3 * 4 + 0x2c) = 0;
  *(unsigned int *)((int)self + iVar3 * 4 + 0x30) = 0;
  *(unsigned int *)((int)self + iVar3 * 4 + 0x34) = 0;
  *(unsigned int *)((int)self + iVar3 * 4 + 0x38) = 0;
  *(unsigned int *)(((char*)self + 0xc)) = 0;
  *(unsigned short *)(((char*)self + 0x5a2)) = 0;
  *(unsigned int *)(((char*)self + 0x10)) = 0;
  *(unsigned short *)(((char*)self + 0x644)) = 0;
  *(unsigned int *)(((char*)self + 0x14)) = 0;
  *(unsigned short *)(((char*)self + 0x6e6)) = 0;
  *(unsigned int *)(((char*)self + 0x18)) = 0;
  *(unsigned short *)(((char*)self + 0x788)) = 0;
  do {
    *(unsigned char *)(((char*)self + 0x82c)) = 0;
    *(unsigned char *)(((char*)self + 0x868)) = 0;
    iVar2 = iVar2 + 8;
    *(unsigned char *)(((char*)self + 0x8a4)) = 0;
    *(unsigned char *)(((char*)self + 0x8e0)) = 0;
    *(unsigned char *)(((char*)self + 0x91c)) = 0;
    *(unsigned char *)(((char*)self + 0x958)) = 0;
    *(unsigned char *)(((char*)self + 0x994)) = 0;
    *(unsigned char *)(((char*)self + 0x9d0)) = 0;
    self = (unsigned int*)((void *)(((char*)self + 0x1e0)));
  } while (iVar2 < 0x20);
  return 0;

}
