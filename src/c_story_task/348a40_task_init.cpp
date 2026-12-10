// Recovered from c_story_task.cpp: task_init at 0x348a40, 396 bytes.

#ifndef RECOVERED_TASK_INIT_CPP
#define RECOVERED_TASK_INIT_CPP

extern unsigned short g_addr_4a15d0[];
extern unsigned char g_addr_4be300[];
extern unsigned char g_addr_4bf9c0[];
extern unsigned char g_addr_4ea14b[];
extern unsigned char g_addr_4ecd50[];
extern unsigned char g_addr_4f0830[];
extern unsigned char g_addr_503b40[];
extern unsigned char g_addr_504cc0[];
extern unsigned char g_addr_568840[];
extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern "C" void retail_frame_free__9classVRAMFUc(void*, int);
extern "C" void retail_frame_init__9classVRAMFUc(void*, int);
extern "C" void retail_demo_data_load__13classRESOURCEFUcUc(void*, int, int);
extern "C" void retail_init__13classRESOURCEFUc(void*, int);
extern "C" void retail_Clear_mem__FPUiPUi(void*, void*);
extern "C" int retail_init__12classMESSAGEFUcUi(void*, int, int);
extern "C" int retail_fade_in__14classFADE_TASKFUsUiUiUcUi(void*, int, int, int, int, int);
extern "C" void retail_init__11classSNDSYSFUi(void*, int);
extern "C" int retail_init__12classANM_SPRFv(void*);
extern "C" void retail_reset__12classEFFANIMFv(void*);

class classSTORY_TASK {
public:
    void task_init();
};

void classSTORY_TASK::task_init()
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  
  retail_Clear_mem__FPUiPUi((void*)(self), (void*)((void *)(((char*)self + 0xfe4))));
  *(unsigned char *)self = 1;
  retail_init__12classANM_SPRFv((void*)((void *)(((char*)self + 0x18))));
  *(unsigned int *)(((char*)self + 0xfd4)) = 0xffffffff;
  *(unsigned int *)(((char*)self + 0xfd8)) = 0xffffffff;
  *(unsigned int *)(((char*)self + 0xfdc)) = 0xffffffff;
  *(unsigned int *)(((char*)self + 0xfe0)) = 0xffffffff;
  *(unsigned char *)(((char*)self + 4)) = 0;
  g_addr_4ea14b[0] = 0;
  retail_init__12classMESSAGEFUcUi((void*)((void*)(void*)g_addr_4f0830), (int)(1), (int)(3));
  retail_init__13classRESOURCEFUc((void*)((void*)(void*)g_addr_4bf9c0), (int)(1));
  retail_frame_free__9classVRAMFUc((void*)((void*)(void*)g_addr_4ecd50), (int)(3));
  retail_frame_init__9classVRAMFUc((void*)((void*)(void*)g_addr_4ecd50), (int)(3));
  retail_init__11classSNDSYSFUi((void*)((void*)(void*)g_addr_504cc0), (int)(4));
  retail_demo_data_load__13classRESOURCEFUcUc((void*)((void*)(void*)g_addr_4bf9c0), (int)(4), (int)(*(unsigned char*)(unsigned char*)g_addr_4be300));
  if (g_addr_4a15d0[(char)*g_addr_4be300] != 0) {
    retail_demo_data_load__13classRESOURCEFUcUc((void*)((void*)(void*)g_addr_4bf9c0), (int)(5), (int)(0));
  }
  pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), (int)(3), (int)(0x7010));
  *(void **)(((char*)self + 8)) = pvVar1;
  pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), (int)(3), (int)(0x910));
  *(void **)(((char*)self + 0xc)) = pvVar1;
  pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), (int)(3), (int)(0x7210));
  *(void **)(((char*)self + 0x10)) = pvVar1;
  pvVar1 = retail_get_tex_handle__9classVRAMFUcUi((void*)((void*)(void*)g_addr_4ecd50), (int)(3), (int)(0xa10));
  *(void **)(((char*)self + 0x14)) = pvVar1;
  *(unsigned int *)(((char*)self + 0xfcc)) = 0;
  retail_fade_in__14classFADE_TASKFUsUiUiUcUi((void*)((void*)(void*)g_addr_503b40), (int)(0x3c), (int)(0), (int)(0), (int)(0xff), (int)(0xfffffd));
  retail_reset__12classEFFANIMFv((void*)((void*)(void*)g_addr_568840));
  return;

}

#endif
