// Recovered from c_credit_task.cpp: classCREDIT_TASK::task_init at 0x3f84a0,
// 280 bytes. The absolute resource block is a literal 0x1c12000, not a
// linker symbol: retail materializes it with lui/ori.

#ifndef RECOVERED_CREDIT_TASK_INIT_CPP
#define RECOVERED_CREDIT_TASK_INIT_CPP

extern unsigned char DAT_004bd6c0[];
extern unsigned char DAT_004bf9c0[];
extern unsigned char DAT_004e69e0[];
extern unsigned char DAT_004ea16c[];
extern unsigned char DAT_004ecd50[];
extern unsigned char DAT_00547280[];
extern unsigned char DAT_00564980[];
extern unsigned char DAT_00568840[];
extern "C" int malloc__9classHEAPFUii(void*, int, int);
extern "C" void init__9classHEAPFPvUi(void*, void*, int);
extern "C" void* get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern "C" void frame_free__9classVRAMFUc(void*, int);
extern "C" void frame_init__9classVRAMFUc(void*, int);
extern "C" void demo_data_load__13classRESOURCEFUcUc(void*, int, int);
extern "C" void init__13classRESOURCEFUc(void*, int);
extern "C" void init__13classWORK_MANFv(void*);
extern "C" void init__11classSCREFCFv(void*);
extern "C" int tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);
extern "C" int init__12classANM_SPRFv(void*);
extern "C" void init__11classSHADOWFv(void*);
extern "C" void reset__12classEFFANIMFv(void*);

class classCREDIT_TASK {
public:
    void task_init();
};

void classCREDIT_TASK::task_init()
{
    unsigned char* self = (unsigned char*)this;

  unsigned int uVar1;
  void *pvVar2;
  
  self[0] = 1;
  self[1] = 0;
  init__13classRESOURCEFUc((void*)((void*)(void*)DAT_004bf9c0), (int)(1));
  init__9classHEAPFPvUi((void*)((void*)(void*)DAT_004bd6c0), (void*)0x1c12000, (int)(0x3c9800));
  init__13classWORK_MANFv((void*)((void*)(void*)DAT_004e69e0));
  *(unsigned int*)DAT_004ea16c = 0;
  uVar1 = malloc__9classHEAPFUii((void*)((void*)(void*)DAT_004bd6c0), (int)(0xfac), (int)(0x10));
  *(unsigned int *)(self + 0x28c) = uVar1;
  if (*(void **)(self + 0x28c) == (void *)0x0) {
    self[0] = 2;
  }
  else {
    init__12classANM_SPRFv((void *)(*(void **)(self + 0x28c)));
    frame_free__9classVRAMFUc((void*)((void*)(void*)DAT_004ecd50), (int)(3));
    frame_init__9classVRAMFUc((void*)((void*)(void*)DAT_004ecd50), (int)(3));
    init__11classSCREFCFv((void*)((void*)(void*)DAT_00547280));
    init__11classSHADOWFv((void*)((void*)(void*)DAT_00564980));
    reset__12classEFFANIMFv((void*)((void*)(void*)DAT_00568840));
    demo_data_load__13classRESOURCEFUcUc((void*)((void*)(void*)DAT_004bf9c0), (int)(0xb), (int)(0));
    pvVar2 = get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)DAT_004ecd50), (int)(3), (int)(0xf23));
    tex_data_set__12classANM_SPRFP15classTEX_HANDLE((void*)(*(void **)(((char*)self + 0x28c))), (void*)(pvVar2));
  }
  return;

}
#endif
