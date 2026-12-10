extern unsigned char g_addr_55fd00[];
extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);

class classPLAYER;
class classSALVO_CHECK;
void Salvo_check_trg4c(classSALVO_CHECK* pSalvo, classPLAYER* pPl)
{

  if ((((*(unsigned int *)(((char*)pSalvo + 8)) & 2) == 0) && (*(int *)(((char*)pPl + 0x51c)) == 0)) &&
     (*(int *)(((char*)pPl + 0x520)) == 0)) {
    retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER((void*)((void*)(void*)g_addr_55fd00), (int)(0x4c), (void*)0);
  }
  return;

}
