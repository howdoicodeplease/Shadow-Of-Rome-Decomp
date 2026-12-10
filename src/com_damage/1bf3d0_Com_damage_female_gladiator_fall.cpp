// Recovered from com_damage.cpp: Com_damage_female_gladiator_fall at 0x1bf3d0, 464 bytes.
// Three-state fall handler: state 0 requests frame 465/blend 64, clears m244/m270, sets m4c8 and ORs 5 into +0x30 before falling into state 1. State 1 waits on the second virtual, then either (m270>=31 or m382<0) requests frame 467, sets m665=2 and calls func_1b94d0(pCom,52,3,-1), or requests frame 466 and advances; m4c8!=0 runs func_1322c0 and decrements m244 by 1.0. State 2 sets result 1 on the second virtual and ORs 2. State 1 tails with OR 4.

#ifndef RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_FALL_CPP
#define RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_FALL_CPP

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
    char pad3[0x270 - 0x248];
    short m270;
    char pad4[0x382 - 0x272];
    short m382;
    char pad5[0x4c8 - 0x384];
    signed char m4c8;
    char pad6[0x665 - 0x4c9];
    signed char m665;
    char pad7[0x668 - 0x666];
    signed char m668;
};

extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1b94d0(classCHARACTER *, int, int, int);
extern "C" void func_1322c0(classCHARACTER *, float, float, float);

int Com_damage_female_gladiator_fall(classCHARACTER *pCom)
{
    int result = 0;
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(465, 64);
        pCom->m668++;
        pCom->m244 = 0;
        pCom->m270 = 0;
        pCom->m4c8 = 1;
        pCom->m30 |= 5;
    case 1:
        if (pCom->mpMotion->v1(0) != 0)
            func_23e230(pCom->mpMotion, 0, 0);
        if (pCom->m4c8 == 0) {
            if (pCom->m270 >= 31 || pCom->m382 < 0) {
                pCom->mpMotion->frame_add_set(467, 64);
                pCom->m665 = 2;
                func_1b94d0(pCom, 52, 3, -1);
            } else {
                pCom->mpMotion->frame_add_set(466, 64);
                pCom->m668++;
            }
        } else {
            func_1322c0(pCom, 0, pCom->m244, 0);
            pCom->m244 -= 1.0f;
            pCom->m270++;
        }
        pCom->m30 |= 4;
        break;
    case 2:
        if (pCom->mpMotion->v1(0) != 0)
            result = 1;
        pCom->m30 |= 2;
        break;
    }
    return result;
}

#endif
