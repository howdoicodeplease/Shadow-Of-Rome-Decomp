// Recovered from com_damage.cpp: Com_damage_low_chariot at 0x1c5780, 388 bytes.

#ifndef RECOVERED_COM_DAMAGE_LOW_CHARIOT_CPP
#define RECOVERED_COM_DAMAGE_LOW_CHARIOT_CPP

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
    char pad2[0x38c - 0x220];
    char *m38c;
    char pad3[0x665 - 0x390];
    signed char m665;
    char pad4[0x668 - 0x666];
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void com_wep_ex_motion_set(void *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, int);

int Com_damage_low_chariot(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        com_wep_ex_motion_set(pCom, 4, 208);
        switch (pCom->m665) {
        case 0:
            pCom->mpMotion->frame_add_set(774, 64);
            break;
        case 1:
            pCom->mpMotion->frame_add_set(775, 64);
            break;
        case 2:
            pCom->mpMotion->frame_add_set(774, 80);
            break;
        }
        pCom->m30 |= 0x40000;
        pCom->m668++;
        Call_dmg_se(pCom, 0x0500090d, 0);
    case 1:
        if (pCom->m665 == 2 && frame_no_get(pCom->mpMotion, 0) < 30) {
            float *scale = (float *)(pCom->m38c + 0x248);
            *scale *= 0.99f;
        }
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m30 |= 0x400;
    return ret;
}

#endif
