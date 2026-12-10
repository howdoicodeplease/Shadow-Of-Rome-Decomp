// Recovered from salvo_check_opt.cpp: Salvo_check_trg21 at 0x3b52f0, 324 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECK_TRG21_CPP
#define RECOVERED_SALVO_CHECK_TRG21_CPP

class classCHARACTER;
struct SALVO_WSET_WORK { int m0; int m4; classCHARACTER *m8; };
#define PNULL ((classCHARACTER *)0)
#define WSET(w, p) if (w) { if (p) { (w)->m8 = (p); } }

extern "C" int retail_gain_career__13classSAVEDATAFii(void*, int, int);
extern "C" int retail_throw_in_counter_up__16classSALVO_CHECKFv(void*);
extern "C" void* retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(void*, int, void*);
#define OPEN(no) ((SALVO_WSET_WORK *)retail_salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER((void *)&DAT_0055fd00, (no), (void*)0))
#define SOPEN(no) { SALVO_WSET_WORK *w_ = OPEN(no); WSET(w_, PNULL) }
#define CAREER(no) retail_gain_career__13classSAVEDATAFii((void *)&DAT_00551c00, (no), 1)

extern unsigned char DAT_0055fd00;
extern unsigned char DAT_00551c00;
class classSALVO_CHECK;
void Salvo_check_trg21(classSALVO_CHECK* pSalvo)
{
    int pWep = *(int*)0x560754;
    SALVO_WSET_WORK *w;

    if (pWep != 0) {
        if (retail_throw_in_counter_up__16classSALVO_CHECKFv((void*)pSalvo) == 10) {
            SOPEN(0x6b)
        }
        if ((*(unsigned long *)(pWep + 0x4e8) & 0x400000000000000) != 0 && *(unsigned char*)0x551410 == 0) {
            CAREER(0x14);
            if (OPEN(0x21) != 0) {
                return;
            }
        }
        if (*(unsigned char *)(pWep + 2) == 32) {
            CAREER(0x15);
            w = OPEN(0x22);
            WSET(w, PNULL)
            if (w != 0) {
                if (*(unsigned char *)((char*)pSalvo + 0x752) == 4) {
                    OPEN(0x6c);
                }
                return;
            }
        }
        SOPEN(0xe3)
        CAREER(0x16);
    }
}

#endif
