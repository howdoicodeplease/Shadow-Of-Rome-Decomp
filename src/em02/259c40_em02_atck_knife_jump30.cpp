#ifndef RECOVERED_C_EM02_EM02_ATC_KNIFE_JUMP30_CPP
#define RECOVERED_C_EM02_EM02_ATC_KNIFE_JUMP30_CPP

// Recovered from em02.cpp: em02_atck_knife_jump30 at 0x259c40, 116 bytes.
// Calls the second virtual method of pEm->mpMotion (+0x21c) with 0; if it
// returns non-zero, runs that object's frame_add_set(0, 0), increments
// pCtrl->m631 and calls Human_action_end(pEm, pCtrl).
//
// The vtable dispatch needs a real virtual method: MWCC lays the first
// virtual at vtable+8 and the second at +0xc, which is exactly the
// `lw t9,0(a0); lw t9,12(t9); jalr t9` sequence.  Taking the function
// pointer by hand shifts the argument-register setup.

class classMOTION_SPLINE {
public:
    virtual int check0(int mode);
    virtual int check1(int mode);
    void frame_add_set(int add, unsigned int work_attr);
};

class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char m631;
};

class classEMNPC_EX {
public:
    char pad0[0x21c];
    classMOTION_SPLINE *mpMotion;
};

extern void Human_action_end(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl);

void em02_atck_knife_jump30(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    if (pEm->mpMotion->check1(0) == 0)
        return;
    pEm->mpMotion->frame_add_set(0, 0);
    pCtrl->m631++;
    Human_action_end(pEm, pCtrl);
}

#endif
