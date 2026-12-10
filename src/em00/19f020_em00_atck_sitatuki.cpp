// Recovered from em00.cpp: em00_atck_sitatuki at 0x19f020, 316 bytes.
// small thread: em00_atck_sitatuki

#ifndef RECOVERED_EM00_ATCK_SITATUKI_CPP
#define RECOVERED_EM00_ATCK_SITATUKI_CPP

// em00_atck_sitatuki  0x19f020  (316 bytes)  from em00.cpp
// Attack on a downed target: unarmed em20 kicks and others knee-drop; with
// a two-handed weapon type 23 knee-drops and others use the hammer blow.
// A weapon flagged as unusable (bit 30) ends the action instead.

class classMOTION_SPLINE {
public:
    void frame_add_set(int no, unsigned int frame);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x4e8 - 3];
    unsigned long mAttr;            // +0x4e8
};

class classOBJ_MODEL;

class classCHARACTER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x20 - 3];
    unsigned long mCondition;       // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    classWEAPON *mpWeapon[2];       // +0x51c
    void com_attack_param_set(void);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *pTarget, int angle);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x69c];
    classOBJ_MODEL *mpCharacter_target; // +0x69c
};

void em20_sitatuki_kick(classEMNPC_EX *, classEM_CONTROLLER *);
void em00_sitatuki_kneedrop(classEMNPC_EX *, classEM_CONTROLLER *);
void em00_sitatuki_hammer(classEMNPC_EX *, classEM_CONTROLLER *);
void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

void em00_atck_sitatuki(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->mpWeapon[0] == 0) {
        if (pEm->mId == 32)
            em20_sitatuki_kick(pEm, pCtrl);
        else
            em00_sitatuki_kneedrop(pEm, pCtrl);
    } else if (pEm->mpWeapon[0]->mAttr & 0x40000000) {
        pEm->mpMotion_spline->frame_add_set(0, 0);
        Human_action_end(pEm, pCtrl);
        return;
    } else {
        switch (pEm->mpWeapon[0]->mAttr & 3) {
        case 3:
            if (pEm->mpWeapon[0]->mId == 23)
                em00_sitatuki_kneedrop(pEm, pCtrl);
            else
                em00_sitatuki_hammer(pEm, pCtrl);
            break;
        default:
            if (pEm->mId == 32)
                em20_sitatuki_kick(pEm, pCtrl);
            else
                em00_sitatuki_kneedrop(pEm, pCtrl);
            break;
        }
    }
    pEm->mCondition |= 0x200000000UL;
    pEm->com_attack_param_set();
    pEm->em_com_attack_horming(pCtrl->mpCharacter_target, 64);
}

#endif
