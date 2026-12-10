class classQUEUE {
public:
    void init();
};

void classQUEUE::init()
{
    unsigned int* self = (unsigned int*)this;

  int iVar2;
  void *pvVar1;
  
  *(unsigned int *)self = 0;
  *(int *)(((char*)self + 8)) = (int)self + 4;
  iVar2 = 0;
  *(int *)(((char*)self + 0xc)) = (int)self + 4;
  pvVar1 = (void*)((void*)self);
  do {
    *(unsigned int *)(((char*)pvVar1 + 4)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x10)) = 0;
    iVar2 = iVar2 + 8;
    *(unsigned int *)(((char*)pvVar1 + 0x1c)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x28)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x34)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x40)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x4c)) = 0;
    *(unsigned int *)(((char*)pvVar1 + 0x58)) = 0;
    pvVar1 = (void*)((void *)(((char*)pvVar1 + 0x60)));
  } while (iVar2 < 0x39);
  int off = iVar2 * 0xc;
  *(unsigned int *)(off + (int)self + 4) = 0;
  return;
}
