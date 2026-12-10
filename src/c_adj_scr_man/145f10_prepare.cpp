class classADJ_SCR_MAN {
public:
    void prepare(int flag);
};

void classADJ_SCR_MAN::prepare(int flag)
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  int iVar2;
  
  iVar2 = *(int *)(((char*)self + 0x58));
  if ((flag != 0) && (*(unsigned int *)(((char*)self + 0x44)) <= 0xcffffffe)) {
    return;
  }
  for (; iVar2 != 0; iVar2 = *(int *)(iVar2 + 0x18)) {
    for (iVar1 = *(int *)(iVar2 + 8); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
      *(unsigned int *)(iVar1 + 0xc) = 0;
    }
  }
  *(unsigned int *)(((char*)self + 0x44)) = 1;
  return;
}
