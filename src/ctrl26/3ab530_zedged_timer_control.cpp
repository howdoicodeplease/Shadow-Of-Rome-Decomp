// zedged_timer_control  0x3ab530  (368 bytes)  from ctrl26.cpp
// classCTRL::zedged_timer_control.  Tracks the two ZE/GED edge timers and the
// shared 480-frame timer: flag 3 arms both edges (random low bit from the
// 0x4ec270 LCG into each EM31_FREE::m0f), flag 0 disarms them, and every call
// updates the counters at m24 (+1 below 720) and m26 (+1 below 1080) and
// counts m22 down, reloading it to 480 when both edges report m0d.
//
// The byte/short zero pairs are *chained* assignments:
//   pFw->m28 = pFw->m24 = 0;   (short m24 first, byte m28 outer)
//   pFw->m29 = pFw->m26 = 0;
// The inner short assignment type forces retail's 16-bit zero conversion
// (`dsll32 rd,zero,0x10; dsra32 rd,rd,0x10`) instead of a folded `sb zero`.
// The pGed/pZed m0e stores must keep retail's order (pGed first) in both arms.

class EM31_FREE {
public:
    char padD[0xd];
    unsigned char m0d;
    unsigned char m0e;
    unsigned char m0f;
};

class CTRL26_FREE {
public:
    char pad8[8];
    unsigned int m8;
    unsigned int m0c;
    char pad22[0x22 - 0x10];
    unsigned short m22;
    short m24;
    short m26;
    unsigned char m28;
    unsigned char m29;
    char pad2d[0x2d - 0x2a];
    unsigned char m2d;
};

class classCTRL;

void zedged_timer_control(classCTRL *pCtrl, unsigned char flag)
{
    CTRL26_FREE *pFw =
        (CTRL26_FREE *)*(unsigned int *)((char *)pCtrl + 0x3a4);
    EM31_FREE *pZed_free = (EM31_FREE *)(pFw->m8 + 0x9a0);
    EM31_FREE *pGed_free = (EM31_FREE *)(pFw->m0c + 0x9a0);
    if (flag == 3) {
        if (pFw->m2d != 3) {
            pFw->m29 = 1;
            pFw->m28 = pFw->m24 = 0;
            pGed_free->m0e = 1;
            pZed_free->m0e = 1;
            unsigned int rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            pZed_free->m0f = (unsigned char)(rng & 1);
            rng = *(unsigned int *)0x4ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5u;
            *(unsigned int *)0x4ec270 = rng;
            pGed_free->m0f = (unsigned char)(rng & 1);
        }
    }
    else if (flag == 0) {
        if (pFw->m2d != 0) {
            pFw->m28 = 1;
            pFw->m29 = pFw->m26 = 0;
            pGed_free->m0e = 0;
            pZed_free->m0e = 0;
        }
    }
    pFw->m2d = flag;
    if (pFw->m28 != 0 && pFw->m24 < 720)
        pFw->m24++;
    if (pFw->m29 != 0 && pFw->m26 < 1080)
        pFw->m26++;
    if (pFw->m22 != 0) {
        pFw->m22--;
    }
    else if (pZed_free->m0d != 0 && pGed_free->m0d != 0) {
        pFw->m22 = 480;
    }
}
