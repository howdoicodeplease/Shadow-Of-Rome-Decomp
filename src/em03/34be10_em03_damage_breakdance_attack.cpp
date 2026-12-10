// Recovered from em03.cpp: em03_damage_breakdance_attack at 0x34be10, 708 bytes.
// group3 clean C

#ifndef RECOVERED_EM03_DAMAGE_BREAKDANCE_ATTACK_CPP
#define RECOVERED_EM03_DAMAGE_BREAKDANCE_ATTACK_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void v2(int no, int blend);
    unsigned char motion_no_get(unsigned int work_attr);
    unsigned int frame_no_get(unsigned int work_attr);
    void frame_add_set(int add, unsigned int work_attr);
    void move_sub_rotate_y(short dir, unsigned int work_attr);
    void null_dir_y_hosei(short dir);
};

class classEM_CONTROLLER {
public:
    void ctrl_resume(void);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x20];
    unsigned long m20;
    unsigned char _pad_28[0xb2 - 0x28];
    short mB2;
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    int m51c;
    unsigned char _pad_520[0x71d - 0x520];
    unsigned char m71d;
    unsigned char _pad_71e[0x739 - 0x71e];
    unsigned char m739;
    unsigned char _pad_73a[0xa00 - 0x73a];
    classEM_CONTROLLER *mpController_adr; // +0xa00
};

class classCHARACTER : public classOBJ_MODEL {
public:
    void com_wep_ex_motion_set(int, int);
    void com_attack_param_set(void);
    void com_attack_param_init(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_quit(int flag);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

void Human_motion_set(classEMNPC_EX *pEm, unsigned int, unsigned int, unsigned int);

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

void em03_damage_breakdance_attack(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpController_adr;

    if (pEm->m51c == 0) {
        Human_motion_set(pEm, 10, 15, 64);
        pEm->damage_quit(1);
        pCtrl->ctrl_resume();
        return;
    }
    switch (pEm->m739) {
    case 0:
        pEm->m20 |= 0x80000000UL;
        pEm->com_attack_param_init(0, 7);
        if (!Em03_down_ud_check(pEm)) {
            pEm->com_wep_ex_motion_set(4, 97);
            pEm->mpMotion->v2(2626, 64);
            pEm->m71d &= 0xcf;
            pEm->m739 = 10;
        } else {
            pEm->mpMotion->v2(1400, 64);
            pEm->mpMotion->frame_add_set(512, 0);
            pEm->m739 = 5;
        }
        break;
    case 5:
        if (pEm->mpMotion->frame_no_get(0) > 11) {
            pEm->mpMotion->null_dir_y_hosei((pEm->mB2 + 0x800) & 0xfff);
            pEm->mpMotion->move_sub_rotate_y(0x800, 0);
            pEm->com_wep_ex_motion_set(4, 97);
            pEm->mpMotion->v2(0x50a42, 64);
            pEm->m71d &= 0xcf;
            pEm->m739 = 10;
        }
        break;
    case 10:
        if (pEm->mpMotion->v1(0) != 0) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->damage_quit(1);
            pCtrl->ctrl_resume();
            pEm->m739++;
        }
        break;
    }
    pEm->com_attack_param_set();
}

#endif
