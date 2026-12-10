// Recovered from om04.cpp: om04_move at 0x1e5b90, 220 bytes.
// om05 sibling

// Recovered from om04.cpp: om04_move at 0x1e5b90, 220 bytes.
// Dispatches the state byte +0x16 to the wait/open/explode/damage leaves,
// sets hit-work byte 0 of the classHIT at +0x430 from the +0x4cd flag, then
// clears the +0x5a0 damage block. Same shape as om05_move (0x1b3000).

#ifndef RECOVERED_OM04_MOVE_CPP
#define RECOVERED_OM04_MOVE_CPP

struct HIT_WORK {
    unsigned char m0;
};

class classHIT {
public:
    int mCount;
    HIT_WORK *get_hit_work_adr(int id);
};

class classOM {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x430 - 0x17];
    classHIT mHit;
    char pad3[0x4cd - 0x434];
    signed char m4cd;
    char pad4[0x5a0 - 0x4ce];
    unsigned char m5a0;
    unsigned char m5a1;
    short m5a2;
    int m5a4;
};

void om04_wait(classOM *);
void om04_open(classOM *);
void om04_explode(classOM *);
void om04_damage(classOM *);

void om04_move(classOM *pOm)
{
    switch (pOm->m16) {
    case 0:
        om04_wait(pOm);
        break;
    case 1:
        om04_open(pOm);
        break;
    case 2:
        om04_explode(pOm);
        break;
    case 3:
        om04_damage(pOm);
        break;
    }
    if (pOm->m4cd != 0)
        pOm->mHit.get_hit_work_adr(0)->m0 = 0;
    else
        pOm->mHit.get_hit_work_adr(0)->m0 = 1;
    pOm->m5a0 = 0;
    pOm->m5a1 = 0;
    pOm->m5a2 = 0;
    pOm->m5a4 = 0;
}

#endif
