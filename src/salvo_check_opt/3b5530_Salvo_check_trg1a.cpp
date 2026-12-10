
class classCHARACTER;
struct SALVO_WSET_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
extern unsigned char DAT_0055fd00;

class classSALVO_CHECK;

void Salvo_check_trg1a(classSALVO_CHECK* p)
{
    if ((*(unsigned long *)(*(int *)0x4e6e60 + 0x20) & 0x40400000) == 0x40400000) {
        void* result = retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER((void *)(&DAT_0055fd00), 26, 0);
        WSET((SALVO_WSET_WORK *)result, PNULL)
        if (result) {
            return;
        }
    }
}
