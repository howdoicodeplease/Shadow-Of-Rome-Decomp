// Recovered from om5d.cpp: om5d_move at 0x3d8de0, 232 bytes.
// small thread: om5d_move

#ifndef RECOVERED_OM5D_MOVE_CPP
#define RECOVERED_OM5D_MOVE_CPP

// om5d_move  0x3d8de0  (232 bytes)  from om5d.cpp
// Object 5d state step: while idle it clears every hit work slot and
// waits for its scenario flag (bit 102 + mFree0) to start firing; in the
// firing state it runs om5d_fire.

struct HIT_WORK {
    unsigned char mFlag; // +0x0
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int id);
};

struct HIT_INFO {
    unsigned char _pad_0[0xe];
    unsigned char mNum; // +0xe
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0; // +0x14
    unsigned char mRno1; // +0x15
    unsigned char mRno2; // +0x16
    unsigned char mRno3; // +0x17
    unsigned char mFree0; // +0x18
    unsigned char _pad_19[0x430 - 0x19];
    classHIT mHit; // +0x430
    unsigned char _pad_431[0x780 - 0x431];
    HIT_INFO mHit_info; // +0x780
};

extern unsigned int DAT_00552230[];

void om5d_fire(classOM *);

void om5d_move(classOM *pOm)
{
    HIT_INFO *pInfo;
    int i;
    unsigned int no;
    unsigned int *p;

    switch (pOm->mRno2) {
    case 0:
        pInfo = &pOm->mHit_info;
        for (i = 0; i < pInfo->mNum; i++)
            pOm->mHit.get_hit_work_adr(i)->mFlag = 0;
        no = pOm->mFree0 + 102;
        p = &DAT_00552230[no >> 5];
        if (*p & (1 << (no & 31))) {
            pOm->mRno0 = 1;
            pOm->mRno1 = 1;
            pOm->mRno2 = 1;
            pOm->mRno3 = 0;
        }
        break;
    case 1:
        om5d_fire(pOm);
        break;
    }
}

#endif
