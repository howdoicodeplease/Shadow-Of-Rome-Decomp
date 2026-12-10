extern unsigned char g_addr_4ecd50[];
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern "C" int retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);

class classSUB_TASK {
public:
    void data_load();
};

void classSUB_TASK::data_load()
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  
  pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), (int)(8), (int)(0x223));
  if (pvVar1 != (void *)0x0) {
    retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE((void*)((void *)(((char*)self + 8))), (void*)(pvVar1));
  }
  return;

}
