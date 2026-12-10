// Recovered from com_damage.cpp: Com_damage_large_gladiator_kiriage at 0x1c33f0, 372 bytes.
// Large gladiator kiriage: state 0 plays frame 917/64, ORs 1 into m30, advances and calls Call_dmg_se(0x0900090d); state 1 runs hit_stop_init(m46f,0,m665) and advances; state 2 on motion end runs func_23e230, sets m665=1, m66b=2, com_damage_change(36,4,-1), and when m4c8 is set ORs 8 into the motion field at 0x34; the tail ORs 8 into m30 when seq_get(0) has 0x00080000, else 4, and returns 0.

#ifndef RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_KIRIAGE_CPP
#define RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_KIRIAGE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
    char pad0[0x30];
    int m34;
};
class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long long m30;
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x460 - 0x220];
    unsigned long long m460;
    char pad3[0x46f - 0x468];
    unsigned char m46f;
    char pad4[0x4c8 - 0x470];
    signed char m4c8;
    char pad5[0x665 - 0x4c9];
    signed char m665;
    char pad6[0x668 - 0x666];
    signed char m668;
    char pad7[0x66b - 0x669];
    unsigned char m66b;
};
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);
extern "C" int seq_get(classMOTION_SPLINE *, unsigned int);

int Com_damage_large_gladiator_kiriage(classCHARACTER *pCom)
{
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(917, 64);
        pCom->m30 |= 1;
        pCom->m668++;
        Call_dmg_se(pCom, 0x0900090d, 0);
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, pCom->m665);
        pCom->m668++;
    case 2:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            pCom->m665 = 1;
            pCom->m66b = 2;
            com_damage_change(pCom, 36, 4, -1);
        }
        if (pCom->m4c8 != 0)
            pCom->mpMotion->m34 |= 8;
        break;
    case 3:
        break;
    }
    if ((seq_get(pCom->mpMotion, 0) & 0x00080000) != 0)
        pCom->m30 |= 8;
    else
        pCom->m30 |= 4;
    return 0;
}

#endif
