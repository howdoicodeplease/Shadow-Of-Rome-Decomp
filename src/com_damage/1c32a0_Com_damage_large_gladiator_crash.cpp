// Recovered from com_damage.cpp: Com_damage_large_gladiator_crash at 0x1c32a0, 328 bytes.
// Large gladiator crash: state 0 plays frame 901/64, ORs 1 into m30, advances, calls Call_dmg_se(0x0900090d) and on m460 bit 0 spawns se_call(0x4530b00, pCom, pCom+0x90); state 1 runs hit_stop_init(m46f,0,m665) and advances; state 2 on motion end runs func_23e230, sets m665=1, m66b=2 and com_damage_change(36,4,-1); case 3 falls to the tail, which ORs 8 into m30 and returns 0.

#ifndef RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_CRASH_CPP
#define RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_CRASH_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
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
    char pad4[0x665 - 0x470];
    signed char m665;
    char pad5[0x668 - 0x666];
    signed char m668;
    char pad6[0x66b - 0x669];
    unsigned char m66b;
};
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);

int Com_damage_large_gladiator_crash(classCHARACTER *pCom)
{
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(901, 64);
        pCom->m30 |= 1;
        pCom->m668++;
        Call_dmg_se(pCom, 0x0900090d, 0);
        if ((pCom->m460 & 1) != 0)
            se_call(0x4530b00, (unsigned int)pCom, (float *)((char *)pCom + 0x90), 0, 0, 0);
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
        break;
    case 3:
        break;
    }
    pCom->m30 |= 8;
    return 0;
}

#endif
