// Recovered from ctrl26.cpp: ctrl26_combo_outside_think_outside_outside at 0x3ab1a0, 228 bytes.
// small thread clean C: ctrl26 combo

#ifndef RECOVERED_CTRL26_COMBO_OUTSIDE_THINK_OUTSIDE_OUTSIDE_CPP
#define RECOVERED_CTRL26_COMBO_OUTSIDE_THINK_OUTSIDE_OUTSIDE_CPP

// ctrl26_combo_outside_think_outside_outside  0x3ab1a0  (228 bytes)  from ctrl26.cpp
// `!= 0` on the indicate_area_check result avoids a bool conversion; `int i`
// declared first gives retail's s3.

class EM31_FREE {
public:
    char padC[0xc];
    unsigned char m0c;
    char padD[3];
    float m10;
};

class CTRL26_FREE {
public:
    char *pZed_ctrl;
    char pad4[0x1c];
    short m20;
    char pad22[2];
    short m24;
    short m26;
    char pad2a[2];
    short m2a;
};

class classCTRL;
class classENEMY_PLOT;
struct EMPLOT_INDICATE_AREA_WORK;
extern char DAT_00556a10[];
EMPLOT_INDICATE_AREA_WORK *indicate_area_check(classENEMY_PLOT *, float *, int, int);
class classEMNPC_CORE;

void ctrl26_combo_outside_think_outside_outside(classCTRL *pCtrl, classEMNPC_CORE *pZed, classEMNPC_CORE *pGed)
{
    int i;
    CTRL26_FREE *pFw = (CTRL26_FREE *)*(unsigned int *)((char *)pCtrl + 0x3a4);
    EM31_FREE *pZed_free = (EM31_FREE *)((char *)pZed + 0x9a0);
    EM31_FREE *pGed_free = (EM31_FREE *)((char *)pGed + 0x9a0);

    if (pFw->m26 >= 1080) {
        pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 7);
        return;
    }
    if (pFw->m20 > 0) {
        for (i = 1; i < 5; i++) {
            if (indicate_area_check((classENEMY_PLOT *)DAT_00556a10, (float *)(pFw->pZed_ctrl + 0x90), 0, i) != 0)
                return;
        }
        if (pZed_free->m10 < 600.0f && pGed_free->m10 < 600.0f)
            pFw->m2a = (pZed_free->m0c = pGed_free->m0c = 1);
    }
}

#endif
