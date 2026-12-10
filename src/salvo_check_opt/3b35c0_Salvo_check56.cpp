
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
typedef struct SALVO_CHECK_WORK SALVO_CHECK_WORK;

int Salvo_check56(classSALVO_CHECK* pSalvo, SALVO_CHECK_WORK* pWork)
{
    if ((*(unsigned long *)(*(int*)0x4e6e60 + 0x20) & 0x40000000) == 0) {
        {
            SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(7), (void*)0);
            WSET(w_, PNULL)
        }
        return 1;
    }
    return 0;
}
