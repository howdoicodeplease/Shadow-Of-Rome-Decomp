class classEM_CONTROLLER {
public:
    int target_work_check();
};

int classEM_CONTROLLER::target_work_check()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  
  uVar1 = 0x30;
  if (*(int *)(((char*)self + 0x69c)) != 0) {
    uVar1 |= 0x1;
  }
  if (*(int *)(((char*)self + 0x6a4)) != 0) {
    uVar1 = uVar1 | 2;
  }
  if (*(int *)(((char*)self + 0x6a8)) != 0) {
    uVar1 = uVar1 | 0x40;
  }
  if (*(int *)(((char*)self + 0x6ac)) != 0) {
    uVar1 = uVar1 | 4;
  }
  if (*(int *)(((char*)self + 0x6b0)) != 0) {
    uVar1 = uVar1 | 8;
  }
  if (*(int *)(((char*)self + 0x6a0)) != 0) {
    uVar1 = uVar1 | 0x100;
  }
  if (*(int *)(((char*)self + 0x6e4)) != 0) {
    uVar1 = uVar1 | 0x200;
  }
  return uVar1;

}
