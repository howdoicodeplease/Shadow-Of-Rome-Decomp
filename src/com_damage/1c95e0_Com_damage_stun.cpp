// Recovered from com_damage.cpp: Com_damage_stun at 0x1c95e0, 412 bytes.
// Damage stun: state 0 picks frame 2729 (m665==0, m668+=1) or 2730 (m668+=2), calls Call_dmg_se(0x0400090c,1) and clears m5e6 when m1==2; state 1 on motion end plays frame 426/64 and advances; state 2 subtracts (short)(Pl_pad_input_check*10+1) from m666 when m1==0 or decrements it, setting the return when negative; tail ORs 0x20 into m30.

#ifndef RECOVERED_COM_DAMAGE_STUN_CPP
#define RECOVERED_COM_DAMAGE_STUN_CPP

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
    char pad2[0x5e6 - 0x220];
    short m5e6;
    char pad3[0x665 - 0x5e8];
    signed char m665;
    short m666;
    signed char m668;
};
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" int Pl_pad_input_check(classCHARACTER *);

int Com_damage_stun(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        if (pCom->m665 == 0) {
            pCom->mpMotion->frame_add_set(2729, 64);
            pCom->m668++;
        } else {
            pCom->mpMotion->frame_add_set(2730, 64);
            pCom->m668 += 2;
        }
        Call_dmg_se(pCom, 0x0400090c, 1);
        if (pCom->m1 == 2)
            pCom->m5e6 = 0;
        break;
    case 1:
        if (pCom->mpMotion->v1(0) != 0) {
            pCom->mpMotion->frame_add_set(426, 64);
            pCom->m668++;
        }
        break;
    case 2:
        if (pCom->m1 == 0)
            pCom->m666 -= (short)(Pl_pad_input_check(pCom) * 10 + 1);
        else
            pCom->m666--;
        if (pCom->m666 < 0)
            ret = 1;
        break;
    }
    pCom->m30 |= 0x20;
    return ret;
}

#endif
