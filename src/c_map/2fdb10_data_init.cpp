extern "C" int retail_malloc__9classHEAPFUii(void*, int, int);
extern "C" int retail_init__12classANM_SPRFv(void*);
extern unsigned char DAT_004ec4bc;
extern unsigned char DAT_004bd6c0;

class classMAP {
public:
    void data_init(int data_id);
};

void classMAP::data_init(int data_id)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  
  if (data_id == 0) {
    *(unsigned int *)(((char*)self + 0x30)) = 0;
    uVar1 = retail_malloc__9classHEAPFUii((void*)(&DAT_004ec4bc), (int)(0xfac), (int)(0x10));
    *(unsigned int *)(((char*)self + 4)) = uVar1;
    if (*(void **)(((char*)self + 4)) != (void *)0x0) {
      retail_init__12classANM_SPRFv((void*)(*(void **)(((char*)self + 4))));
    }
  }
  else {
    *(unsigned int *)(((char*)self + 0x2c)) = 0;
    uVar1 = retail_malloc__9classHEAPFUii((void*)(&DAT_004bd6c0), (int)(0xfac), (int)(0x10));
    *(unsigned int *)self = uVar1;
    if (*(void **)self != (void *)0x0) {
      retail_init__12classANM_SPRFv((void*)(*(void **)self));
    }
  }
  return;

}
