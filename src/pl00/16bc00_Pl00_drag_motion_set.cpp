#ifndef RECOVERED_PL00_DRAG_MOTION_SET_CPP
#define RECOVERED_PL00_DRAG_MOTION_SET_CPP

// Recovered from pl00.cpp: Pl00_drag_motion_set at 0x16bc00, 172 bytes.
// Switches on the low three bits of the 64-bit PL00_WORK condition at +0x448
// and requests one of three spline frames (0xa3c for 0, 0xab7 for 1/3,
// 0xa39 for 2), always with blend 64.  The spline object is at +0x21c and
// frame_add_set is its third virtual (vtable +0x10).

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual void v1();
    virtual void frame_add_set(int frame, int blend);
};

class PL00_WORK {
public:
    char pad0[0x448];
    unsigned long mCondition;
};

class classPLAYER {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion_spline;
    char pad1[0x484 - 0x220];
    PL00_WORK *mpWork;
};

void Pl00_drag_motion_set(classPLAYER *pPl)
{
    switch (pPl->mpWork->mCondition & 7) {
    case 0:
        pPl->mpMotion_spline->frame_add_set(0xa3c, 64);
        break;
    case 1:
    case 3:
        pPl->mpMotion_spline->frame_add_set(0xab7, 64);
        break;
    case 2:
        pPl->mpMotion_spline->frame_add_set(0xa39, 64);
        break;
    default:
        break;
    }
}

#endif
