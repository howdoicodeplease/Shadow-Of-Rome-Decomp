// Recovered from c_wp_change.cpp: equip_ex_armor at 0x318a20, 296 bytes.

#ifndef RECOVERED_EQUIP_EX_ARMOR_CPP
#define RECOVERED_EQUIP_EX_ARMOR_CPP

extern unsigned char g_addr_453140[];
extern unsigned char g_addr_453168[];
extern unsigned char g_addr_453190[];
extern unsigned char g_addr_4531e0[];
extern unsigned char g_addr_453208[];
extern unsigned char g_addr_4be338[];
extern unsigned char g_addr_4be384[];
extern unsigned char g_addr_4be386[];
extern unsigned char g_addr_4be38a[];
extern unsigned char g_addr_4be38c[];
extern unsigned char g_addr_4be38e[];
extern unsigned char g_addr_4be392[];
extern unsigned char g_addr_4be3a4[];
extern unsigned char g_addr_4be3a6[];
extern unsigned char g_addr_4be3aa[];
extern unsigned char g_addr_55223c[];
extern unsigned char g_addr_5528c1[];
class classWP_CHANGE {
public:
    unsigned char equip_ex_armor();
};

unsigned char classWP_CHANGE::equip_ex_armor()
{
    unsigned int* self = (unsigned int*)this;

  unsigned char bVar1;
  
  bVar1 = 0;
  if (!((*(unsigned int*)(unsigned int*)g_addr_55223c & 0x10000) == 0)) {
    bVar1 = 2;
  } else {
    if ((*(unsigned int*)(unsigned int*)g_addr_55223c & 0x4000) != 0) {
      bVar1 = 1;
    }
  }
  if (g_addr_5528c1[0] == '\0') {
    if (bVar1 == 1) {
      *(unsigned short*)g_addr_4be3a6 = 0;
      *(unsigned short*)g_addr_4be338 = 4;
      *(unsigned short*)g_addr_4be3a4 = 0x74;
      *(unsigned short*)g_addr_4be384 = 0x70;
      *(unsigned short*)g_addr_4be386 = 0;
      *(unsigned short*)g_addr_4be3aa = *(short*)g_addr_4531e0;
      *(unsigned short*)g_addr_4be38a = *(short*)g_addr_453140;
    }
    else if (bVar1 == 2) {
      *(unsigned short*)g_addr_4be3a6 = 0;
      *(unsigned short*)g_addr_4be338 = 5;
      *(unsigned short*)g_addr_4be3a4 = 0x75;
      *(unsigned short*)g_addr_4be384 = 0x71;
      *(unsigned short*)g_addr_4be38c = 0x72;
      *(unsigned short*)g_addr_4be386 = 0;
      *(unsigned short*)g_addr_4be38e = 0;
      *(unsigned short*)g_addr_4be3aa = *(short*)g_addr_453208;
      *(unsigned short*)g_addr_4be38a = *(short*)g_addr_453168;
      *(unsigned short*)g_addr_4be392 = *(short*)g_addr_453190;
    }
  }
  return bVar1;

}

#endif
