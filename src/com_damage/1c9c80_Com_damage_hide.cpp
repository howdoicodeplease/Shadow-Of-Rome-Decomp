// Recovered from com_damage.cpp: Com_damage_hide at 0x1c9c80, 288 bytes.
// Damage hide: state 0 ORs 1 into m30, com_wep(4,230), frame 982/64, Call_dmg_se(0x0500090d) and when m28 bit 7 is set ORs 0x80 into m20, then advances; state 1 runs hit_stop_init(m46f,0,0) and advances; state 2 sets the return on motion end; tail ORs 0x100 into m20 and 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_HIDE_CPP
#define RECOVERED_COM_DAMAGE_HIDE_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER {
public:
    char pad0[0x20];
    unsigned long long m20;
    unsigned long long m28;
    unsigned long long m30;
    char pad2[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x46f - 0x220];
    unsigned char m46f;
    char pad4[0x668 - 0x470];
    signed char m668;
};

extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);

int Com_damage_hide(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        com_wep_ex_motion_set(pCom, 4, 230);
        pCom->mpMotion->frame_add_set(982, 64);
        Call_dmg_se(pCom, 0x0500090d, 0);
        if ((pCom->m28 & 0x80) != 0)
            pCom->m20 |= 0x80;
        pCom->m668++;
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m20 |= 0x100;
    pCom->m30 |= 2;
    return ret;
}

#endif
