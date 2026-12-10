extern "C" int ext_00125ba0(int, int, int);

class classEFC_COLOR {
public:
    int data_set(unsigned char* pBuf);
};

int classEFC_COLOR::data_set(unsigned char* pBuf)
{
    unsigned int* self = (unsigned int*)this;

  ext_00125ba0((int)(self), (int)(pBuf), (int)(0x134));
  return 1;

}
