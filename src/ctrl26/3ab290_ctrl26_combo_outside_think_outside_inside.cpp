// Recovered from ctrl26.cpp: ctrl26_combo_outside_think_outside_inside at 0x3ab290, 96 bytes.
// small thread clean C: ctrl26 combo, chained state store + return in if

#ifndef RECOVERED_CTRL26_COMBO_OUTSIDE_THINK_OUTSIDE_INSIDE_CPP
#define RECOVERED_CTRL26_COMBO_OUTSIDE_THINK_OUTSIDE_INSIDE_CPP

class EM31_FREE {
public:
    char padC[0xc];
    unsigned char m0c;
    char padD[3];
    float m10;
};

class CTRL26_FREE {
public:
    char pad20[0x20];
    short m20;
    char pad22[2];
    short m24;
    short m26;
    char pad2a[2];
    short m2a;
};

class classCTRL;
class classEMNPC_CORE;

void ctrl26_combo_outside_think_outside_inside(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed)
{
    CTRL26_FREE *pFw = (CTRL26_FREE *)*(unsigned int *)((char *)pCtrl + 0x3a4);
    EM31_FREE *pZed_free = (EM31_FREE *)((char *)pZed + 0x9a0);
    EM31_FREE *pGed_free = (EM31_FREE *)((char *)pGed + 0x9a0);
    if (pFw->m26 >= 1080) {
        pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 7);
        return;
    }
    if (pFw->m24 >= 720) {
        pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 4);
        return;
    }
}

#endif
