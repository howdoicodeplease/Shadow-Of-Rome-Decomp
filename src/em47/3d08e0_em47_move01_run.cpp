// Recovered from em47.cpp: em47_move01_run at 0x3d08e0, 544 bytes.
// group3 clean C

#ifndef RECOVERED_EM47_MOVE01_RUN_CPP
#define RECOVERED_EM47_MOVE01_RUN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void frame_set(int, int);
};

class classENEMY_PLOT {
public:
    void *indicate_area_check(float *, int, int);
};

class classEMNPC_EX {
public:
    char pad0[0x1b];
    unsigned char m1b;
    char pad0a[0x20 - 0x1c];
    unsigned long m20;
    char pad1[0x90 - 0x28];
    float mPos[4];
    char pad1a[0xb2 - 0xa0];
    short mDir;
    char pad1b[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x730 - 0x220];
    signed char m730;
    char pad3[0x739 - 0x731];
    unsigned char mRno1;
};

extern classENEMY_PLOT DAT_00556a10;
extern "C" void Se_kill__FUiUi(unsigned int, unsigned int);
extern "C" void Set_sandsmoke__FPfUi(float *, unsigned int);
extern "C" void com_attack_param_init__14classCHARACTERFii(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set__14classCHARACTERFv(classEMNPC_EX *);
extern "C" void emnpc_quit__15classEMNPC_COREFv(classEMNPC_EX *);
extern "C" void se_call__FUiUiPfUiScUc(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void em47_move01_run(classEMNPC_EX *pEm)
{
    pEm->m730 |= 2;
    pEm->m1b = 0;
    Set_sandsmoke__FPfUi(pEm->mPos, 6);
    switch (pEm->mRno1) {
    case 0:
        pEm->m20 |= 0x80000000;
        com_attack_param_init__14classCHARACTERFii(pEm, 0, 0);
        pEm->mpMotion->frame_set(0xa04, 0x40);
        pEm->mRno1++;
    case 1:
        if (pEm->mpMotion->v1(0)) {
            pEm->mpMotion->frame_set(0xa07, 0x40);
            pEm->mRno1++;
        }
        break;
    case 2:
        if (pEm->mpMotion->v1(0) && DAT_00556a10.indicate_area_check(pEm->mPos, 0, 0)) {
            pEm->mpMotion->frame_set(0x509, 0x40);
            pEm->mRno1++;
        }
        break;
    case 3:
        pEm->mDir += 0x10;
        if (pEm->mpMotion->v1(0)) {
            pEm->mpMotion->frame_set(0x507, 0x40);
            pEm->mRno1++;
        }
        break;
    case 4:
        if (DAT_00556a10.indicate_area_check(pEm->mPos, 0, 1)) {
            emnpc_quit__15classEMNPC_COREFv(pEm);
            Se_kill__FUiUi(0x1c20b00, (unsigned int)pEm);
            return;
        }
        break;
    }
    se_call__FUiUiPfUiScUc(0x1c20b00, (unsigned int)pEm, pEm->mPos, 4, 0, 0);
    com_attack_param_set__14classCHARACTERFv(pEm);
}

#endif
