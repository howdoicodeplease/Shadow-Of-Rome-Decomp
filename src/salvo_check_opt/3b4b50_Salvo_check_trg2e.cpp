extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern unsigned char DAT_0055fd00;

void Salvo_check_trg2e()
{
    if (((*(unsigned long *)(*(int*)0x4e6e60 + 0x20) & 0x200000) != 0) &&
        (*(int *)(*(int*)0x4e6e60 + 0x484) != 0)) {
        void* result = retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(0x2e), (void*)0);
        if (result) {
            return;
        }
    }
    return;
}
