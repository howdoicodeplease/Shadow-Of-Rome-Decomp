// Recovered from com_damage.cpp: Com_damage_dead_fall at 0x1c9780, 492 bytes.

#ifndef RECOVERED_COM_DAMAGE_DEAD_FALL_CPP
#define RECOVERED_COM_DAMAGE_DEAD_FALL_CPP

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
    char pad2[0x244 - 0x220];
    float m244;
    char pad3[0x270 - 0x248];
    short m270;
    char pad4[0x4c8 - 0x272];
    signed char m4c8;
    char pad5[0x665 - 0x4c9];
    signed char m665;
    char pad6[0x668 - 0x666];
    signed char m668;
};

extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1322c0(classCHARACTER *, float, float, float);

int Com_damage_dead_fall(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        if (pCom->m665 == 0)
            pCom->mpMotion->frame_add_set(0x1b057e, 64);
        else
            pCom->mpMotion->frame_add_set(0x1b057f, 64);
        pCom->m668++;
        pCom->m4c8 = 1;
        pCom->m244 = 0;
        *(int *)((char *)pCom + 0x270) = 0;
    case 1:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            pCom->m668++;
        }
    case 2:
        if (pCom->m4c8 == 0) {
            if (pCom->m665 == 0)
                pCom->mpMotion->frame_add_set(391, 64);
            else
                pCom->mpMotion->frame_add_set(392, 64);
            pCom->m668++;
        } else {
            func_1322c0(pCom, 0, pCom->m244, 0);
            pCom->m244 -= 1.0f;
            pCom->m270++;
        }
        break;
    case 3:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            ret = 1;
        }
        break;
    }
    pCom->m30 |= 0x400000000ULL;
    return ret;
}

#endif
