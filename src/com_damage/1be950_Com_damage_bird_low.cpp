// Recovered from com_damage.cpp: Com_damage_bird_low at 0x1be950, 388 bytes.
// Bird low: state 0 switches on m665 (0: frame 838/64, mB2 = m468+2048; 1: 839/64, +1024; 2: 840/64, -1024; all masked 0xfff), then calls Call_dmg_se(0x0500090d), ORs 1 into m30 and advances; state 1 runs hit_stop_init(m46f,0,0) and advances; state 2 sets the return on motion end; tail ORs 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_BIRD_LOW_CPP
#define RECOVERED_COM_DAMAGE_BIRD_LOW_CPP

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
    char pad1[0xb2 - 0x38];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x468 - 0x220];
    unsigned short m468;
    char pad4[0x46f - 0x46a];
    unsigned char m46f;
    char pad5[0x665 - 0x470];
    signed char m665;
    char pad6[0x668 - 0x666];
    signed char m668;
};
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);

int Com_damage_bird_low(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        switch (pCom->m665) {
        case 0:
            pCom->mpMotion->frame_add_set(838, 64);
            pCom->mB2 = (pCom->m468 + 2048) & 0xfff;
            break;
        case 1:
            pCom->mpMotion->frame_add_set(839, 64);
            pCom->mB2 = (pCom->m468 + 1024) & 0xfff;
            break;
        case 2:
            pCom->mpMotion->frame_add_set(840, 64);
            pCom->mB2 = (pCom->m468 - 1024) & 0xfff;
            break;
        }
        Call_dmg_se(pCom, 0x0500090d, 0);
        pCom->m30 |= 1;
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
    pCom->m30 |= 2;
    return ret;
}

#endif
