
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

int Salvo_checka5(classSALVO_CHECK* pSalvo, SALVO_CHECK_WORK* pWork)
{
    unsigned long mask = *(unsigned long *)(*(int *)(((char*)pWork + 8)) + 0x30);

    if ((mask & 0x2000000000UL) != 0 || (mask & 0x4fe) == 0) {
        {
            SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            (void*)(&DAT_0055fd00), (int)(7), (void*)0);
            WSET(w_, PNULL)
        }
        return 1;
    }
    return 0;
}
