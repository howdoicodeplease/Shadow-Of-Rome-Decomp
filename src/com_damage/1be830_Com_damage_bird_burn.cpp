// Recovered from com_damage.cpp: Com_damage_bird_burn at 0x1be830, 288 bytes.
// Bird burn: state 0 plays frame 2628/64, sets m270=4 and advances; state 1 on m270 expiry calls throw_param_set(m51c,3,0) and throw_param_set(m520,4,0) then advances; state 2 sets the return on motion end; tail ORs 0x20000000000 into m20 and 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_BIRD_BURN_CPP
#define RECOVERED_COM_DAMAGE_BIRD_BURN_CPP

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
    char pad1[0x30 - 0x28];
    unsigned long long m30;
    char pad2[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x270 - 0x220];
    short m270;
    char pad4[0x51c - 0x272];
    char *m51c;
    char *m520;
    char pad5[0x668 - 0x524];
    signed char m668;
};

extern "C" int throw_param_set(void *, int, void *);

int Com_damage_bird_burn(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(2628, 64);
        pCom->m270 = 4;
        pCom->m668++;
        break;
    case 1:
        if (--pCom->m270 == 0) {
            if (pCom->m51c != 0)
                throw_param_set(pCom->m51c, 3, 0);
            if (pCom->m520 != 0)
                throw_param_set(pCom->m520, 4, 0);
            pCom->m668++;
        }
        break;
    case 2:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m20 |= 0x20000000000ULL;
    pCom->m30 |= 2;
    return ret;
}

#endif
