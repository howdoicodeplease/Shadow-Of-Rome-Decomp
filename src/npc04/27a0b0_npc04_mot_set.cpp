// Recovered from npc04.cpp: npc04_mot_set at 0x27a0b0, 520 bytes.
// small clean C

#ifndef RECOVERED_NPC04_MOT_SET_CPP
#define RECOVERED_NPC04_MOT_SET_CPP

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_EX {
public:
    unsigned char _pad_0;
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x90 - 3];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x3a6 - 0x220];
    short mSe_flag;                 // +0x3a6
};

extern void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

void npc04_mot_set(classEMNPC_EX *pNpc, int id, unsigned int hfrm, unsigned int attr)
{
    switch (id) {
    case 0:
        pNpc->mpMotion_spline->set(hfrm << 8, attr);
        break;
    case 1:
    case 9:
    case 8:
        pNpc->mpMotion_spline->set(hfrm << 8 | 0x10, attr);
        break;
    case 5:
        pNpc->mpMotion_spline->set(hfrm << 8 | 0x10, attr);
        break;
    case 6:
    case 7:
        pNpc->mpMotion_spline->set(hfrm << 8, attr);
        break;
    case 10:
        pNpc->mpMotion_spline->set(hfrm << 8, attr);
        break;
    case 15:
        pNpc->mpMotion_spline->set(hfrm << 8, attr);
        break;
    case 16:
    case 17:
    case 18:
    case 19:
        pNpc->mpMotion_spline->set(hfrm << 8 | 0x10, attr);
        break;
    case 20:
        pNpc->mpMotion_spline->set(hfrm << 8, attr);
        if (!(pNpc->mSe_flag & 0x8000)) {
            se_call_setid_com(0x100090f, (unsigned int)pNpc, pNpc->mGroup, pNpc->mId, pNpc->mPos, 0, 0, 0);
            pNpc->mSe_flag |= 0x8000;
        }
        break;
    }
}

#endif
