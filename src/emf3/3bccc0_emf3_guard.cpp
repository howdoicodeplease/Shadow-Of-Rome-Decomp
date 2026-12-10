// emf3_guard  0x3bccc0  (264 B)  from emf3.cpp
// EMF3 guard state update, a sibling of em2e_guard.  State 0 checks the pointer
// at +0x51c: non-null selects com_wep_ex_motion_set(1,0), motion f2(2783,64)
// and m4c9 = 1; null selects com_wep_ex_motion_set(4,106), f2(2780,64) and
// m4c9 = 0.  It then increments m17.  State 1 adds the signed-short result of
// Calc_homing_dir_y(pEm+0x90, m514+0x90, mB2, 20) to mB2, then calls motion
// f1(0); on success it clears m4c9 and sets m739 = 1.
//
// The only differences from the verified em2e_guard are the +0x51c branch and
// the two motion action pairs; the state-0 frame/action order, vtable slots
// (+12 = f1, +16 = f2), mB2 signed-short add and m739 tail are shared.  Verified
// byte-exact.

class classCHARACTER {
public:
    void com_wep_ex_motion_set(int, int);
};

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
};

class classEMNPC_EX {
public:
    char pad17[0x17];
    unsigned char m17;
    char padb2[0xb2 - 0x18];
    short mB2;
    char pad21c[0x21c - 0xb4];
    classMOTION_SPLINE *m21c;
    char pad4c9[0x4c9 - 0x220];
    signed char m4c9;
    char pad514[0x514 - 0x4ca];
    void *m514;
    char pad51c[0x51c - 0x518];
    int m51c;
    char pad739[0x739 - 0x520];
    unsigned char m739;
};

short Calc_homing_dir_y(float *, float *, short, short);

void emf3_guard(classEMNPC_EX *pEm)
{
    short add;
    switch (pEm->m17) {
    case 0:
        if (pEm->m51c != 0) {
            ((classCHARACTER *)pEm)->com_wep_ex_motion_set(1, 0);
            pEm->m21c->f2(2783, 64);
            pEm->m4c9 = 1;
        }
        else {
            ((classCHARACTER *)pEm)->com_wep_ex_motion_set(4, 106);
            pEm->m21c->f2(2780, 64);
            pEm->m4c9 = 0;
        }
        pEm->m17++;
        break;
    case 1:
        add = Calc_homing_dir_y((float *)((char *)pEm + 0x90),
                                (float *)((char *)pEm->m514 + 0x90),
                                pEm->mB2, 20);
        pEm->mB2 += add;
        if (pEm->m21c->f1(0)) {
            pEm->m4c9 = 0;
            pEm->m739 = 1;
        }
        break;
    }
}
