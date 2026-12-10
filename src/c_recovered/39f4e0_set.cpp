extern "C" int ext_00125ba0(int, int, int);
extern "C" int retail_malloc__9classHEAPFUii(void*, int, int);
extern unsigned char DAT_004bd6c0;

class classIK_AREA {
public:
    void set(unsigned char* pBuf);
};

void classIK_AREA::set(unsigned char* pBuf)
{
  unsigned int uVar1;
  unsigned int uVar2;
  
  uVar2 = *(int *)pBuf * 0x18 + 8;
  uVar1 = retail_malloc__9classHEAPFUii((void*)(&DAT_004bd6c0), (int)(uVar2), (int)(0x10));
  *(unsigned int *)this = uVar1;
  if (uVar1 != 0) {
    ext_00125ba0((int)(*(unsigned int *)this), (int)(pBuf), (int)(uVar2));
  }
  return;

}
