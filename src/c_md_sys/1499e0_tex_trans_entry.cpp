// Recovered from c_md_sys.cpp: tex_trans_entry at 0x1499e0, 628 bytes.

#ifndef RECOVERED_TEX_TRANS_ENTRY_CPP
#define RECOVERED_TEX_TRANS_ENTRY_CPP

extern unsigned char g_addr_4ea168[];
extern unsigned char g_addr_4ea198[];
extern unsigned char g_addr_4ec4f0[];
extern unsigned char g_addr_4ecd50[];
extern "C" void* retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD(void*, int, void*);
extern "C" void retail_entry__17classDISPLAY_LISTFPvPvUi(void*, void*, void*, int);

class classMD_SYS {
public:
    void tex_trans_entry();
};

void classMD_SYS::tex_trans_entry()
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  void *pvStack_4;
  
  if ((*(unsigned int*)(unsigned int*)g_addr_4ea198 & 0x10000) == 0) {
    if ((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x8000) == 0) {
      if (((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x100000) != 0) &&
         (pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(4), (void*)(&pvStack_4)), pvVar1 != (void *)0x0)) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(2));
      }
      if (((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x80000) != 0) &&
         (pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(5), (void*)(&pvStack_4)), pvVar1 != (void *)0x0)) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(3));
      }
      if (((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x40000) != 0) &&
         (pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(6), (void*)(&pvStack_4)), pvVar1 != (void *)0x0)) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(6));
      }
      if (((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x20000) != 0) &&
         (pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(7), (void*)(&pvStack_4)), pvVar1 != (void *)0x0)) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(0xc));
      }
      if (((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x10000) != 0) &&
         (pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(8), (void*)(&pvStack_4)), pvVar1 != (void *)0x0)) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(0x10));
      }
    }
    if ((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x8000) != 0) {
      pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(9), (void*)(&pvStack_4));
      if (pvVar1 != (void *)0x0) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(0x10));
      }
      if (((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x80000) != 0) &&
         (pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(5), (void*)(&pvStack_4)), pvVar1 != (void *)0x0)) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(3));
      }
      if (((*(unsigned int*)(unsigned int*)g_addr_4ea168 & 0x10000) != 0) &&
         (pvVar1 = retail_make_frame_reload_packet__9classVRAMFUcPP5QWORD((void*)((void*)(void*)g_addr_4ecd50), (int)(8), (void*)(&pvStack_4)), pvVar1 != (void *)0x0)) {
        retail_entry__17classDISPLAY_LISTFPvPvUi((void*)((void*)(void*)g_addr_4ec4f0), (void*)(pvVar1), (void*)(pvStack_4), (int)(0x10));
      }
    }
  }
  return;

}

#endif
