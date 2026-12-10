// Recovered from com_damage.cpp: Com_damage_tiger_low at 0x1be610, 276 bytes.
// Tiger low: state 0 plays frame 880/64, calls Call_dmg_se(0x0500090d), ORs 1 into m30 and advances; state 1 runs hit_stop_init(m46f,0,0) and advances; state 2 uses a one-case switch on stand_damage_cancel_check to set the return, then also sets it on motion end; tail ORs 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_TIGER_LOW_CPP
#define RECOVERED_COM_DAMAGE_TIGER_LOW_CPP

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
    char pad2[0x46f - 0x220];
    unsigned char m46f;
    char pad3[0x668 - 0x470];
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" int stand_damage_cancel_check(classCHARACTER *);

int Com_damage_tiger_low(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(880, 64);
        Call_dmg_se(pCom, 0x0500090d, 0);
        pCom->m30 |= 1;
        pCom->m668++;
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        switch (stand_damage_cancel_check(pCom)) {
        case 1:
            ret = 1;
            break;
        }
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m30 |= 2;
    return ret;
}

#endif
