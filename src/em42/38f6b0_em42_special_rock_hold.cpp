// Recovered from em42.cpp: em42_special_rock_hold at 0x38f6b0, 388 bytes.
// exact

#ifndef RECOVERED_EM42_SPECIAL_ROCK_HOLD_CPP
#define RECOVERED_EM42_SPECIAL_ROCK_HOLD_CPP

// em42_special_rock_hold (0x38f6b0): picks up the rock when the motion's
// hold sequence fires and the rock lies within 250 units.

class classPLAYER;

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int no, int attr);
    unsigned int seq_get(unsigned int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0xe0];
    unsigned char *mpPl;                // +0xe0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x73b - 0x220];
    unsigned char mAct_rno;             // +0x73b

    void com_wep_ex_motion_set(int, int);
};

class classEMNPC_CORE : public classCHARACTER {
};

class classWEAPON {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    classEMNPC_CORE *mpOwner;             // +0x384
    unsigned char _pad_388[0x395 - 0x388];
    unsigned char mHand;                // +0x395
    signed char m396;                   // +0x396
    unsigned char _pad_397[0x4e8 - 0x397];
    unsigned long mAttr;                // +0x4e8

    void status_set(int);
};

struct EM42_WORK {
    char pad0[8];
    unsigned char m8;
    char pad9[0x2a - 9];
    unsigned char m2a;
    char pad2b[0x30 - 0x2b];
    classWEAPON *mpRock;
};

extern EM42_WORK *DAT_004b1f0c __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;

float Vu0_distance(float *, float *);

void em42_special_rock_hold(classEMNPC_CORE *pEm)
{
    classWEAPON *pRock;
    float dist;

    DAT_004e69e0.get_pl_work_adr(0, 0);
    pRock = DAT_004b1f0c->mpRock;
    switch (pEm->mAct_rno) {
    case 0:
        pEm->mAct_rno++;
        DAT_004b1f0c->m8 = 1;
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->mpMotion->set(0xa19, 64);
        break;
    case 1:
        if (!DAT_004b1f0c->m2a && (pEm->mpMotion->seq_get(0) & 0x40000)) {
            dist = Vu0_distance(pRock->mPos, (float *)(pEm->mpPl + 0x830));
            if (dist < 250.0f) {
                pRock->status_set(2);
                pRock->mpOwner = pEm;
                pRock->m396 = -1;
                switch (pRock->mAttr & 3) {
                case 1:
                case 3:
                    pRock->mHand = 0;
                    break;
                case 2:
                    pRock->mHand = 1;
                    break;
                }
                DAT_004b1f0c->m2a = 1;
            }
        }
        if (pEm->mpMotion->end_check(0))
            DAT_004b1f0c->m8 = 0;
        break;
    }
}

#endif
