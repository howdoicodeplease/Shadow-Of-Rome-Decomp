// Recovered from ctrl26.cpp: ctrl26_combo_inside_think_inside_inside at 0x3ab490, 160 bytes.
// small thread clean C: ctrl26 combo, chained state store + return in if

#ifndef RECOVERED_CTRL26_COMBO_INSIDE_THINK_INSIDE_INSIDE_CPP
#define RECOVERED_CTRL26_COMBO_INSIDE_THINK_INSIDE_INSIDE_CPP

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

void ctrl26_combo_inside_think_inside_inside(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed)
{
    CTRL26_FREE *pFw = (CTRL26_FREE *)*(unsigned int *)((char *)pCtrl + 0x3a4);
    EM31_FREE *pZed_free = (EM31_FREE *)((char *)pZed + 0x9a0);
    EM31_FREE *pGed_free = (EM31_FREE *)((char *)pGed + 0x9a0);
    if (pFw->m24 >= 720) {
        pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 4);
        return;
    }
    if (pFw->m20 > 0) {
        if (pZed_free->m10 < 600.0f && pGed_free->m10 < 600.0f) {
            pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 1);
            return;
        }
        pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 2);
    }
}

#endif
