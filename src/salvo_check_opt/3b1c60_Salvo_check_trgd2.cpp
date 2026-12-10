// Salvo_check_trgd2  0x3b1c60  (460 bytes)  from salvo_check_opt.cpp
// Salvo_check_trgd2.  Tests bits 0-11 of the gp word at 0x4b1d68 in order and
// opens the matching salvo work: 1->210, 2->211, 4->212, 8->213 (then, when the
// byte at +0x71f is clear, work 53 and +0x71f = 1), 0x10->214, 0x20->215,
// 0x40->216, 0x80->217, 0x100->247, 0x200->250, 0x400->249, 0x800->240.  Every
// call uses work_open(0x55fd00, id, 0); the function returns 0.  The gp word is
// volatile so each test reloads it as retail does.  Needs --gp 0x4b8a70.

class classCHARACTER;
struct SALVO_WSET_WORK {
    int m0;
    int m4;
    classCHARACTER *m8;
};
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

class classSALVO_CHECK {
public:
    char pad71f[0x71f];
    signed char m71f;
};

extern unsigned char DAT_0055fd00[];
extern volatile unsigned int DAT_004b1d68 __attribute__((section(".sdata")));

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check_trgd2(classSALVO_CHECK *p)
{
    if ((DAT_004b1d68 & 0x001) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 210, 0);
    }
    if ((DAT_004b1d68 & 0x002) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 211, 0);
    }
    if ((DAT_004b1d68 & 0x004) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 212, 0);
    }
    if ((DAT_004b1d68 & 0x008) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 213, 0);
        if (p->m71f == 0) {
            {
                SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                DAT_0055fd00, 53, 0);
                WSET(w_, PNULL)
            }
            p->m71f = 1;
        }
    }
    if ((DAT_004b1d68 & 0x010) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 214, 0);
    }
    if ((DAT_004b1d68 & 0x020) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 215, 0);
    }
    if ((DAT_004b1d68 & 0x040) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 216, 0);
    }
    if ((DAT_004b1d68 & 0x080) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 217, 0);
    }
    if ((DAT_004b1d68 & 0x100) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 247, 0);
    }
    if ((DAT_004b1d68 & 0x200) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 250, 0);
    }
    if ((DAT_004b1d68 & 0x400) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 249, 0);
    }
    if ((DAT_004b1d68 & 0x800) != 0) {
        salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
            DAT_0055fd00, 240, 0);
    }
    return 0;
}
