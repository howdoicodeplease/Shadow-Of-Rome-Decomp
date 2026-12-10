extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;
class classPLAYER;
class classEMNPC_CORE;

int Salvo_check_trg8f(classSALVO_CHECK* pSalvo, classPLAYER* pPl, classEMNPC_CORE* pEm)
{
    if (*(unsigned char *)(((char*)pEm + 0x450)) < 4 &&
        (*(unsigned long *)(((char*)pEm + 0x30)) & 0x4000) != 0) {
        void* v = retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(0x8f), (void*)(pEm));
        if (v != 0) {
            if (pEm != 0) {
                *(void **)(((char*)v + 8)) = (void*)(pEm);
            }
        }
        if (*(unsigned char *)(((char*)pEm + 2)) == 0x22 &&
            (*(unsigned long *)(((char*)pEm + 0x20)) & 0x02000000) != 0) {
            retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                (void*)(&DAT_0055fd00), (int)(0xe4), (void*)0);
        }
    }
    return 0;
}
