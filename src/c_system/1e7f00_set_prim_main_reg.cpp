// Recovered from c_system.cpp: set_prim_main_reg at 0x1e7f00, 440 bytes.

#ifndef RECOVERED_SET_PRIM_MAIN_REG_CPP
#define RECOVERED_SET_PRIM_MAIN_REG_CPP

extern unsigned char g_addr_4f07f0[];
extern "C" void retail_entry__12classPRIM_OTFPvUi(void*, void*, int);

class classSYSTEM {
public:
    void set_prim_main_reg();
};

void classSYSTEM::set_prim_main_reg()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  
  puVar1 = *(unsigned int **)(((char*)self + 0x2128));
  if (puVar1 != (unsigned int *)0x0) {
    *puVar1 = 0x80000000;
    puVar1[1] = 0x4100047;
    *(unsigned long *)(puVar1 + 2) = 0x517fd;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1), (int)(0));
    puVar1[4] = 0x80000000;
    puVar1[5] = 0x4100014;
    *(unsigned long *)(puVar1 + 6) = 0x61;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1 + 4), (int)(0));
    puVar1[8] = 0x80000000;
    puVar1[9] = 0x410004e;
    *(unsigned long *)(puVar1 + 10) = 0x310000b0;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1 + 8), (int)(0));
    puVar1[0xc] = 0x80000000;
    puVar1[0xd] = 0x4100008;
    *(unsigned long *)(puVar1 + 0xe) = 5;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1 + 0xc), (int)(0));
    puVar1[0x10] = 0x80000000;
    puVar1[0x11] = 0x4100048;
    *(unsigned long *)(puVar1 + 0x12) = 0x5020b;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1 + 0x10), (int)(0));
    puVar1[0x14] = 0x80000000;
    puVar1[0x15] = 0x4100015;
    *(unsigned long *)(puVar1 + 0x16) = 0x61;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1 + 0x14), (int)(0));
    puVar1[0x18] = 0x80000000;
    puVar1[0x19] = 0x410004f;
    *(unsigned long *)(puVar1 + 0x1a) = 0x310000b0;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1 + 0x18), (int)(0));
    puVar1[0x1c] = 0x80000000;
    puVar1[0x1d] = 0x4100009;
    *(unsigned long *)(puVar1 + 0x1e) = 5;
    retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f07f0), (void*)(puVar1 + 0x1c), (int)(0));
  }
  return;

}

#endif
