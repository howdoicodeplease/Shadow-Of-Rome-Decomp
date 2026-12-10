extern "C" int ext_00125d58(int, int, int);
extern "C" void retail_free_main__13classWORK_MANFP14classOBJ_MODEL(void*, void*);
extern "C" void retail_quit__19classEFC_SYS_COMMONFUii(void*, int, int);
extern unsigned char DAT_004e7490;

class classWORK_MAN {
public:
    void work_clear();
};

void classWORK_MAN::work_clear()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  unsigned int *puVar2;
  int iVar4;
  unsigned int *puVar3;

  iVar4 = 0;
  puVar3 = (unsigned int*)((unsigned int*)self);
  do {
    puVar2 = (unsigned int*)((unsigned int *)*puVar3);
    while (puVar2 != (unsigned int *)0x0) {
      puVar1 = (unsigned int*)((unsigned int *)*puVar2);
      retail_free_main__13classWORK_MANFP14classOBJ_MODEL((void*)(self), (void*)((void *)puVar2[1]));
      puVar2 = puVar1;
    }
    *puVar3 = 0;
    iVar4 = iVar4 + 1;
    puVar3[0x10] = 0;
    puVar3 = puVar3 + 1;
  } while (iVar4 < 0x10);
  iVar4 = 0;
  do {
    ext_00125d58((int)(((char*)self + 0x80)), (int)(0), (int)(0x40));
    iVar4 = iVar4 + 1;
    self = (unsigned int*)((void *)(((char*)self + 0x40)));
  } while (iVar4 < 0x10);
  retail_quit__19classEFC_SYS_COMMONFUii((void*)(&DAT_004e7490), (int)(0xffffffff), (int)(-1));
  return;
}
