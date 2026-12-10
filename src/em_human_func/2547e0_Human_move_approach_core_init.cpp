extern "C" int retail_route_search_start__15classEM_SHARINGFiPfiPf(void*, int, void*, int, void*);

class classEMNPC_EX;
class classEM_CONTROLLER;
int Human_move_approach_core_init(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl, float* dst_pos, int dst_area)
{

  if (*(void **)(((char*)pCtrl + 0x648)) != (void *)0x0) {
    retail_route_search_start__15classEM_SHARINGFiPfiPf((void*)(*(void **)(((char*)pCtrl + 0x648))), (int)(-1), (void*)((void *)(((char*)pEm + 0x90))), (int)(dst_area), (void*)(dst_pos));
  }
  return 1;

}
