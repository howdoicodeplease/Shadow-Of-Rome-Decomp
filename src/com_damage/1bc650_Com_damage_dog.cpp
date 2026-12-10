#ifndef RECOVERED_COM_DAMAGE_DOG_CPP
#define RECOVERED_COM_DAMAGE_DOG_CPP

// Recovered from com_damage.cpp: Com_damage_dog at 0x1bc650, 172 bytes.
// State 0 requests spline frame-add (2568, 64), ORs bit 0 into mCondition2 and
// bumps the damage rno, then falls into state 1, which probes the spline's
// second virtual with 0 and sets the result on success.  Every path ORs bit 1
// into mCondition2 and returns the flag.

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
    char pad2[0x668 - 0x220];
    signed char mCom_damage_rno0;
};

int Com_damage_dog(classCHARACTER *pCom)
{
    unsigned int ret_flag = 0;

    switch (pCom->mCom_damage_rno0) {
    case 0:
        pCom->mpMotion_spline->frame_add_set(2568, 64);
        pCom->mCondition2 |= 1;
        pCom->mCom_damage_rno0++;
    case 1:
        if (pCom->mpMotion_spline->check1(0) != 0)
            ret_flag = 1;
        break;
    default:
        break;
    }
    pCom->mCondition2 |= 2;
    return ret_flag;
}

#endif
