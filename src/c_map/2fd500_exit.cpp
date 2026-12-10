// Recovered from c_map.cpp: exit at 0x2fd500, 272 bytes.

#ifndef RECOVERED_EXIT_CPP
#define RECOVERED_EXIT_CPP

extern unsigned char g_addr_4e69e0[];
extern unsigned char g_addr_4ea168[];
extern unsigned char g_addr_4ea16c[];
extern unsigned char g_addr_4ea184[];
extern unsigned char g_addr_4ea188[];
extern unsigned char g_addr_4ea18c[];
extern unsigned char g_addr_4ea190[];
extern unsigned char g_addr_4ea194[];
extern unsigned char g_addr_4ecd50[];
extern "C" void retail_frame_free__9classVRAMFUc(void*, int);
extern "C" void retail_frame_init__9classVRAMFUc(void*, int);
extern "C" void* retail_get_pl_work_adr__13classWORK_MANFiPA4_f(void*, int, void*);
extern "C" void retail_aux_control_end__14classCHARACTERFi(void*, int);

class classMAP {
public:
    void exit();
};

void classMAP::exit()
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  
  *(unsigned int*)(unsigned int*)g_addr_4ea168 = *(unsigned int*)(unsigned int*)g_addr_4ea168 & 0xfffeffff;
  retail_frame_free__9classVRAMFUc((void*)((void*)(void*)g_addr_4ecd50), (int)(8));
  retail_frame_init__9classVRAMFUc((void*)((void*)(void*)g_addr_4ecd50), (int)(8));
  *(unsigned int*)(unsigned int*)g_addr_4ea16c = *(unsigned int *)(((char*)self + 0x24));
  pvVar1 = retail_get_pl_work_adr__13classWORK_MANFiPA4_f((void*)((void*)(void*)g_addr_4e69e0), (int)(0), (void*)0);
  if (pvVar1 != (void *)0x0) {
    if (*(unsigned char *)(((char*)self + 0xe)) != '\0') {
      *(unsigned long *)(((char*)pvVar1 + 0x20)) = *(unsigned long *)(((char*)pvVar1 + 0x20)) | 0x20000000000000;
    }
    if (*(int *)(((char*)pvVar1 + 0x584)) == 0) {
      retail_aux_control_end__14classCHARACTERFi((void*)(pvVar1), (int)(0));
    }
    *(unsigned int*)(unsigned int*)g_addr_4ea188 = *(unsigned int*)(unsigned int*)g_addr_4ea188 & 0xf7ffffff;
    *(unsigned int*)(unsigned int*)g_addr_4ea184 = *(unsigned int*)(unsigned int*)g_addr_4ea190 | (*(unsigned int*)(unsigned int*)g_addr_4ea188 | *(unsigned int*)(unsigned int*)g_addr_4ea18c) | *(unsigned int*)(unsigned int*)g_addr_4ea194;
  }
  return;

}

#endif
