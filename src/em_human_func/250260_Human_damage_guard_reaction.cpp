// Recovered from em_human_func.cpp: Human_damage_guard_reaction at 0x250260, 420 bytes.
// guard damage reaction; inlines Human_damage_quit (real fn 0x250a00, gives the redundant pCtrl recheck) and an attack-end bool inline (22 words off without it)

// Human_damage_guard_reaction  0x250260  (420 bytes)
// Guarded-hit reaction for human enemies: plays the guard damage motion and,
// when it ends, either counterattacks with the weapon in hand or resumes the
// controller; without a controller it just quits the damage state.

#ifndef RECOVERED_HUMAN_DAMAGE_GUARD_REACTION_CPP
#define RECOVERED_HUMAN_DAMAGE_GUARD_REACTION_CPP

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int attr);
};

class classEM_CTRLCODE {
public:
    void thread_chg_reserve_cancel();
    void thread_mask(int no);
    void thread_unmask(int no);
};

class classEM_CONTROLLER : public classEM_CTRLCODE {
public:
    void ctrl_resume();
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

inline int Human_guard_attack_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->com_attack_move()) {
        pEm->mpMot->frame_add_set(0, 0);
        pCtrl->thread_unmask(0);
        return 1;
    }
    return 0;
}

void Human_damage_guard_reaction(classEMNPC_EX *pEm)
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
        pEm->com_damage_init(15, pEm->mDamage_type, 0, 10, 0);
        pEm->mDamage_rno1++;
    case 1:
        if (pEm->com_damage_move()) {
            pEm->mpMot->frame_add_set(0, 0);
            pEm->mAttack_hit_flag &= 0x3f;
            pEm->mReaction_timer = 0;
            type = Human_wep_hand_check(pEm, pCtrl);
            if (type) {
                pEm->com_attack_init(31, type - 1, 0);
                pCtrl->thread_mask(0);
                pEm->mDamage_rno1 = 2;
            } else {
                pEm->move_start(1);
                pCtrl->ctrl_resume();
            }
        }
        break;
    case 2:
        if (Human_guard_attack_end(pEm, pCtrl)) {
            pEm->move_start(1);
            pCtrl->ctrl_resume();
        }
        break;
    }
}

#endif
