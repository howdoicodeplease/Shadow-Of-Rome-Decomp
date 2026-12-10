#ifndef RECOVERED_C_NOISE_SPOT_MAN_MOVE_CPP
#define RECOVERED_C_NOISE_SPOT_MAN_MOVE_CPP

// Recovered from c_noise_spot_man.cpp: classNOISE_SPOT_MAN::move at 0x212820,
// 172 bytes.  Walks the mpSpot_work_tag list; each NOISE_SPOT_WORK with a
// nonzero +0xc timer is decremented, otherwise it is unlinked from the
// pPrev/pNext list (updating the +0/+4 head/tail) and freed through the
// classHEAP at 0x4bd6c0.  The test must be written 	imer == 0 so the
// removal stays inline and the decrement goes out-of-line.

class classHEAP {
public:
    void free(void *pWork);
};

struct NOISE_SPOT_WORK {
    NOISE_SPOT_WORK *pPrev;
    NOISE_SPOT_WORK *pNext;
    float rad;
    short timer;
    signed char all_check_flag;
    char reserved;
    float pos_x;
    float pos_y;
    float pos_z;
};

class classNOISE_SPOT_MAN {
public:
    NOISE_SPOT_WORK *mpSpot_work_tag;
    NOISE_SPOT_WORK *mpSpot_work_last;

    void move();
};

extern char DAT_004bd6c0[] __attribute__((section(".data")));

void classNOISE_SPOT_MAN::move()
{
    NOISE_SPOT_WORK *pWork;
    NOISE_SPOT_WORK *pNow;

    pWork = mpSpot_work_tag;
    while (pWork != 0) {
        pNow = pWork;
        pWork = pNow->pNext;
        if (pNow->timer == 0) {
            if (pNow->pPrev == 0)
                mpSpot_work_tag = pWork;
            else
                pNow->pPrev->pNext = pWork;
            if (pNow->pNext == 0)
                mpSpot_work_last = pNow->pPrev;
            else
                pNow->pNext->pPrev = pNow->pPrev;
            if (pNow != 0)
                ((classHEAP *)DAT_004bd6c0)->free(pNow);
        }
        else {
            pNow->timer--;
        }
    }
}

#endif
