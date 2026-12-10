extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern "C" int retail_Pr_atck_by_pl_check__FP15classEMNPC_COREUli(void*, unsigned long, int);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;
class classPLAYER;
class classEMNPC_CORE;

int Salvo_check_trg0b(classSALVO_CHECK* pSalvo, classPLAYER* pPl, classEMNPC_CORE* pEm)
{
    if (retail_Pr_atck_by_pl_check__FP15classEMNPC_COREUli(
            (void*)(pEm), (unsigned long)(1), (int)(0)) != 0 &&
        (*(unsigned long *)(((char*)pEm + 0x30)) & 0x10) != 0) {
        if ((*(unsigned long *)(((char*)pEm + 0x38)) & 0x200) != 0) {
            if (retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    (void*)(&DAT_0055fd00), (int)(0x2b), (void*)0) != 0) {
                return 0;
            }
        }
        {
            void* v = retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                (void*)(&DAT_0055fd00), (int)(0x0b), (void*)(pEm));
            if (v != 0) {
                if (pEm != 0) {
                    *(void **)(((char*)v + 8)) = (void*)(pEm);
                }
            }
        }
        return 0;
    }
    return 0;
}
