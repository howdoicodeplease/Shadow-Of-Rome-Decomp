// Recovered from em4c.cpp: em4c_fall at 0x3c91f0, 220 bytes.
// exact

#ifndef RECOVERED_EM4C_FALL_CPP
#define RECOVERED_EM4C_FALL_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int, unsigned int);
};

class classEM_CONTROLLER {
public:
    void ctrl_resume();
};

class classCHARACTER {
public:
    char pad0[0x16];
    unsigned char mRno2;
    char pad17[0x21c - 0x17];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x382 - 0x220];
    short mLife;
    char pad384[0x71e - 0x384];
    unsigned char m71e;
    char pad71f[0xa00 - 0x71f];
    classEM_CONTROLLER *mpCtrl;
    void com_damage_init(int, int, int, int, signed char);
    int com_damage_move();
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_quit(int);
    void die_start(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

void Human_damage_set_prepare(classEMNPC_EX *);

void em4c_fall(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl;

    pCtrl = pEm->mpCtrl;
    switch (pEm->mRno2) {
    case 0:
        Human_damage_set_prepare(pEm);
        pEm->com_damage_init(74, 1, 0, 6, 0);
        pEm->mRno2++;
    case 1:
        if (pEm->com_damage_move()) {
            if (pEm->mLife >= 0) {
                pEm->damage_quit(1);
                pCtrl->ctrl_resume();
            } else {
                pEm->m71e = 5;
                pEm->die_start(1);
            }
            pEm->mpMotion->frame_add_set(0, 0);
        }
        break;
    }
}

#endif
