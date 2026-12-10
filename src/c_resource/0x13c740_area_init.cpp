extern unsigned int DAT_004b1f54 __attribute__((section(".sdata")));
class classRESOURCE {
public:
    void area_init();
};

void classRESOURCE::area_init()
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar2;
  int iVar3;
  int iVar2;
  void *pvVar1;
  
  *(unsigned int *)(((char*)self + 0x24)) = 0;
  iVar2 = 0;
  *(unsigned int *)(((char*)self + 0x28)) = 0;
  *(unsigned int *)(((char*)self + 0x2c)) = 0;
  *(unsigned int *)(((char*)self + 0x30)) = 0;
  *(unsigned int *)(((char*)self + 0x34)) = 0;
  *(unsigned int *)(((char*)self + 0x38)) = 0;
  *(unsigned int *)(((char*)self + 0x3c)) = 0;
  *(unsigned int *)(((char*)self + 0x40)) = 0;
  *(unsigned int *)(((char*)self + 0x44)) = 0;
  pvVar1 = (void*)((void*)self);
  do {
    *(unsigned int *)(((char*)pvVar1 + 0x48)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x4c)) = 0;
    iVar2 = iVar2 + 8;
    *(unsigned int *)(((char*)pvVar1 + 0x50)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x54)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x58)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x5c)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x60)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 100)) = 0;
    pvVar1 = (void*)((void *)(((char*)pvVar1 + 0x20)));
  } while (iVar2 < 0x20);
  *(unsigned int *)(((char*)self + 200)) = 0;
  iVar3 = 0;
  pvVar2 = (void*)((void*)self);
  do {
    *(unsigned int *)(((char*)pvVar2 + 0xcc)) = 0;
    *(unsigned int *)(((char*)pvVar2 + 0xd0)) = 0;
    iVar3 = iVar3 + 8;
    *(unsigned int *)(((char*)pvVar2 + 0xd4)) = 0;
    *(unsigned int *)(((char*)pvVar2 + 0xd8)) = 0;
    *(unsigned int *)(((char*)pvVar2 + 0xdc)) = 0;
    *(unsigned int *)(((char*)pvVar2 + 0xe0)) = 0;
    *(unsigned int *)(((char*)pvVar2 + 0xe4)) = 0;
    *(unsigned int *)(((char*)pvVar2 + 0xe8)) = 0;
    pvVar2 = (void*)((void *)(((char*)pvVar2 + 0x20)));
  } while (iVar3 < 0x28);
  *(unsigned int *)(((char*)self + 0x16c)) = 0;
  *(unsigned int *)(((char*)self + 0x244)) = 0;
  *(unsigned int *)(((char*)self + 0x170)) = 0;
  *(unsigned int *)(((char*)self + 0x174)) = 0;
  *(unsigned int *)(((char*)self + 0x178)) = 0;
  *(unsigned int *)(((char*)self + 0x17c)) = 0;
  *(unsigned int *)(((char*)self + 0x180)) = 0;
  *(unsigned int *)(((char*)self + 0x30c)) = 0;
  *(unsigned int *)(((char*)self + 0x310)) = 0;
  *(unsigned int *)(((char*)self + 0x308)) = 0;
  *(unsigned int *)(((char*)self + 0x318)) = 0;
  *(unsigned int *)self = 0;
  *(unsigned int*)0x55583c = 0;
  DAT_004b1f54 = 0;
  *(unsigned int *)(((char*)self + 8)) = 0;
  *(unsigned int *)(((char*)self + 0x31c)) = 0;
  return;

}
