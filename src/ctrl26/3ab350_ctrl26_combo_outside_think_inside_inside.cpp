// Recovered from ctrl26.cpp: ctrl26_combo_outside_think_inside_inside at 0x3ab350, 56 bytes.
// small thread clean C: chained 4-store + return in if

#ifndef RECOVERED_CTRL26_COMBO_OUTSIDE_THINK_INSIDE_INSIDE_CPP
#define RECOVERED_CTRL26_COMBO_OUTSIDE_THINK_INSIDE_INSIDE_CPP

// ctrl26_combo_outside_think_inside_inside  0x3ab350  (56 bytes)  from ctrl26.cpp
// Once the ZE/GED combo timer m24 reaches 720 frames, both edges' EM31_FREE
// state (m0c) and the CTRL26_FREE combo state (m2a) go to 4.
// The chained assignment gives retail's two constants (byte 4 in a0, the
// short-converted 4 via daddiu in v1); the `return` inside the if gives the
// branch-to-epilogue retail has.

class EM31_FREE {
public:
    char padC[0xc];
    unsigned char m0c;
};

class CTRL26_FREE {
public:
    char pad24[0x24];
    short m24;
    short m26;
    char pad2a[2];
    short m2a;
};

class classCTRL;
class classEMNPC_CORE;

void ctrl26_combo_outside_think_inside_inside(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed)
{
    CTRL26_FREE *pFw = (CTRL26_FREE *)*(unsigned int *)((char *)pCtrl + 0x3a4);
    EM31_FREE *pZed_free = (EM31_FREE *)((char *)pZed + 0x9a0);
    EM31_FREE *pGed_free = (EM31_FREE *)((char *)pGed + 0x9a0);
    if (pFw->m24 >= 720) {
        pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 4);
        return;
    }
}

#endif
