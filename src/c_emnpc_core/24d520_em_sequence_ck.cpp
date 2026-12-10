extern "C" int retail_seq_get__18classMOTION_SPLINEFUi(void*, int);

class classEMNPC_CORE {
public:
    unsigned long em_sequence_ck(unsigned long seq);
};

unsigned long classEMNPC_CORE::em_sequence_ck(unsigned long seq)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  unsigned long uVar2;
  
  if (!((*(unsigned int *)(((char*)self + 0x710)) & 1) == 0)) {
uVar2 = 0;
  }
  else {
uVar1 = retail_seq_get__18classMOTION_SPLINEFUi((void*)(*(void **)(((char*)self + 0x21c))), (int)(0));
    uVar2 = seq & uVar1;
  }
  return uVar2;

}
