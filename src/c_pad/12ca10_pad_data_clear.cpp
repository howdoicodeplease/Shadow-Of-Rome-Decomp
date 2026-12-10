extern "C" int ext_00125d58(int, int, int);
typedef struct PAD_CUSTOM PAD_CUSTOM;
typedef struct PAD_DATA PAD_DATA;

class classPAD {
public:
    void pad_data_clear(PAD_DATA* pData, PAD_CUSTOM* pCustom);
};

void classPAD::pad_data_clear(PAD_DATA* pData, PAD_CUSTOM* pCustom)
{
    unsigned int* self = (unsigned int*)this;

  ext_00125d58((int)(pData), (int)(0), (int)(0x24));
  ext_00125d58((int)(pCustom), (int)(0), (int)(0x14));
  *(unsigned char *)(((char*)pData + 0x14)) = 0x80;
  *(unsigned char *)(((char*)pData + 0x15)) = 0x80;
  *(unsigned char *)(((char*)pData + 0x16)) = 0x80;
  *(unsigned char *)(((char*)pData + 0x17)) = 0x80;
  return;

}
