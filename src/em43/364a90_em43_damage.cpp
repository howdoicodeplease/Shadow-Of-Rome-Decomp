extern "C" int retail_com_damage_move__14classCHARACTERFv(void*);
extern "C" void retail_frame_add_set__18classMOTION_SPLINEFiUi(void*, int, int);
extern "C" void retail_damage_quit__15classEMNPC_COREFi(void*, int);

class classEMNPC_EX;
void em43_damage(classEMNPC_EX* pEm)
{

  int iVar1;
  
  iVar1 = retail_com_damage_move__14classCHARACTERFv((void*)(pEm));
  if (iVar1 != 0) {
    retail_frame_add_set__18classMOTION_SPLINEFiUi((void*)(*(void **)(((char*)pEm + 0x21c))), (int)(0), (int)(0));
    *(unsigned char *)(((char*)pEm + 0x4cd)) = 1;
    *(unsigned char *)(((char*)pEm + 0x4c9)) = 0;
    retail_damage_quit__15classEMNPC_COREFi((void*)(pEm), (int)(0));
    *(unsigned char *)(((char*)pEm + 0x4c8)) = 1;
  }
  return;

}
