// Salvo_check_trgb4  0x3b1e30  (180 bytes)  from salvo_check_opt.cpp
// Salvo_check_trgb4.  For each of the four low bits of the salvo byte at +4,
// when the bit is clear, tests the corresponding bit (index i + 98) in the
// save-data bit array at 0x551c00+0x630; when that bit is set it opens salvo
// work 180, sets the salvo bit and continues.  Returns 0.
//
// The index must be unsigned so the shift is `srl`, and the bit array has to
// be reached through a struct member at +0x630 (a raw `+0x630` pointer is
// folded into the addiu and loses retail's `lw v0,0x630(v0)`).  The set is a
// compound `pSalvo->m4 |= bit` (the byte promotion still emits `andi 0xff`).
// The post-call gap is the dead null test of WSET with a literal null.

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
    unsigned int m0;
    unsigned char m4;
};

struct classSAVEDATA_630 {
    char pad[0x630];
    unsigned int m630[8];
};

extern unsigned char DAT_0055fd00[];
extern classSAVEDATA_630 DAT_00551c00;

extern "C" void *salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
    void *, int, void *);

int Salvo_check_trgb4(classSALVO_CHECK *pSalvo)
{
    for (int i = 0; i < 4; i++) {
        unsigned int bit = 1 << i;
        if ((pSalvo->m4 & bit) == 0) {
            unsigned int no = i + 98;
            if ((DAT_00551c00.m630[no >> 5] &
                 (1u << (no & 0x1f))) != 0) {
                {
                    SALVO_WSET_WORK *w_ = (SALVO_WSET_WORK *)salvo_check_work_open__16classSALVO_CHECKFiP14classCHARACTER(
                    DAT_0055fd00, 180, 0);
                    WSET(w_, PNULL)
                }
                pSalvo->m4 |= bit;
            }
        }
    }
    return 0;
}
