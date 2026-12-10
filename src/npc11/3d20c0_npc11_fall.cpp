// Recovered from npc11.cpp: npc11_fall at 0x3d20c0, 236 bytes.
// families.py template port

#ifndef RECOVERED_NPC11_FALL_CPP
#define RECOVERED_NPC11_FALL_CPP

// Sibling clone of emf5_fall (0x39f570) onto npc11_fall (0x3d20c0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from emf5.cpp: npc11_fall at 0x39f570, 236 bytes.
// npc11_fall: rno2 switch with fallthrough

#ifndef RECOVERED_EMF5_FALL_CPP
#define RECOVERED_EMF5_FALL_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int, unsigned int);
};

class classEM_CONTROLLER {
public:
    void ctrl_resume(void);
};

class classCHARACTER {
public:
    char pad0[0x16];
    unsigned char mRno2;
    unsigned char mRno3;
    char pad18[0x21c - 0x18];
    classMOTION_SPLINE *mpMotion;
    char pad220[0x382 - 0x220];
    short m382;
    void com_damage_init(int, int, int, int, signed char);
    int com_damage_move(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    char pad384[0x71e - 0x384];
    unsigned char m71e;
    char pad71f[0xa00 - 0x71f];
    classEM_CONTROLLER *mpCtrl;
    void damage_quit(int);
    void die_start(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

void Human_damage_set_prepare(classEMNPC_EX *);

void npc11_fall(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpCtrl;

    switch (pEm->mRno2) {
    case 0:
        Human_damage_set_prepare(pEm);
        pEm->com_damage_init(9, 1, 0, 6, 0);
        pEm->mRno3 = 0;
        pEm->mRno2++;
    case 1:
        if (pEm->com_damage_move()) {
            if (pEm->mRno3 == 0 && pEm->m382 >= 0) {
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

#endif
