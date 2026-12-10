#ifndef RECOVERED_OM03_MOVE_CPP
#define RECOVERED_OM03_MOVE_CPP

// Recovered from om03.cpp: om03_move at 0x1d9d40, 152 bytes.
// State 0 waits, state 2 explodes (default does nothing), then the +0x270
// timer increments and hit work 0's be_flag becomes 0 when mMuteki_flag is
// set, else 1.
//
// Both stores must use the direct call->member form; keeping the HIT_WORK
// pointer in a local changes the register allocation and the jal schedule.

struct HIT_WORK {
    unsigned char be_flag;
};

class classOM;

class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    classOM *mpParent;

    HIT_WORK *get_hit_work_adr(int id);
};

class classOM {
public:
    char pad0[0x14];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    char pad1[0x270 - 0x17];
    short mTimer0;
    char pad2[0x430 - 0x272];
    classHIT mHit;
    char pad3[0x4cd - 0x43c];
    signed char mMuteki_flag;
};

void om03_wait(classOM *pOm);
void om03_explode(classOM *pOm);

void om03_move(classOM *pOm)
{
    switch (pOm->mRno2) {
    case 0:
        om03_wait(pOm);
        break;
    case 2:
        om03_explode(pOm);
        break;
    default:
        break;
    }
    pOm->mTimer0++;
    if (pOm->mMuteki_flag != 0)
        pOm->mHit.get_hit_work_adr(0)->be_flag = 0;
    else
        pOm->mHit.get_hit_work_adr(0)->be_flag = 1;
}

#endif
