// Recovered from em40.cpp: em40_dead_reaction_set at 0x3373f0, 352 bytes.
// em40_dead_reaction_set

#ifndef RECOVERED_EM40_DEAD_REACTION_SET_CPP
#define RECOVERED_EM40_DEAD_REACTION_SET_CPP

// em40_dead_reaction_set  0x3373f0  (352 bytes)
// Em40 death reaction: plays the death motion (the alternate one when the
// current motion is 127); a hit by a player-side character also starts a
// hit stop and sets the reaction timer.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
    int motion_no_get(unsigned int no);
};

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mChr_type;        // +0x1
    unsigned char _pad_2[0x21c - 2];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x478 - 0x220];
    classCHARACTER *mpDamage_chr;   // +0x478
    unsigned char _pad_47c[0x4cd - 0x47c];
    unsigned char mReaction_timer;  // +0x4cd
    void hit_stop_init(unsigned int, unsigned int, unsigned int);
};

class classEMNPC_EX : public classCHARACTER {
};

int em40_dead_reaction_set(classEMNPC_EX *pEm, int)
{
    classCHARACTER *pChr;

    pChr = pEm->mpDamage_chr;
    if (pChr) {
        switch (pChr->mChr_type) {
        case 0:
            pChr->hit_stop_init(2, 15, 0);
        case 1:
        case 2:
            switch ((unsigned char)pEm->mpMot->motion_no_get(0)) {
            case 127:
                pEm->mpMot->mot_set(0x1fff0a7f, 0x40000);
                break;
            default:
                pEm->mpMot->mot_set(0x1fff0a80, 0x40000);
                break;
            }
            pEm->mReaction_timer = 15;
            return 0;
        }
    }
    switch ((unsigned char)pEm->mpMot->motion_no_get(0)) {
    case 127:
        pEm->mpMot->mot_set(0x1fff0a7f, 0x40000);
        break;
    default:
        pEm->mpMot->mot_set(0x1fff0a80, 0x40000);
        break;
    }
    return 0;
}

#endif
