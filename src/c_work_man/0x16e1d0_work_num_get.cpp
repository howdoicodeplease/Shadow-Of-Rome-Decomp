class classWORK_MAN {
public:
    int work_num_get(int group, unsigned int id);
};

int classWORK_MAN::work_num_get(int group, unsigned int id)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  int iVar2;
  
  iVar2 = 0;
  for (puVar1 = *(unsigned int **)((int)self + group * 4); puVar1 != (unsigned int *)0x0;
      puVar1 = (unsigned int *)*puVar1) {
    if (((*(unsigned char *)puVar1[1] & 8) == 0) &&
       ((((unsigned char *)puVar1[1])[2] == id || (id == 0xffffffff)))) {
      iVar2 = iVar2 + 1;
    }
  }
  return iVar2;

}
