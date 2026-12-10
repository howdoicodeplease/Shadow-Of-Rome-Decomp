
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
struct SALVO_CHECK_WORK {
    short f0;
    signed char f2;
};

int Salvo_check9e(classSALVO_CHECK* pSalvo, SALVO_CHECK_WORK* pWork)
{
    if (pWork->f2 == 0) {
        pWork->f2 = 1;
        return 0;
    }
    {
        SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
        (void*)(&DAT_0055fd00), (int)(7), (void*)0);
        WSET(w_, PNULL)
    }
    return 1;
}
