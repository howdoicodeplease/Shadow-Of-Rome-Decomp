// Recovered from em22.cpp: em22_attack_sword at 0x3598b0, 416 bytes.
// exact

#ifndef RECOVERED_EM22_ATTACK_SWORD_CPP
#define RECOVERED_EM22_ATTACK_SWORD_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
    void frame_add_set(int, unsigned int);
};

class classOBJ_MODEL;

class classWEAPON {
public:
    char pad0[0x382];
    short mLife;
    void life_set(int, int);
};

struct EM22_FREE {
    char pad0[0x19];
    unsigned char m19;
    unsigned char m1a;
    char pad1b[0x23 - 0x1b];
    unsigned char m23;
    char pad24[0x37 - 0x24];
    unsigned char m37;
};

class classCHARACTER {
public:
    char pad0[0x17];
    unsigned char mRno3;
    char pad18[0x20 - 0x18];
    unsigned long mFlag;
    char pad28[0xe0 - 0x28];
    float (*mpMat)[4];
    char pade4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x468 - 0x220];
    unsigned short m468;
    char pad46a[0x4c9 - 0x46a];
    signed char m4c9;
    char pad4ca[0x514 - 0x4ca];
    classOBJ_MODEL *mpTarget;
    char pad518[0x51c - 0x518];
    classWEAPON *mpWep;
    char pad520[0x71d - 0x520];
    unsigned char m71d;
    char pad71e[0x9a0 - 0x71e];
    EM22_FREE mFree;
    void com_damage_init(int, int, int, int, signed char);
    void com_wep_ex_motion_set(int, int);
    void com_attack_param_init(int, int);
    void com_attack_param_set();
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *, int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

int Dir_base_get(float (*)[4], int);

unsigned char em22_attack_sword(classEMNPC_EX *pEm)
{
    EM22_FREE *pFree;
    classWEAPON *pWep;

    pWep = pEm->mpWep;
    pFree = &pEm->mFree;
    if (!pWep)
        return 1;
    pEm->mFlag |= 0x40000000;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 0;
        pFree->m23 = 1;
        pEm->mFlag |= 0x80000000UL;
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->com_attack_param_init(1, 27);
        pEm->mpMotion->set(0xa4a, 64);
        pEm->mpMotion->frame_add_set(288, 0);
        pEm->m71d = 0;
        pEm->mRno3++;
        break;
    case 1:
        if (pEm->m71d & 0x50) {
            pWep->life_set(0, -200);
            pEm->m71d = 0;
            if (pWep->mLife <= 0) {
                pEm->com_damage_init(15, Dir_base_get(pEm->mpMat, pEm->m468) ^ 1, 0, 10, 0);
                pFree->m1a = 0;
                pEm->m4c9 = 0;
                pFree->m23 = 0;
                return 0;
            }
        }
        if (pEm->mpMotion->end_check(0))
            return 1;
        pEm->com_attack_param_set();
        break;
    }
    pEm->em_com_attack_horming(pEm->mpTarget, 96);
    return 0;
}

#endif
