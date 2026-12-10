// Recovered from ctrl07.cpp: ctrl07_move_main at 0x30c750, 180 bytes.
// small thread clean C

#ifndef RECOVERED_CTRL07_MOVE_MAIN_CPP
#define RECOVERED_CTRL07_MOVE_MAIN_CPP

// ctrl07_move_main  0x30c750  (180 bytes)  from ctrl07.cpp
// Counts mTimer0 down; at 0 the controller moves to state 2, otherwise both
// hit-work sizes grow by 10 per elapsed frame of 15.

struct HIT_WORK {
    char pad0[0x14];
    float m14;
    float m18;
};

class classCTRL;

class classHIT {
public:
    int mWork_num;
    HIT_WORK *mpWork_adr;
    classCTRL *mpParent;

    HIT_WORK *get_hit_work_adr(int id);
};

class classCTRL {
public:
    char pad0[0x15];
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad1[0x270 - 0x18];
    short mTimer0;
    char pad2[0x384 - 0x272];
    classHIT mHit;
};

void ctrl07_move_main(classCTRL *pCtrl)
{
    if (--pCtrl->mTimer0 == 0) {
        pCtrl->mRno1 = 2;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
        return;
    }
    pCtrl->mHit.get_hit_work_adr(0)->m14 = (float)((15 - pCtrl->mTimer0) * 10);
    pCtrl->mHit.get_hit_work_adr(0)->m18 = (float)((15 - pCtrl->mTimer0) * 10);
}

#endif
