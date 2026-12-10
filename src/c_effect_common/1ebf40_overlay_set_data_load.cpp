class classEFC_SYS_COMMON {
public:
    void overlay_set_data_load(unsigned char* pBuff, unsigned char Buff_type);
};

void classEFC_SYS_COMMON::overlay_set_data_load(unsigned char* pBuff, unsigned char Buff_type)
{
    unsigned int* self = (unsigned int*)this;

  if (Buff_type == 0) {
    *(void **)(((char*)self + 0x34)) = pBuff;
    if (*(int *)(((char*)pBuff + 4)) != 0) {
      *(int *)(((char*)self + 0x2c)) = (int)pBuff + *(int *)(((char*)pBuff + 8));
    }
    *(unsigned int *)(((char*)self + 0x1c)) = 0x459c4000;
  }
  else {
    *(void **)(((char*)self + 0x38)) = pBuff;
  }
  return;

}
