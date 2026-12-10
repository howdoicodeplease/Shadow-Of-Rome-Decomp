extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern "C" int retail_Pr_atck_by_pl_check__FP15classEMNPC_COREUli(void*, unsigned long, int);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;
class classPLAYER;
class classEMNPC_CORE;

int Salvo_check_trg49(classSALVO_CHECK* pSalvo, classPLAYER* pPl, classEMNPC_CORE* pEm)
{
    if (retail_Pr_atck_by_pl_check__FP15classEMNPC_COREUli((void*)(pEm), (unsigned long)(4), (int)(0)) != 0 &&
        ((*(unsigned long *)(((char*)pEm + 0x30)) & 0x2000) &
         ~(*(unsigned long *)(((char*)pEm + 0x38)) & 0x2000)) != 0) {
        retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(0x49), (void*)0);
    }
    return 0;
}
