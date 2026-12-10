class classEFC_COLOR {
public:
    void init();
};

void classEFC_COLOR::init()
{
    unsigned int* self = (unsigned int*)this;

  int *puVar1;
  unsigned int uVar2;
  
  puVar1 = (int*)((*(unsigned int*)0x4935c0));
  uVar2 = 0;
  *(unsigned int *)self = *(unsigned int *)(*(int *)(*(unsigned int*)0x4935c0) + 8);
  *(unsigned int *)(((char*)self + 4)) = *(unsigned int *)(*(int *)((char*)puVar1 + 4) + 8);
  *(unsigned int *)(((char*)self + 0xc)) = *(unsigned int *)(*(int *)((char*)puVar1 + 8) + 8);
  *(unsigned int *)(((char*)self + 8)) = *(unsigned int *)(*(int *)((char*)puVar1 + 0x14) + 8);
  *(unsigned int *)(((char*)self + 0x10)) = *(unsigned int *)(*(int *)((char*)puVar1 + 0x2c) + 8);
  do {
    *(unsigned int *)(((char*)self + 0x14)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x18)) = 0x3f800000;
    uVar2 = uVar2 + 6;
    *(unsigned int *)(((char*)self + 0x1c)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x20)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x24)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x28)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x2c)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x30)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x34)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x38)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x3c)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x40)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x44)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x48)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x4c)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x50)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x54)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x58)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x5c)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x60)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 100)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x68)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x6c)) = 0x3f800000;
    *(unsigned int *)(((char*)self + 0x70)) = 0x3f800000;
    self = self + 0x18;
  } while (uVar2 < 0x12);
  return;
}
