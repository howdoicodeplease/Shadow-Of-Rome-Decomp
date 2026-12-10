extern "C" void retail_com_attack_init__14classCHARACTERFiii(void*, int, int, int);
extern "C" void retail_thread_mask__16classEM_CTRLCODEFi(void*, int);

class classEMNPC_EX;
class classEM_CONTROLLER;
void Human_wep_hand_init(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, int type)
{

  retail_com_attack_init__14classCHARACTERFiii((void*)(pEm), (int)(0x1f), (int)(type), (int)(0));
  retail_thread_mask__16classEM_CTRLCODEFi((void*)(pCtrl), (int)(0));
  return;

}
