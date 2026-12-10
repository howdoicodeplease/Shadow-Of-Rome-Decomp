extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;
class classPLAYER;

int Salvo_check_trg60(classSALVO_CHECK* pSalvo, classPLAYER* pPl)
{
    if ((*(unsigned long *)(((char*)pPl + 0x20)) & 0x800000000000UL) != 0) {
        retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(0x60), (void*)0);
    }
    return 0;
}
