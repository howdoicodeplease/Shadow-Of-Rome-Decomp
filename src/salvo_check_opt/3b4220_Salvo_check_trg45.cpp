extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern "C" int retail_domino_count_check__16classSALVO_CHECKFv(void*);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;
class classPLAYER;
class classEMNPC_CORE;

int Salvo_check_trg45(classSALVO_CHECK* pSalvo, classPLAYER* pPl, classEMNPC_CORE* pEm)
{
    if ((*(unsigned long *)(((char*)pEm + 0x30)) & 1) != 0 &&
        *(unsigned char *)(((char*)pEm + 0x450)) < 4 &&
        (*(unsigned long *)(((char*)pEm + 0x460)) & 0x800000000000UL) != 0 &&
        *(signed char *)(((char*)pEm + 0x77c)) == 0) {
        int r = retail_domino_count_check__16classSALVO_CHECKFv((void*)(pSalvo));
        retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(r != 0 ? 0x46 : 0x45), (void*)0);
        return 0;
    }
    return 0;
}
