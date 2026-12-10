extern "C" int ext_00125d58(int, int, int);

class classACT_ATR {
public:
    int init();
};

int classACT_ATR::init()
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  
  iVar1 = 0;
  *(unsigned int *)self = 0;
  *(unsigned int *)(((char*)self + 4)) = 0;
  *(unsigned int *)(((char*)self + 0xc)) = 0;
  *(unsigned int *)(((char*)self + 0x10)) = 0;
  *(unsigned int *)(((char*)self + 0x14)) = 0;
  *(unsigned int *)(((char*)self + 0x18)) = 0;
  *(unsigned int *)(((char*)self + 0x1c)) = 0;
  *(unsigned int *)(((char*)self + 0x20)) = 0;
  *(unsigned int *)(((char*)self + 0x24)) = 0;
  *(unsigned int *)(((char*)self + 0x28)) = 0;
  *(unsigned int *)(((char*)self + 0x2c)) = 0;
  *(unsigned int *)(((char*)self + 0x30)) = 0;
  *(unsigned int *)(((char*)self + 0x34)) = 0;
  *(unsigned int *)(((char*)self + 0x38)) = 0;
  *(unsigned int *)(((char*)self + 0x3c)) = 0;
  *(unsigned int *)(((char*)self + 0x40)) = 0;
  do {
    ext_00125d58((int)(((char*)self + 0x50)), (int)(0), (int)(0x80));
    iVar1 = iVar1 + 1;
    self = (unsigned int*)((void *)(((char*)self + 0x80)));
  } while (iVar1 < 0x40);
  return 0;

}
