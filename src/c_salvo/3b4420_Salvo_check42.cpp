class classSALVO_CHECK;
struct SALVO_CHECK_WORK {
    unsigned char _pad_0[8];
    void *mpEm;                    // +0x8
};

extern unsigned char DAT_0055fd00;
extern int DAT_00560738;

extern "C" SALVO_CHECK_WORK *FUN_003afb80(void *, int, int);

#define PNULL ((void *)0)
#define WSET(w, p) if (w) { if (p) { (w)->mpEm = (p); } }
#define SOPEN(no) { SALVO_CHECK_WORK *w_ = FUN_003afb80(&DAT_0055fd00, no, 0); WSET(w_, PNULL) }

int Salvo_check42(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    SALVO_CHECK_WORK *w = FUN_003afb80(&DAT_0055fd00, 0x43, 0);
    WSET(w, PNULL)
    if (w) {
        DAT_00560738 |= 4;
    }
    SOPEN(7)
    return 1;
}
