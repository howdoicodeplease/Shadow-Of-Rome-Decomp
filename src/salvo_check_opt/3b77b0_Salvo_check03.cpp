extern "C" int retail_play_research02_core__FP16SALVO_CHECK_WORK(void*);

class classSALVO_CHECK;
struct SALVO_CHECK_WORK {
    short f0;
    signed char state;
    unsigned char pad;
    short timer;
};

int Salvo_check03(classSALVO_CHECK* pSalvo, SALVO_CHECK_WORK* pWork)
{
    int r;

    switch (pWork->state) {
    case 0:
        pWork->timer = 300;
        pWork->state = pWork->state + 1;
        break;
    case 1:
        r = retail_play_research02_core__FP16SALVO_CHECK_WORK((void*)(pWork));
        if (r == 3) {
            *(unsigned int *)(((char*)pSalvo + 0xa30)) =
                *(unsigned int *)(((char*)pSalvo + 0xa30)) & 0xfffffffb;
        }
        return r;
    }
    return 0;
}
