// Recovered from com_damage.cpp: Com_damage_duck_fall at 0x1bcae0, 288 bytes.
// Duck fall: state 0 plays frame 277/64, sets m4c8=1 and m244=-10 then falls into state 1; state 1 either plays frame 1302/64 and sets state 2 when m4c8 is clear, or Pos_set(pCom,0,m244,0) and copies m244 to m674, then ORs 4 into m30; state 2 sets the return on motion end and ORs 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_DUCK_FALL_CPP
#define RECOVERED_COM_DAMAGE_DUCK_FALL_CPP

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
    char pad2[0x244 - 0x220];
    float m244;
    char pad3[0x4c8 - 0x248];
    signed char m4c8;
    char pad4[0x668 - 0x4c9];
    signed char m668;
    char pad5[0x674 - 0x669];
    float m674;
};

extern "C" void Pos_set(void *, float, float, float);

int Com_damage_duck_fall(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(277, 64);
        pCom->m4c8 = 1;
        pCom->m244 = -10.0f;
        pCom->m668++;
    case 1:
        if (pCom->m4c8 == 0) {
            pCom->mpMotion->frame_add_set(1302, 64);
            pCom->m668 = 2;
        } else {
            Pos_set(pCom, 0.0f, pCom->m244, 0.0f);
            pCom->m674 = pCom->m244;
        }
        pCom->m30 |= 4;
        break;
    case 2:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        pCom->m30 |= 2;
        break;
    }
    return ret;
}

#endif
