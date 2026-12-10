// Recovered from com_damage.cpp: Com_damage_tiger_crash at 0x1bdf50, 460 bytes.

#ifndef RECOVERED_COM_DAMAGE_TIGER_CRASH_CPP
#define RECOVERED_COM_DAMAGE_TIGER_CRASH_CPP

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
    char pad2[0x382 - 0x220];
    short m382;
    char pad3[0x46f - 0x384];
    unsigned char m46f;
    char pad4[0x666 - 0x470];
    short m666;
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

int Com_damage_tiger_crash(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(901, 64);
        pCom->m30 |= 1;
        pCom->m668++;
        Call_dmg_se(pCom, 0x0900090d, 0);
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            pCom->m668++;
        }
        break;
    case 3:
        if (pCom->m382 < 0) {
            pCom->m30 |= 0x400000000;
            return 1;
        }
        if (--pCom->m666 < 0)
            pCom->m668 = 10;
        break;
    case 10:
        pCom->mpMotion->frame_add_set(905, 0x40040);
        pCom->m668++;
    case 11:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m30 |= 8;
    return ret;
}

#endif
