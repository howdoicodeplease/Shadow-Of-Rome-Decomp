// em2e_guard  0x372920  (256 B)  from em2e.cpp
// Guard-state update.  Case 0 bumps m17, sets pFree[0x31] = 4, calls
// com_wep_ex_motion_set(this, 4, 106) and the motion spline's virtual method
// at vtable+16 with (2780, 64).  Case 1 adds the signed-short result of
// Calc_homing_dir_y(pEm+0x90, m514+0x90, mB2, 20) to mB2, then calls the
// motion spline's virtual method at vtable+12 with 0; a nonzero result clears
// m4c9, sets m739 and returns.  After the switch, m4c9 is 50 when m520 is
// nonzero (otherwise 1) and m20 gets 0x20000000.
//
// Three details are load-bearing:
//  - the case-0 state write is `m17++`, not `m17 = 1`;
//  - com_wep_ex_motion_set's third argument is the literal 106, not pFree;
//  - MWCC's vtable carries an 8-byte header, so the retail offsets 16 and 12
//    are virtual methods 2 and 1 (f2(int,int) and f1(int)), not methods 4/3.
// The final flag is 0x20000000 (lui+or), not 0x2000 (ori).  Verified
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
    char pad20[0x20 - 0x18];
    unsigned long m20;
    char padb2[0xb2 - 0x28];
    short mB2;
    char pad21c[0x21c - 0xb4];
    classMOTION_SPLINE *m21c;
    char pad4c9[0x4c9 - 0x220];
    signed char m4c9;
    char pad514[0x514 - 0x4ca];
    void *m514;
    char pad520[0x520 - 0x518];
    unsigned int m520;
    char pad739[0x739 - 0x524];
    unsigned char m739;
    char pad9a0[0x9a0 - 0x73a];
    char m9a0[0x40];
};

short Calc_homing_dir_y(float *, float *, short, short);

void em2e_guard(classEMNPC_EX *pEm)
{
    char *pFree = (char *)pEm + 0x9a0;
    short add;
    switch (pEm->m17) {
    case 0:
        pEm->m17++;
        pFree[0x31] = 4;
        ((classCHARACTER *)pEm)->com_wep_ex_motion_set(4, 106);
        pEm->m21c->f2(2780, 64);
        break;
    case 1:
        add = Calc_homing_dir_y((float *)((char *)pEm + 0x90),
                                (float *)((char *)pEm->m514 + 0x90),
                                pEm->mB2, 20);
        pEm->mB2 += add;
        if (pEm->m21c->f1(0)) {
            pEm->m4c9 = 0;
            pEm->m739 = 1;
            return;
        }
        break;
    }
    if (pEm->m520 != 0)
        pEm->m4c9 = 50;
    else
        pEm->m4c9 = 1;
    pEm->m20 |= 0x20000000;
}
