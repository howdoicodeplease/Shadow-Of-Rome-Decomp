// Recovered from area0c5.cpp: area0c5_corvus_break_ck at 0x3986b0, 440 bytes.

#ifndef RECOVERED_AREA0C5_CORVUS_BREAK_CK_CPP
#define RECOVERED_AREA0C5_CORVUS_BREAK_CK_CPP

extern unsigned char g_addr_4be2e8[];
extern unsigned char g_addr_4e8080[];
extern unsigned char g_addr_55223c[];
extern unsigned char g_addr_552240[];
extern unsigned int g_event_flags[];
extern "C" void* retail_act_atr_check__12classACT_ATRFUcUcUcUc(void*, unsigned char, unsigned char, unsigned char, unsigned char);

int area0c5_corvus_break_ck(unsigned char act_sce_no, unsigned int eve_flag_id)
{

  void *pvVar1;
  unsigned int *puVar2;
  int iVar3;
  
  iVar3 = 0;
  pvVar1 = retail_act_atr_check__12classACT_ATRFUcUcUcUc((void*)((void*)(void*)g_addr_4e8080), (int)(0), (int)(5), act_sce_no, (int)(0xff));
  if (pvVar1 != (void *)0x0) {
    iVar3 = -1;
    puVar2 = (unsigned int*)(g_event_flags + (eve_flag_id >> 5));
    *puVar2 = *puVar2 | 1 << (eve_flag_id & 0x1f);
    if (pvVar1 != (void *)0x0) {
      *(unsigned short *)(((char*)pvVar1 + 4)) = *(unsigned short *)(((char*)pvVar1 + 4)) | 2;
    }
  }
  if (*(unsigned short*)(unsigned short*)g_addr_4be2e8 == 0xc5) {
    if ((*(unsigned int*)(unsigned int*)g_addr_55223c & 0x40000000) != 0) {
      *(unsigned int*)(unsigned int*)g_addr_552240 = *(unsigned int*)(unsigned int*)g_addr_552240 | 0x80;
    }
    if ((*(unsigned int*)(unsigned int*)g_addr_55223c & 0x4000000) != 0) {
      *(unsigned int*)(unsigned int*)g_addr_552240 = *(unsigned int*)(unsigned int*)g_addr_552240 & 0xffffff7f;
    }
  }
  else if (*(unsigned short*)(unsigned short*)g_addr_4be2e8 == 199) {
    if ((*(unsigned int*)(unsigned int*)g_addr_55223c & 0x80000000) != 0) {
      *(unsigned int*)(unsigned int*)g_addr_552240 = *(unsigned int*)(unsigned int*)g_addr_552240 | 0x80;
    }
    if ((*(unsigned int*)(unsigned int*)g_addr_552240 & 1) != 0) {
      *(unsigned int*)(unsigned int*)g_addr_552240 = *(unsigned int*)(unsigned int*)g_addr_552240 | 0x100;
    }
    if ((*(unsigned int*)(unsigned int*)g_addr_55223c & 0x8000000) != 0) {
      *(unsigned int*)(unsigned int*)g_addr_552240 = *(unsigned int*)(unsigned int*)g_addr_552240 & 0xffffff7f;
    }
    if ((*(unsigned int*)(unsigned int*)g_addr_55223c & 0x10000000) != 0) {
      *(unsigned int*)(unsigned int*)g_addr_552240 = *(unsigned int*)(unsigned int*)g_addr_552240 & 0xfffffeff;
    }
  }
  return iVar3;

}

#endif
