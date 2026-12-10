// Recovered from com_damage.cpp: Com_damage_large_gladiator_burn at 0x1c3130, 356 bytes.
// Large gladiator burn: state 0 ORs 1 into m30, plays frame 2726/64, sets m270=4, advances then calls Call_dmg_se(0x0b00090d); state 1 on m270 expiry, unless m1 is set with m710 bit 9, calls throw_param_set(m51c,3,0) and throw_param_set(m520,4,0), then advances; state 2 on motion end runs func_23e230 and returns 1; tail ORs 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_BURN_CPP
#define RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_BURN_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER {
public:
    unsigned char m0;
    unsigned char m1;
    char pad0[0x30 - 2];
    unsigned long long m30;
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x270 - 0x220];
    short m270;
    char pad3[0x51c - 0x272];
    char *m51c;
    char *m520;
    char pad4[0x668 - 0x524];
    signed char m668;
    char pad5[0x710 - 0x669];
    unsigned int m710;
};
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" int throw_param_set(void *, int, void *);

int Com_damage_large_gladiator_burn(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        pCom->mpMotion->frame_add_set(2726, 64);
        pCom->m270 = 4;
        pCom->m668++;
        Call_dmg_se(pCom, 0x0b00090d, 0);
        break;
    case 1:
        if (--pCom->m270 == 0) {
            if (pCom->m1 == 0 || (pCom->m710 & 0x200) == 0) {
                if (pCom->m51c != 0)
                    throw_param_set(pCom->m51c, 3, 0);
                if (pCom->m520 != 0)
                    throw_param_set(pCom->m520, 4, 0);
            }
            pCom->m668++;
        }
        break;
    case 2:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            ret = 1;
        }
        break;
    }
    pCom->m30 |= 2;
    return ret;
}

#endif
