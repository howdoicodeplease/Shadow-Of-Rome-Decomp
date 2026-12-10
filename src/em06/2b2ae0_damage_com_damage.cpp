extern "C" int retail_com_damage_move__14classCHARACTERFv(void*);
extern "C" void retail_damage_quit__15classEMNPC_COREFi(void*, int);

class classEMNPC_EX;
void damage_com_damage(classEMNPC_EX* pEm)
{

  int iVar1;
  
  iVar1 = retail_com_damage_move__14classCHARACTERFv((void*)(pEm));
  if (iVar1 != 0) {
    *(unsigned char *)(((char*)pEm + 0x4cd)) = 0;
    retail_damage_quit__15classEMNPC_COREFi((void*)(pEm), (int)(1));
  }
  return;

}
