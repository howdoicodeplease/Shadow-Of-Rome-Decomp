// Recovered from com_attack.cpp: com_attack_equip_exchange_sub
// at 0x1de1e0, 344 bytes.
// cVar1 must be unsigned (values reach 0xa4), and the switch cases are
// listed in reverse so 3.0 emits retail's a4,90,86,87 compare chain.

#ifndef RECOVERED_COM_ATTACK_EQUIP_EXCHANGE_SUB_CPP
#define RECOVERED_COM_ATTACK_EQUIP_EXCHANGE_SUB_CPP

extern "C" void retail_status_set__11classWEAPONFi(void*, int);
extern "C" void* retail_weapon_equip__14classCHARACTERFiiiiPA4_fi(void*, int, int, int, int, void*, int);
extern "C" void retail_se_call_setid_com__FUiUiUcUcPfUiScUc(int, int, int, int, void*, int, int, int);

class classCHARACTER;
class classWEAPON;
void com_attack_equip_exchange_sub(classCHARACTER* pCom, classWEAPON* pWep)
{

  unsigned char cVar1;
  int iVar2;
  
  iVar2 = -1;
  if (pWep != (void *)0x0) {
    if (*(unsigned char *)(((char*)pCom + 1)) == '\0') {
      if ((*(unsigned long *)(((char*)pCom + 0x448)) & 0xc0) != 0) {
        cVar1 = *(unsigned char *)(((char*)pWep + 2));
        switch (cVar1) {
        case 0x87: iVar2 = 0xc2; break;
        case 0x86: iVar2 = 0xc3; break;
        case 0x90: iVar2 = 0xc4; break;
        case 0xa4: iVar2 = 0xcf; break;
        }
      }
      retail_se_call_setid_com__FUiUiUcUcPfUiScUc((int)(0x1000600), (int)((unsigned int)pWep), (int)(*(unsigned char *)(((char*)pWep + 1))), (int)(*(unsigned char *)(((char*)pWep + 2))), (void*)((void *)(((char*)pWep + 0x90))), (int)(0), (int)(0), (int)(0));
    }
    else {
      retail_se_call_setid_com__FUiUiUcUcPfUiScUc((int)(0x1f000600), (int)((unsigned int)pWep), (int)(*(unsigned char *)(((char*)pWep + 1))), (int)(*(unsigned char *)(((char*)pWep + 2))), (void*)((void *)(((char*)pWep + 0x90))), (int)(0), (int)(0), (int)(0));
    }
    if (iVar2 < 0) {
      retail_status_set__11classWEAPONFi((void*)(pWep), (int)(2));
    }
    else {
      retail_weapon_equip__14classCHARACTERFiiiiPA4_fi((void*)(pCom), (int)(iVar2), (int)(0), (int)(0), (int)(10), (void*)0, (int)(-1));
      retail_status_set__11classWEAPONFi((void*)(pWep), (int)(0xd));
    }
    *(unsigned int *)(((char*)pCom + 0x550)) = 0;
  }
  return;

}

#endif
