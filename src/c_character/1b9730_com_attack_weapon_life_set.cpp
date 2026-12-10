// Recovered from c_character.cpp: com_attack_weapon_life_set at 0x1b9730, 136 bytes.

#ifndef RECOVERED_COM_ATTACK_WEAPON_LIFE_SET_CPP
#define RECOVERED_COM_ATTACK_WEAPON_LIFE_SET_CPP

extern unsigned char g_addr_451fc8[];
extern "C" int retail_life_set__11classWEAPONFii(void*, int, int);

class classWEAPON;
class classCHARACTER {
public:
    int com_attack_weapon_life_set(classWEAPON* pWep, unsigned long attr, int dmg, int flag);
};

int classCHARACTER::com_attack_weapon_life_set(classWEAPON* pWep, unsigned long attr, int dmg, int flag)
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  
  if ((attr & 0x200000000000000) != 0) {
    dmg /= 2;
  }
  if (flag == 0) {
    dmg = (dmg * *(short *)((unsigned char*)g_addr_451fc8 + (unsigned int)*(unsigned char *)(((char*)pWep + 2)) * 0x28)) / 100
    ;
  }
  iVar1 = retail_life_set__11classWEAPONFii((void*)(pWep), (int)(0), (int)(-dmg));
  return iVar1;

}

#endif
