extern unsigned char g_addr_4e69e0[];
extern "C" void* retail_malloc__13classWORK_MANFUiUiUiUi(void*, int, int, int, int);

class classCTRL;
classCTRL* Virtual_wall_set_ex(int type, int attr_type, float pos_x, float pos_y, float pos_z, short dir, float size_x, float size_y, float size_z, int arg0)
{

  int iVar1;
  void *pvVar2;
  
  pvVar2 = retail_malloc__13classWORK_MANFUiUiUiUi((void*)((void*)(void*)g_addr_4e69e0), (int)(0xc), (int)(3), (int)(0), (int)(type));
  if (pvVar2 == (void *)0x0) {
    pvVar2 = (void*)((void *)0x0);
  }
  else {
    iVar1 = *(int *)(((char*)pvVar2 + 0x3a4));
    *(float *)(((char*)pvVar2 + 0x90)) = pos_x;
    *(float *)(((char*)pvVar2 + 0x94)) = pos_y;
    *(float *)(((char*)pvVar2 + 0x98)) = pos_z;
    *(unsigned int *)(((char*)pvVar2 + 0x9c)) = 0x3f800000;
    *(short *)(((char*)pvVar2 + 0xb2)) = dir;
    *(unsigned char *)(((char*)pvVar2 + 0x18)) = 0;
    *(float *)(iVar1 + 0xc) = size_x;
    *(float *)(iVar1 + 0x10) = size_y;
    *(float *)(iVar1 + 0x14) = size_z;
    *(int *)(iVar1 + 0x18) = arg0;
  }
  if (pvVar2 != (void *)0x0) {
    *(char *)(((char*)pvVar2 + 0x18)) = (char)attr_type;
  }
  return (classCTRL*)pvVar2;

}
