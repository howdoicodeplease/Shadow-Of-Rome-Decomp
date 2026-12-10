// Recovered from em_human_func.cpp: Human_damage_emc_damage at 0x250410, 612 bytes.
// small clean C

// Human_damage_emc_damage  0x250410  (612 bytes)
// Controller-script damage for human enemies: runs the controller's special
// thread (sp1) each frame and its think hooks until the script flags the end,
// then counterattacks with the weapon in hand or quits the damage state;
// after the counterattack ends it quits the damage state too.

#ifndef RECOVERED_HUMAN_DAMAGE_EMC_DAMAGE_CPP
#define RECOVERED_HUMAN_DAMAGE_EMC_DAMAGE_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int attr);
    int motion_no_get(unsigned int);
};

class classEM_CTRLCODE {
public:
    unsigned char _pad_0[0x62c];
    int mThink_no;                  // +0x62c
    unsigned char _pad_630[0x634 - 0x630];
    signed char mSp1_req;           // +0x634
    unsigned char _pad_635[0x63f - 0x635];
    unsigned char mSp1_exec;        // +0x63f
    unsigned char _pad_640[0xb8b - 0x640];
    signed char mSp1_end;           // +0xb8b
    void thread_chg_reserve_cancel();
    void thread_reset(int);
    void emc_main_sp1_exec();
    void thread_mask(int no);
    void thread_unmask(int no);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    void ctrl_resume();
    void after_sp1();
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x21c];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    unsigned char mReaction_timer;  // +0x4cd
    unsigned char _pad_4ce[0x71d - 0x4ce];
    unsigned char mAttack_hit_flag; // +0x71d
    unsigned char _pad_71e[0x739 - 0x71e];
    unsigned char mDamage_rno1;     // +0x739
    unsigned char _pad_73a;
    unsigned char mDamage_type;     // +0x73b
    unsigned char _pad_73c[0x78b - 0x73c];
    signed char mThread_keep;       // +0x78b
    unsigned char _pad_78c[0xa00 - 0x78c];
    classEM_CONTROLLER *mpCtrl;     // +0xa00
    unsigned char _pad_a04[0xa14 - 0xa04];
    void (*mpThink)(class classEMNPC_EX *);                 // +0xa14
    unsigned char _pad_a18[4];
    void (*mpMot_think)(class classEMNPC_EX *, unsigned char); // +0xa1c

    void com_damage_init(int, int, int, int, signed char);
    int com_damage_move();
    void com_attack_init(int, int, int);
    int com_attack_move();
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void damage_quit(int);
    void move_start(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

int Human_wep_hand_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

extern void (*DAT_00458ff0[])(classEMNPC_EX *, classEM_CONTROLLER *);

inline void Human_damage_quit(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl = pEm->mpCtrl;

    if (pCtrl) {
        if (!pEm->mThread_keep) {
            pCtrl->thread_chg_reserve_cancel();
        }
        pCtrl->ctrl_resume();
    }
    pEm->damage_quit(1);
}

inline int Human_attack_end_check(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->com_attack_move()) {
        pEm->mpMot->frame_add_set(0, 0);
        pCtrl->thread_unmask(0);
        return 1;
    }
    return 0;
}

void Human_damage_emc_damage(classEMNPC_EX *pEm)
{
    classEM_CONTROLLER *pCtrl;
    int type;

    pCtrl = pEm->mpCtrl;
    if (!pCtrl) {
        Human_damage_quit(pEm);
        return;
    }
    switch (pEm->mDamage_rno1) {
    case 0:
        pCtrl->thread_reset(4);
        pCtrl->mSp1_end = 0;
        pEm->mDamage_rno1++;
    case 1:
        pCtrl->mSp1_exec = 1;
        pCtrl->emc_main_sp1_exec();
        pCtrl->after_sp1();
        if (!pCtrl->mSp1_end && (pCtrl->mSp1_req != 0) != 0) {
            if (!pEm->mpThink) {
                if (pEm->mpCtrl) {
                    DAT_00458ff0[pEm->mpCtrl->mThink_no](pEm, pEm->mpCtrl);
                    if (pEm->mpMot_think)
                        pEm->mpMot_think(pEm, (unsigned char)pEm->mpMot->motion_no_get(0));
                }
            } else {
                pEm->mpThink(pEm);
            }
        }
        if (pCtrl->mSp1_end) {
            pEm->mReaction_timer = 0;
            type = Human_wep_hand_check(pEm, pCtrl);
            if (type) {
                pEm->com_attack_init(31, type - 1, 0);
                pCtrl->thread_mask(0);
                pEm->mDamage_rno1 = 2;
            } else {
                Human_damage_quit(pEm);
            }
        }
        break;
    case 2:
        if (Human_attack_end_check(pEm, pCtrl)) {
            Human_damage_quit(pEm);
        }
        break;
    }
}

#endif
