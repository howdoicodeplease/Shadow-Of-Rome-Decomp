extern "C" void retail_parts_disp_change__10classMODELFii(void*, int, int);

class classEMNPC_EX;
void npc01_model_ctrl(classEMNPC_EX* pNpc)
{

  if (*(int *)(((char*)pNpc + 0x544)) != 0) {
    retail_parts_disp_change__10classMODELFii((void*)((void *)(((char*)pNpc + 0x50))), (int)(1), (int)(9));
  }
  else {
    retail_parts_disp_change__10classMODELFii((void*)((void *)(((char*)pNpc + 0x50))), (int)(0), (int)(9));
  }
  return;

}
