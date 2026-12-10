class classMOTION_SPLINE {
public:
    void frame_add_set(int add, unsigned int work_attr);
};

class classCAMERA_CTRL {
public:
    int aux_control_end(void);
};

struct EM2E_WORK {
    unsigned char _pad_0[0x36];
    unsigned char m36;
    unsigned char m37;
    unsigned char _pad_38[0x40 - 0x38];
    unsigned char m40;
    unsigned char _pad_41;
    unsigned char m42;
    unsigned char _pad_43;
    signed char m44;
    unsigned char _pad_45[0x4c - 0x45];
    unsigned char m4c;
    signed char m4d;
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x30 - 0x18];
    unsigned long m30;
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x382 - 0x220];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4c8 - 0x384];
    unsigned char m4c8;
    unsigned char m4c9;
    unsigned char _pad_4ca[3];
    unsigned char m4cd;
    unsigned char _pad_4ce[0x520 - 0x4ce];
    int m520;
    unsigned char _pad_524[0x66c - 0x524];
    signed char m66c;
    unsigned char _pad_66d[0x738 - 0x66d];
    int m738;
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EM2E_WORK mWork;                // +0x9a0
    int com_damage_move(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_quit(int flag);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern classCAMERA_CTRL DAT_00523230;
int em2e_camera_ctrl(classCHARACTER *, unsigned short, float);
class EM2E_ACT {
public:
    char pad0[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad1[0x4cd - 0x18];
    signed char m4cd;
    char pad2[0x739 - 0x4ce];
    unsigned char m739;
    char pad3[0x9a0 - 0x73a];
    char m9a0[0x60];
};

static void em2e_set_action(classEMNPC_EX *pp, unsigned char action)
{
    EM2E_ACT *p = (EM2E_ACT *)pp;
    char *q = p->m9a0;
    if (action == 39) {
        action = 39;
    }
    if (*(unsigned char *)(q + 0x28) != 1) {
        *(unsigned char *)(q + 0x29) = action;
    }
    else {
        *(unsigned char *)(q + 0x29) = p->m16;
    }
    *(unsigned char *)(q + 0x28) = 1;
    if (p->m4cd < 0) {
        p->m4cd = 1;
    }
    *(unsigned char *)(q + 0x3a) = 0;
    *(unsigned char *)(q + 0x2a) = 0;
    *(unsigned char *)(q + 0x2b) = 0;
    p->m16 = action;
    p->m17 = 0;
    p->m739 = 0;
}


void Em2e_damage_com_damage(classEMNPC_EX *pEm)
{
    EM2E_WORK *w = &pEm->mWork;
    bool end;

    switch (pEm->mRno3) {
    case 0:
        w->m44 = -1;
        if (pEm->m66c != 0) {
            pEm->m66c |= 0x80;
        }
        pEm->mRno3++;
    case 1:
        if (w->m37) {
            if (w->m36 != 0) {
                if (em2e_camera_ctrl(pEm, 1, 1.0f) == 0) {
                    DAT_00523230.aux_control_end();
                    w->m37 = 0;
                }
                w->m36--;
            } else {
                em2e_camera_ctrl(pEm, 1, 0.1f);
                DAT_00523230.aux_control_end();
                w->m37 = 0;
            }
        }
        if (w->m42) {
            pEm->m30 |= 0x2000000000000UL;
        }
        end = false;
        if (pEm->com_damage_move()) {
            end = true;
        }
        if (w->m44 > -1) {
            if (w->m44 != 0) {
                w->m44--;
            } else {
                end = true;
            }
        }
        if (end) {
            pEm->mpMotion->frame_add_set(0, 0);
            pEm->m4cd = 1;
            pEm->m4c9 = 0;
            if (w->m37) {
                em2e_camera_ctrl(pEm, 1, 0.1f);
                DAT_00523230.aux_control_end();
                w->m37 = 0;
            }
            w->m40 = 0;
            w->m42 = 0;
            if (pEm->mLife >= 0) {
                pEm->damage_quit(0);
                if (pEm->m66c == 2) {
                    if (w->m4c == 0) {
                        w->m4d = -1;
                        pEm->m4c8 = 0;
                        if (pEm->m520 != 0) {
                            pEm->m738 = 257;
                        } else {
                            pEm->m738 = 258;
                        }
                    }
                    em2e_set_action(pEm, 46);
                }
            } else {
                pEm->damage_quit(0);
                return;
            }
        }
        break;
    case 2:
        break;
    }
}
