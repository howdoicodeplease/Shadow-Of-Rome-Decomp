// Recovered from com_damage.cpp: Com_damage_middle_chariot at 0x1c5610, 356 bytes.

#ifndef RECOVERED_COM_DAMAGE_MIDDLE_CHARIOT_CPP
#define RECOVERED_COM_DAMAGE_MIDDLE_CHARIOT_CPP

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
    char pad2[0x665 - 0x220];
    signed char m665;
    char pad3[0x668 - 0x666];
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void com_wep_ex_motion_set(void *, int, int);

int Com_damage_middle_chariot(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        com_wep_ex_motion_set(pCom, 4, 208);
        switch (pCom->m665) {
        case 0:
            pCom->mpMotion->frame_add_set(804, 64);
            break;
        case 1:
            pCom->mpMotion->frame_add_set(808, 64);
            break;
        case 2:
            pCom->mpMotion->frame_add_set(805, 64);
            break;
        case 3:
            pCom->mpMotion->frame_add_set(809, 64);
            break;
        }
        pCom->m30 |= 0x40000;
        pCom->m668++;
        Call_dmg_se(pCom, 0x0500090d, 0);
    case 1:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m30 |= 0x400;
    return ret;
}

#endif
