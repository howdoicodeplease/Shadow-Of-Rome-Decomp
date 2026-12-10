extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern "C" int retail_Pr_atck_by_pl_check__FP15classEMNPC_COREUli(void*, unsigned long, int);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;
class classPLAYER;
class classEMNPC_CORE;

int Salvo_check_trg04(classSALVO_CHECK* pSalvo, classPLAYER* pPl, classEMNPC_CORE* pEm)
{
    if (retail_Pr_atck_by_pl_check__FP15classEMNPC_COREUli(
            (void*)(pEm), (unsigned long)(0x4000000000UL), (int)(1)) != 0) {
        void* v = retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(4), (void*)(pEm));
        if (v != 0) {
            if (pEm != 0) {
                *(void **)(((char*)v + 8)) = (void*)(pEm);
            }
        }
        if (v != 0) {
            return 1;
        }
    }
    return 0;
}
