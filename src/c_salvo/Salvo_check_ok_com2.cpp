
class classCHARACTER;
struct SALVO_WSET_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

extern unsigned char DAT_0055fd00;
extern "C" int FUN_003afb80(void *, int, int);

extern "C" int Salvo_check_ok_com2()
{
    {
        SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)FUN_003afb80(&DAT_0055fd00, 7, 0);
        WSET(w_, PNULL)
    }
    return 1;
}
