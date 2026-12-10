#ifndef RECOVERED_OM05_MOVE_CPP
#define RECOVERED_OM05_MOVE_CPP

// Recovered from om05.cpp: om05_move at 0x1b3000, 176 bytes.
// Dispatches the gate state byte +0x16 to the wait/open/explode leaves
// (0x1b29d0/0x1b2640/0x1b2420), bumps the +0x270 short, then sets hit-work
// byte 0 of the classHIT subobject at +0x430 to 0 when the +0x4cd flag is set
// and to 1 otherwise.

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
    char pad1[0x270 - 0x17];
    short m270;
    char pad2[0x430 - 0x272];
    classHIT mHit;
    char pad3[0x4cd - 0x434];
    signed char m4cd;
};

extern "C" void om05_gate_wait(classOM *);
extern "C" void om05_gate_open(classOM *);
extern "C" void om05_gate_explode(classOM *);

void om05_move(classOM *pOm)
{
    switch (pOm->m16) {
    case 0:
        om05_gate_wait(pOm);
        break;
    case 1:
        om05_gate_open(pOm);
        break;
    case 2:
        om05_gate_explode(pOm);
        break;
    }
    pOm->m270++;
    if (pOm->m4cd != 0)
        pOm->mHit.get_hit_work_adr(0)->m0 = 0;
    else
        pOm->mHit.get_hit_work_adr(0)->m0 = 1;
}

#endif
