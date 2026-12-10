// emf3_atck_combo_kick  0x3bd170  (232 B)  from emf3.cpp
// Combo-kick attack start.  State 0 ORs 0x80000000 into the 64-bit +0x20 word,
// calls com_attack_param_init(0,0), com_wep_ex_motion_set(0,0), motion
// f2(0x00040333,64), and increments m17.  It then FALLS THROUGH into state 1,
// which ORs the same bit, calls motion f1(0), and on success frame_add_set(0,0)
// plus m739 = 1.  Every path ends with com_attack_param_set().
//
// The missing `break` after case 0 is intentional and load-bearing: retail has
// no branch between the m17 store at 3bd1f4 and the state-1 load at 3bd1f8.
// Adding a break emits `b end` and shifts the state-1 block by one word.  The
// dispatch must be a switch; the goto form inlines case 0 and shrinks to 212 B.
// Verified byte-exact.

class classCHARACTER {
public:
    void com_attack_param_init(int, int);
    void com_wep_ex_motion_set(int, int);
    void com_attack_param_set();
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
};

void emf3_atck_combo_kick(classEMNPC_EX *pEm)
{
    switch (pEm->m17) {
    case 0:
        pEm->m20 |= 0x80000000UL;
        ((classCHARACTER *)pEm)->com_attack_param_init(0, 0);
        ((classCHARACTER *)pEm)->com_wep_ex_motion_set(0, 0);
        pEm->m21c->f2(0x00040333, 64);
        pEm->m17++;
    case 1:
        pEm->m20 |= 0x80000000UL;
        if (pEm->m21c->f1(0)) {
            pEm->m21c->frame_add_set(0, 0);
            pEm->m739 = 1;
        }
        break;
    }
    ((classCHARACTER *)pEm)->com_attack_param_set();
}
