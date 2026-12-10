// Recovered from c_title_task.cpp: cap_logo_trans at 0x13d940, 296 bytes.

#ifndef RECOVERED_CAP_LOGO_TRANS_CPP
#define RECOVERED_CAP_LOGO_TRANS_CPP

extern unsigned char g_addr_4ecd3c[];
extern unsigned char g_addr_4f0800[];
extern "C" void retail_entry__12classPRIM_OTFPvUi(void*, void*, int);
extern "C" int retail_spr_gp_disp__12classANM_SPRFUiUiiiiiUiiiUs(void*, int, int, int, int, int, int, int, int, int, int);

class classTITLE_TASK {
public:
    void cap_logo_trans(unsigned int type);
};

void classTITLE_TASK::cap_logo_trans(unsigned int type)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  
  if (type == 0) {
    retail_spr_gp_disp__12classANM_SPRFUiUiiiiiUiiiUs((void*)(*(void **)(((char*)self + 8))), (int)(0), (int)(0), (int)(0), (int)(0), (int)(0xfffff9), (int)(3), (int)(0x80808080), (int)(0x100), (int)(0x100), (int)(0));
  }
  else {
    retail_spr_gp_disp__12classANM_SPRFUiUiiiiiUiiiUs((void*)(*(void **)(((char*)self + 8))), (int)(1), (int)(0), (int)(0), (int)(0), (int)(0xfffff9), (int)(3), (int)(0x80808080), (int)(0x100), (int)(0x100), (int)(0));
  }
  puVar1 = *(unsigned int **)(unsigned int **)g_addr_4ecd3c;
  **(unsigned int **)(unsigned int **)g_addr_4ecd3c = 0x80000000;
  puVar1[1] = 0x14180006;
  puVar1[1] = puVar1[1] | 0x40000;
  *(unsigned char *)(((char*)puVar1 + 0xf)) = 0x80;
  puVar1[2] = 0x80000000;
  puVar1[4] = 0x79007000;
  puVar1[5] = 0xfffff8;
  puVar1[6] = 0x87009000;
  puVar1[7] = 0xfffff8;
  retail_entry__12classPRIM_OTFPvUi((void*)((void*)(void*)g_addr_4f0800), (void*)(puVar1), (int)(0));
  *(unsigned int **)(unsigned int **)g_addr_4ecd3c = puVar1 + 8;
  return;

}

#endif
