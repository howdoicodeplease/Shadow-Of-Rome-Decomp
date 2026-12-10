// Recovered from pl_common.cpp: Pl_move_burn at 0x164dd0, 228 bytes.
// The state machine is a two-case switch; the vtable dispatch needs a real
// virtual call at slot 2 so 3.0 loads t9 instead of v0.

#ifndef RECOVERED_PL_MOVE_BURN_CPP
#define RECOVERED_PL_MOVE_BURN_CPP

extern unsigned char g_addr_5233a4[];
extern "C" int retail_com_wep_ex_motion_calc__14classCHARACTERFi(void*, int);
extern "C" void retail_com_wep_ex_motion_set__14classCHARACTERFii(void*, int, int);
extern "C" void retail_se_call__FUiUiPfUiScUc(int, int, void*, int, int, int);

class classPLAYER;
class classBURN_VT {
public:
    virtual void slot0();
    virtual void slot1();
    virtual int slot2(int, int);
};
unsigned int Pl_move_burn(classPLAYER* pPl)
{

  int iVar1;
  
  *(unsigned int*)(unsigned int*)g_addr_5233a4 = 0x10;
  unsigned char state = *(unsigned char *)(((char*)pPl + 0x16));
  switch (state) {
  case 0:
    iVar1 = retail_com_wep_ex_motion_calc__14classCHARACTERFi((void*)(pPl), (int)(0));
    retail_com_wep_ex_motion_set__14classCHARACTERFii((void*)(pPl), (int)(iVar1), (int)(0));
    ((classBURN_VT *)*(int **)(((char*)pPl + 0x21c)))->slot2(0xad9, 0x40);
    if (((*(unsigned long *)(((char*)pPl + 0x448)) & 0xc0) != 0) &&
       ((*(unsigned long *)(((char*)pPl + 0x38)) & 0x40) == 0)) {
      retail_se_call__FUiUiPfUiScUc((int)(0xb10050d), (int)((unsigned int)pPl), (void*)((void *)(((char*)pPl + 0x90))), (int)(0), (int)(0), (int)(0));
    }
    *(unsigned char *)(((char*)pPl + 0x16)) = *(unsigned char *)(((char*)pPl + 0x16)) + 1;
    break;
  case 1:
    break;
  }
  *(unsigned long *)(((char*)pPl + 0x20)) = *(unsigned long *)(((char*)pPl + 0x20)) | 1;
  *(unsigned long *)(((char*)pPl + 0x30)) = *(unsigned long *)(((char*)pPl + 0x30)) | 0x40;
  return 0;

}

#endif
