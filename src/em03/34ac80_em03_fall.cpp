// Recovered from em03.cpp: em03_fall at 0x34ac80, 540 bytes.
// em02_fall twin, Em03_down_ud_check inlined

// Recovered from em03.cpp: em03_fall at 0x34ac80, 540 bytes.
// em03_fall, same as em03_fall (0x256970) with its own motion list. State 0 starts the fall damage: a plain damage when the fall
// trigger bits are clear, otherwise a knockdown whose type depends on
// Em03_down_ud_check (inlined). State 1 runs the damage; when it ends the
// enemy either gets up (still alive, not knocked down) or dies.

#ifndef RECOVERED_EM03_FALL_CPP
#define RECOVERED_EM03_FALL_CPP

class classMOTION_SPLINE {
public:
    unsigned char motion_no_get(unsigned int work_attr);
    void frame_add_set(int add, unsigned int work_attr);
};

class classEM_CONTROLLER {
public:
    void ctrl_resume(void);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[22];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20];
    unsigned long mCondition3;      // +0x38
    unsigned char _pad_40[0x1dc];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x162];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x2f8];
    unsigned char m67c;             // +0x67c
    unsigned char _pad_67d[0xa1];
    unsigned char m71e;             // +0x71e
    unsigned char _pad_71f[0x2e1];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

class classCHARACTER : public classOBJ_MODEL {
public:
    void com_damage_init(int id, int type, int timer, int muteki_flag, signed char kind);
    int com_damage_move(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_quit(int flag);
    void die_start(int type);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

void Human_damage_set_prepare(classEMNPC_EX *pEm);

inline int Em03_down_ud_check(classCHARACTER *p)
{
    switch (p->mpMotion->motion_no_get(0)) {
    case 128:
    case 142:
    case 133:
    case 131:
    case 135:
    case 117:
    case 115:
    case 137:
    case 118:
    case 119:
    case 121:
    case 120:
    case 211:
    case 224:
        return 1;
    }
    return 0;
}

void em03_fall(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    switch (pEm->mRno2) {
    case 0:
        if (!(pEm->mCondition3 & ((unsigned long)20 << 32))) {
            Human_damage_set_prepare(pEm);
            pEm->com_damage_init(58, 1, 0, 6, 0);
            pEm->mRno3 = 0;
        } else {
            if (Em03_down_ud_check(pEm)) {
                pEm->com_damage_init(10, 1, 0, 6, 0);
            } else {
                pEm->com_damage_init(10, 0, 0, 6, 0);
            }
            pEm->mRno3 = 1;
        }
        pEm->mRno2++;
    case 1:
        if (pEm->com_damage_move()) {
            if (pEm->mRno3 == 0 && pEm->mLife >= 0) {
                pEm->damage_quit(1);
                pCtrl->ctrl_resume();
            } else {
                if (pEm->mRno3) {
                    pEm->m71e = 5;
                }
                pEm->die_start(1);
            }
            pEm->mpMotion->frame_add_set(0, 0);
        }
        break;
    }
}

#endif
