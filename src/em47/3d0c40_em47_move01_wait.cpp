// Recovered from em47.cpp: em47_move01_wait at 0x3d0c40, 520 bytes.
// group3 clean C

#ifndef RECOVERED_EM47_MOVE01_WAIT_CPP
#define RECOVERED_EM47_MOVE01_WAIT_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void frame_set(int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
    char pad1[0x270 - 0x220];
    short m270;
    char pad2[0x738 - 0x272];
    unsigned char m738;
    unsigned char mRno1;
    char pad3[0x9a0 - 0x73a];
    signed char m9a0;
};

extern unsigned int DAT_004ec270;
extern short DAT_00485430[16];
extern unsigned int DAT_00485450[16];
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(classEMNPC_EX *, int, int);
extern "C" void frame_add_set__18classMOTION_SPLINEFiUi(classMOTION_SPLINE *, int, unsigned int);

#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + ((unsigned int)DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5)

void em47_move01_wait(classEMNPC_EX *pEm)
{
    signed char *pFlag = &pEm->m9a0;
    unsigned int mot;

    switch (pEm->mRno1) {
    case 0:
        pEm->m270 = DAT_00485430[RAND_STEP() & 0xf];
        com_wep_ex_motion_set__14classCHARACTERFii(pEm, -1, 0);
        pEm->mpMotion->frame_set(0xa00, 0x40);
        pEm->mRno1++;
    case 1:
        if (--pEm->m270 < 0) {
            mot = DAT_00485450[RAND_STEP() & 0xf];
            pEm->mpMotion->frame_set(mot | 0xa00, 0x40);
            if (mot == 0x31)
                pEm->m270 = (RAND_STEP() & 1) + 2;
            else
                pEm->m270 = 1;
            pEm->mRno1 = 2;
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) && --pEm->m270 == 0) {
            frame_add_set__18classMOTION_SPLINEFiUi(pEm->mpMotion, 0, 0);
            pEm->mRno1 = 0;
        }
        break;
    }
    if (*pFlag)
        *(int *)&pEm->m738 = 1;
}

#endif
