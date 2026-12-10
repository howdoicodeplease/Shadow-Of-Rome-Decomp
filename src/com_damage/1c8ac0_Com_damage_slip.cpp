// Recovered from com_damage.cpp: Com_damage_slip at 0x1c8ac0, 208 bytes.
// Slip: state 0 ORs 1 into m30, plays frame 2775/64 and advances; state 1 on motion end runs func_23e230, com_damage_change(2,4,54), sets m66b=1 and clears m4cd; tail ORs 8 into m30 and returns 0.

#ifndef RECOVERED_COM_DAMAGE_SLIP_CPP
#define RECOVERED_COM_DAMAGE_SLIP_CPP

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
    char pad2[0x4cd - 0x220];
    unsigned char m4cd;
    char pad3[0x668 - 0x4ce];
    signed char m668;
    char pad4[0x66b - 0x669];
    unsigned char m66b;
};

extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void com_damage_change(classCHARACTER *, int, int, int);

int Com_damage_slip(classCHARACTER *pCom)
{
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        pCom->mpMotion->frame_add_set(2775, 64);
        pCom->m668++;
    case 1:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            com_damage_change(pCom, 2, 4, 54);
            pCom->m66b = 1;
            pCom->m4cd = 0;
        }
        break;
    }
    pCom->m30 |= 8;
    return 0;
}

#endif
