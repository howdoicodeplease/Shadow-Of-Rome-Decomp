// emf3_burn_run  0x3bc440  (204 B)  from emf3.cpp
// Burn-run reaction.  State 0 calls com_wep_ex_motion_set(0,0), motion
// f2(2727,64), motion_adj_neck_dir(pEm,-1), sets the short at +0x750 = 1 and
// increments m17.  It then FALLS THROUGH into state 1, which calls motion
// f1(0); on success frame_add_set(0,0) and m739 = 1.  Every path ends with
// m20 |= 8.
//
// The missing `break` after case 0 is load-bearing, exactly as in
// emf3_atck_combo_kick: retail has no branch between the m17 store at 3bc4b0
// and the state-1 vtable load at 3bc4b8.  The switch form is required; a goto
// form changes the dispatch layout.  Verified byte-exact.

class classCHARACTER {
public:
    void com_wep_ex_motion_set(int, int);
};

class classMOTION_SPLINE {
public:
    virtual void f0();
    virtual int f1(int);
    virtual void f2(int, int);
    void frame_add_set(int, unsigned int);
};

class classEMNPC_EX {
public:
    char pad17[0x17];
    unsigned char m17;
    char pad20[0x20 - 0x18];
    unsigned long m20;
    char pad21c[0x21c - 0x28];
    classMOTION_SPLINE *m21c;
    char pad739[0x739 - 0x220];
    unsigned char m739;
    char pad750[0x750 - 0x73a];
    short m750;
};

extern "C" void motion_adj_neck_dir(void *, int);

void emf3_burn_run(classEMNPC_EX *pEm)
{
    switch (pEm->m17) {
    case 0:
        ((classCHARACTER *)pEm)->com_wep_ex_motion_set(0, 0);
        pEm->m21c->f2(2727, 64);
        motion_adj_neck_dir(pEm, -1);
        pEm->m750 = 1;
        pEm->m17++;
    case 1:
        if (pEm->m21c->f1(0)) {
            pEm->m21c->frame_add_set(0, 0);
            pEm->m739 = 1;
        }
        break;
    }
    pEm->m20 |= 8;
}
