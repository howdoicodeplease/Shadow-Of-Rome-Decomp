extern "C" int CreateSema(void*);

class classTASK {
public:
    void init();
};

void classTASK::init()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  
  *(unsigned char *)(((char*)self + 4)) = 0;
  *(unsigned char *)(((char*)self + 0x44)) = 0;
  *(unsigned char *)(((char*)self + 0x84)) = 0;
  *(unsigned char *)(((char*)self + 0xc4)) = 0;
  *(unsigned char *)(((char*)self + 0x104)) = 0;
  *(unsigned char *)(((char*)self + 0x144)) = 0;
  *(unsigned int *)(((char*)self + 0x188)) = 1;
  *(unsigned int *)(((char*)self + 0x18c)) = 0;
  uVar1 = CreateSema((void*)(((char*)self + 0x184)));
  *(unsigned int *)(((char*)self + 0x19c)) = uVar1;
  return;

}
