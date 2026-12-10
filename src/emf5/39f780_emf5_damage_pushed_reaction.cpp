// Recovered from emf5.cpp: emf5_damage_pushed_reaction at 0x39f780, 424 bytes.
// exact; em01_damage_pushed_reaction2 sibling

#ifndef RECOVERED_EMF5_DAMAGE_PUSHED_REACTION_CPP
#define RECOVERED_EMF5_DAMAGE_PUSHED_REACTION_CPP

// emf5_damage_pushed_reaction (0x39f780): em00_damage_pushed_reaction
// sibling that also picks the attribute and start frame.

#define ABS(x) ((x) < 0 ? -(x) : (x))

class classEM_CONTROLLER {
public:
    void ctrl_resume();
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
    void frame_add_set(int frame, unsigned int blend);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                       // +0x90
    float mPos_y;                       // +0x94
    float mPos_z;                       // +0x98
    unsigned char _pad_9c[0xb2 - 0x9c];
    short mDir;                         // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x739 - 0x220];
    unsigned char mDmg_rno;             // +0x739
    unsigned char _pad_73a[0x750 - 0x73a];
    short m750;                         // +0x750
    unsigned char _pad_752[0xa00 - 0x752];
    classEM_CONTROLLER *mpCtrl;         // +0xa00

    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    classOBJ_MODEL *pushed_work_get();
    void motion_adj_neck_dir(int);
    void damage_quit(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

short Dir_get(float, float, float, float);
int Dir_diff_get(int, int);

void emf5_damage_pushed_reaction(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpCtrl;
    classOBJ_MODEL *pObj;
    int mot;
    int attr;
    int frm;
    int dir;

    switch (pEm->mDmg_rno) {
    case 0:
        mot = 49;
        attr = 128;
        frm = 4095;
        pEm->com_wep_ex_motion_set(0, 0);
        pObj = pEm->pushed_work_get();
        if (pObj != 0) {
            dir = Dir_diff_get(pEm->mDir, Dir_get(pEm->mPos_x, pEm->mPos_z, pObj->mPos_x, pObj->mPos_z));
            if (ABS(dir) > 0x400) {
                mot = 49;
                attr = 0;
                frm = 0;
            }
            if (ABS(dir) > 0x300 && ABS(dir) < 0x500) {
                mot = 50;
                attr = 0;
                frm = 0;
                if (dir < 0) {
                    attr = 128;
                    frm = 4095;
                }
            }
        }
        pEm->mpMotion->set(mot | 0xa00 | (frm << 16), attr | 0x40);
        pEm->motion_adj_neck_dir(-1);
        pEm->m750 = 1;
        pEm->mDmg_rno++;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->damage_quit(1);
            pCtrl->ctrl_resume();
            pEm->mDmg_rno++;
        }
        break;
    }
}

#endif
