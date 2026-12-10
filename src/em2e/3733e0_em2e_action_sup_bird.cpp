// Recovered from em2e.cpp: em2e_action_sup_bird at 0x3733e0, 288 bytes.
// em2e_action_sup_bird

#ifndef RECOVERED_EM2E_ACTION_SUP_BIRD_CPP
#define RECOVERED_EM2E_ACTION_SUP_BIRD_CPP

// em2e_action_sup_bird  0x3733e0  (288 bytes)
// Em2e action: plays the bird-summon motion facing the player, summons the
// birds once the motion passes frame 40, and flags the end of the motion.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(int mot, int hframe);
    unsigned int frame_no_get(unsigned int no);
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x17];
    unsigned char mRno0;            // +0x17
    unsigned char _pad_18[2];
    unsigned char mFlag1a;          // +0x1a
    unsigned char _pad_1b[0x20 - 0x1b];
    unsigned long mAttr;            // +0x20
};

extern classOBJ_MODEL *DAT_004e6e60;

class classCHARACTER : public classOBJ_MODEL {
public:
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x514 - 0x220];
    classOBJ_MODEL *mpTarget;       // +0x514
    unsigned char _pad_518[0x739 - 0x518];
    unsigned char mMot_end;         // +0x739
    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void em_com_attack_horming(classOBJ_MODEL *pTarget, int spd);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

int em2e_bird_num_ck(classEMNPC_EX *pEm, unsigned char num);
void em2e_set_bird(classEMNPC_EX *pEm, unsigned char num);

void em2e_action_sup_bird(classEMNPC_EX *pEm)
{
    pEm->mAttr |= 0x40000000;
    switch (pEm->mRno0) {
    case 0:
        pEm->mpTarget = DAT_004e6e60;
        pEm->com_wep_ex_motion_set(4, 111);
        pEm->mpMot->mot_set(208, 64);
        pEm->mRno0++;
        break;
    case 1:
        if (pEm->mpMot->frame_no_get(0) > 40) {
            pEm->mFlag1a |= 2;
            if (!em2e_bird_num_ck(pEm, 2))
                em2e_set_bird(pEm, 2);
            pEm->mRno0++;
        }
    case 2:
        if (pEm->mpMot->end_check(0))
            pEm->mMot_end = 1;
        break;
    }
    if (pEm->mpTarget)
        pEm->em_com_attack_horming(pEm->mpTarget, 96);
}

#endif
