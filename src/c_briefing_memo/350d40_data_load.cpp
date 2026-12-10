extern unsigned char g_addr_4ecd50[];
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern "C" int retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);

class classBRIEFING_MEMO {
public:
    void data_load();
};

void classBRIEFING_MEMO::data_load()
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  
  if (*(int *)(((char*)self + 0x14)) != 0) {
    pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), (int)(1), (int)(0x12));
    retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE((void*)((void *)(((char*)self + 0x18))), (void*)(pvVar1));
  }
  return;

}
