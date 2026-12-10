extern "C" void retail_work_pos_set__12classADJ_OBJFv(void*);
extern "C" void retail_prepare__12classADJ_OBJFv(void*);

class classCTRL;
void ctrl04_move_main(classCTRL* pCtrl)
{
  unsigned char* pCtrl_bytes = (unsigned char*)pCtrl;

  retail_prepare__12classADJ_OBJFv((void*)((void *)((pCtrl_bytes + 0x280))));
  retail_work_pos_set__12classADJ_OBJFv((void*)((void *)((pCtrl_bytes + 0x280))));
  return;

}
