#ifndef RECOVERED_EM40_PLAY_MOT_CPP
#define RECOVERED_EM40_PLAY_MOT_CPP

// Recovered from em40.cpp: em40_play_mot at 0x33b870, 172 bytes.
// Id 2 (only when the +0x2 byte is 0x4b) initialises the attack params
// (0x1b9b10, mode 0, type 4), clears HIT_WORK bytes 1..count-1 and sets the
// byte selected by +0x63d to 1; id 17 is an explicit empty case, listed before
// id 2 in the source so MWCC tests 2 first.

struct HIT_WORK {
    unsigned char m0;
};

class classHIT {
public:
    int mCount;
    HIT_WORK *get_hit_work_adr(int id);
};

class classEMNPC_EX {
public:
    char pad0[0x2];
    unsigned char m2;
    char pad1[0x638 - 0x3];
    classHIT *mpHit;
    char pad2[0x63d - 0x63c];
    unsigned char m63d;
};

extern "C" void com_attack_param_init(void *pCh, int mode, int type);

void em40_play_mot(classEMNPC_EX *pEm, int id)
{
    int count;

    switch (id) {
    case 17:
        break;
    case 2:
        if (pEm->m2 == 0x4b) {
            com_attack_param_init(pEm, 0, 4);
            for (count = 1; count < pEm->mpHit->mCount; count++)
                pEm->mpHit->get_hit_work_adr(count)->m0 = 0;
            pEm->mpHit->get_hit_work_adr(pEm->m63d)->m0 = 1;
        }
        break;
    }
}

#endif
