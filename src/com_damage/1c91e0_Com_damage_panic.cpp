#ifndef RECOVERED_COM_DAMAGE_PANIC_CPP
#define RECOVERED_COM_DAMAGE_PANIC_CPP

// Recovered from com_damage.cpp: Com_damage_panic at 0x1c91e0, 164 bytes.
// State 0 requests spline frame-add (2777, 64), bumps the damage rno and falls
// through into state 1, which pre-decrements the damage timer and sets the
// result when it goes negative.  Every path ORs 0x40 into mCondition2 and
// returns the flag.

class classMOTION_SPLINE {
public:
    virtual int check0(int mode);
    virtual int check1(int mode);
    virtual int frame_add_set(int frame, int blend);
};

class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long mCondition2;
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion_spline;
    char pad2[0x666 - 0x220];
    short mCom_damage_timer;
    signed char mCom_damage_rno0;

    void Com_damage_panic();
};

int Com_damage_panic(classCHARACTER *pCom)
{
    unsigned int ret_flag = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        pCom->mpMotion_spline->frame_add_set(2777, 64);
        pCom->mCom_damage_rno0++;
    case 1:
        if (--pCom->mCom_damage_timer < 0)
            ret_flag = 1;
        break;
    default:
        break;
    }
    pCom->mCondition2 |= 0x40UL;
    return ret_flag;
}

#endif
