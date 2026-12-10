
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
    signed char state;
    unsigned char pad;
    short timer;
};

int Salvo_check60(classSALVO_CHECK* pSalvo, SALVO_CHECK_WORK* pWork)
{
    int* em = *(int **)(0x4e6e60);

    switch (pWork->state) {
    case 0:
        pWork->timer = 2;
        pWork->state = pWork->state + 1;
        break;
    case 1:
        if ((*(unsigned long *)(((char*)em + 0x20)) & 0x800000000000UL) != 0) {
            short c = pWork->timer - 1;
            pWork->timer = c;
            if (c == 0) {
                {
                    SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    (void*)(&DAT_0055fd00), (int)(7), (void*)0);
                    WSET(w_, PNULL)
                }
                return 1;
            }
        }
        break;
    }
    return 0;
}
