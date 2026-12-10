// Recovered from c_config.cpp: restore at 0x2fafa0, 180 bytes.

#ifndef RECOVERED_RESTORE_CPP
#define RECOVERED_RESTORE_CPP

extern unsigned char g_addr_4be304[];
extern unsigned char g_addr_551400[];
extern unsigned char g_addr_551403[];
extern unsigned char g_addr_551405[];
extern unsigned char g_addr_551406[];
extern unsigned char g_addr_551407[];
extern unsigned char g_addr_551408[];
extern unsigned char g_addr_551409[];
extern unsigned char g_addr_55140a[];
extern unsigned char g_addr_55140b[];
extern unsigned char g_addr_55140c[];
extern unsigned char g_addr_55140d[];
extern unsigned char g_addr_55140f[];
extern unsigned char g_addr_551411[];
extern unsigned char g_addr_551412[];
extern "C" void retail_config_update__15classCONFIGDATAFv(void*);

class classCONFIG {
public:
    void restore();
};

void classCONFIG::restore()
{
    unsigned int* self = (unsigned int*)this;

  g_addr_551405[0] = *(signed char *)(((char*)self + 0x1c));
  g_addr_551406[0] = *(signed char *)(((char*)self + 0x1d));
  g_addr_55140f[0] = *(unsigned char *)(((char*)self + 0x20));
  g_addr_551407[0] = *(unsigned char *)(((char*)self + 0x21));
  g_addr_551408[0] = *(unsigned char *)(((char*)self + 0x22));
  g_addr_551409[0] = *(unsigned char *)(((char*)self + 0x23));
  g_addr_55140a[0] = *(unsigned char *)(((char*)self + 0x24));
  g_addr_55140b[0] = *(unsigned char *)(((char*)self + 0x25));
  g_addr_55140c[0] = *(unsigned char *)(((char*)self + 0x26));
  g_addr_55140d[0] = *(unsigned char *)(((char*)self + 0x27));
  g_addr_551403[0] = *(unsigned char *)(((char*)self + 0x28));
  g_addr_4be304[0] = *(unsigned char *)(((char*)self + 0x29));
  g_addr_551411[0] = *(unsigned char *)(((char*)self + 0x2a));
  g_addr_551412[0] = *(unsigned char *)(((char*)self + 0x2b));
  retail_config_update__15classCONFIGDATAFv((void*)((void*)(void*)g_addr_551400));
  return;

}

#endif
