extern unsigned char g_addr_4ecd50[];
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
typedef struct GAUGE_PARAM GAUGE_PARAM;

class classGAUGE {
public:
    void init(GAUGE_PARAM* pParam, int Org, int Max);
};

void classGAUGE::init(GAUGE_PARAM* pParam, int Org, int Max)
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  int iVar2;
  int iVar3;
  
  pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), (int)(1), (int)(0x12));
  *(void **)(((char*)self + 4)) = pvVar1;
  *(void **)self = pParam;
  *(int *)(((char*)self + 0x14)) = Org;
  *(int *)(((char*)self + 0x10)) = Org;
  *(int *)(((char*)self + 0x18)) = Max;
  *(unsigned char *)(((char*)self + 0x84)) = 0;
  *(unsigned char *)(((char*)self + 8)) = 1;
  *(unsigned char *)(((char*)self + 0x6b)) = 0;
  *(unsigned int *)(((char*)self + 0x80)) = 0;
  *(unsigned char *)(((char*)self + 0x68)) = 0xff;
  *(unsigned int *)(((char*)self + 0x38)) = 0;
  *(unsigned int *)(((char*)self + 0x44)) = 0;
  *(unsigned char *)(((char*)self + 0x69)) = 0xff;
  *(unsigned int *)(((char*)self + 0x3c)) = 0;
  *(unsigned int *)(((char*)self + 0x48)) = 0;
  *(unsigned char *)(((char*)self + 0x6a)) = 0xff;
  *(unsigned int *)(((char*)self + 0x40)) = 0;
  *(unsigned int *)(((char*)self + 0x4c)) = 0;
  iVar2 = 0;
  do {
    *(unsigned char *)((int)self + iVar2 + 0x6c) = 0;
    iVar3 = iVar2 + 5;
    *(unsigned char *)((int)self + iVar2 + 0x6d) = 0;
    *(unsigned char *)((int)self + iVar2 + 0x6e) = 0;
    *(unsigned char *)((int)self + iVar2 + 0x6f) = 0;
    *(unsigned char *)((int)self + iVar2 + 0x70) = 0;
    iVar2 = iVar3;
  } while (iVar3 < 10);
  *(unsigned char *)(((char*)self + 0x76)) = 0;
  *(unsigned char *)(((char*)self + 0x77)) = 0;
  *(unsigned int *)(((char*)self + 0x1c)) = 0x3f800000;
  *(unsigned char *)(((char*)self + 0x78)) = 0;
  *(unsigned char *)(((char*)self + 0x79)) = 1;
  return;

}
