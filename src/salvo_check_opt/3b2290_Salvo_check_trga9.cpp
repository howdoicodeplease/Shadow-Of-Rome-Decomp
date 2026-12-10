extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;
class classPLAYER;
class classEMNPC_CORE;

int Salvo_check_trga9(classSALVO_CHECK* pSalvo, classPLAYER* pPl, classEMNPC_CORE* pEm)
{
    if ((*(unsigned long *)(((char*)pEm + 0x30)) & 0x2000000000UL) != 0 &&
        *(unsigned char *)(((char*)pEm + 2)) == 0x0f &&
        (*(int *)(((char*)pEm + 0x47c)) != 0 || *(int *)(((char*)pEm + 0x480)) != 0) &&
        *(signed char *)(((char*)pEm + 0x77c)) == 0) {
        retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(0xa9), (void*)0);
    }
    return 0;
}
