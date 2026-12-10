// Recovered from em42.cpp: em42_damage_leg at 0x38df60, 456 bytes.
// em42_damage_leg: switch cases in reverse source order

#ifndef RECOVERED_EM42_DAMAGE_LEG_CPP
#define RECOVERED_EM42_DAMAGE_LEG_CPP

// em42_damage_leg (0x38df60): the leg-hit reaction. On entry it turns the
// neck, drops the weapon motion, plays the hit voice and picks the leg
// damage motion for the hit side; when the motion ends it clears the
// damage flags and leaves the damage state.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;               // +0x01
    unsigned char mId;                  // +0x02
    unsigned char _pad_3[0xe0 - 3];
    unsigned char *mpPl;                // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    unsigned char m4c9;                 // +0x4c9
    unsigned char _pad_4ca[0x4cd - 0x4ca];
    unsigned char m4cd;                 // +0x4cd
    unsigned char _pad_4ce[0x73b - 0x4ce];
    unsigned char mAct_rno;             // +0x73b
    unsigned char _pad_73c[0x750 - 0x73c];
    unsigned short m750;                // +0x750

    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    void motion_adj_neck_dir(int);
    void damage_quit(int);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

struct EM42_WORK {
    char pad0[0x27];
    unsigned char m27;
    unsigned char m28;
};

extern EM42_WORK *DAT_004b1f0c __attribute__((section(".sdata")));

void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void em42_damage_leg(classEMNPC_EX *pEm)
{
    DAT_004b1f0c = (EM42_WORK *)((char *)pEm + 0x9a0);
    switch (pEm->mAct_rno) {
    case 0:
        pEm->mAct_rno++;
        pEm->m750 = 1;
        pEm->motion_adj_neck_dir(9);
        pEm->com_wep_ex_motion_set(0, 0);
        se_call_setid_com(0x542090c, (unsigned int)pEm, pEm->mGroup, pEm->mId,
                          (float *)(pEm->mpPl + 0x530), 0, 0, 0);
        switch (DAT_004b1f0c->m27) {
        case 3:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion->set(0xa42, 64);
            break;
        case 4:
            DAT_004b1f0c->m28 = 1;
            pEm->mpMotion->set(0xa43, 64);
            break;
        case 1:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion->set(0xa40, 64);
            break;
        case 2:
            DAT_004b1f0c->m28 = 1;
            pEm->mpMotion->set(0xa41, 64);
            break;
        default:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion->set(0xa40, 64);
            break;
        }
        break;
    case 1:
        if (pEm->mpMotion->end_check(0)) {
            pEm->m4cd = 0;
            pEm->m4c9 = 0;
            pEm->damage_quit(1);
        }
        break;
    }
}

#endif
