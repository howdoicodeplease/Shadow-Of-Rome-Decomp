// Recovered from com_damage.cpp: Com_damage_fall at 0x1c9970, 776 bytes.

#ifndef RECOVERED_COM_DAMAGE_FALL_CPP
#define RECOVERED_COM_DAMAGE_FALL_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER {
public:
    char pad0[1];
    unsigned char m1;
    char pad1[0x28 - 2];
    unsigned long long m28;
    unsigned long long m30;
    char pad2[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x244 - 0x220];
    float m244;
    char pad4[0x382 - 0x248];
    short m382;
    char pad5[0x4c8 - 0x384];
    signed char m4c8;
    char pad6[0x665 - 0x4c9];
    signed char m665;
    char pad7[0x668 - 0x666];
    signed char m668;
    char pad8[0x674 - 0x669];
    float m674;
};

extern "C" unsigned int DAT_004be564;
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(
    classCHARACTER *, int, int);
extern "C" void Pos_set__FP14classOBJ_MODELfff(
    classCHARACTER *, float, float, float);
extern "C" void com_damage_change__14classCHARACTERFiii(
    classCHARACTER *, int, int, int);

int Com_damage_fall(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        com_wep_ex_motion_set__14classCHARACTERFii(pCom, 4, 230);
        switch (pCom->m665) {
        case 0:
            if ((pCom->m28 & 0x80) != 0)
                pCom->mpMotion->frame_add_set(486, 64);
            else
                pCom->mpMotion->frame_add_set(464, 64);
            pCom->m244 = 0.0f;
            pCom->m668 = 2;
            break;
        case 1:
            pCom->mpMotion->frame_add_set(1489, 0x40040);
            pCom->m244 = -5.0f;
            pCom->m4c8 = 1;
            pCom->m668 = 3;
            break;
        case 2:
            pCom->m4c8 = 1;
            pCom->m668 = 1;
            break;
        }
        pCom->m674 = pCom->m244;
        pCom->m30 |= 5;
        break;
    case 1:
        Pos_set__FP14classOBJ_MODELfff(pCom, 0.0f, pCom->m244, 0.0f);
        pCom->m244 -= 1.0f;
        pCom->m674 = pCom->m244;
    case 2:
        if (pCom->mpMotion->v1(0) != 0) {
            pCom->mpMotion->frame_add_set(977, 0x40040);
            pCom->m4c8 = 1;
            pCom->m668 = 3;
        }
        pCom->m30 |= 4;
        break;
    case 3:
        if (pCom->m4c8 == 0) {
            if ((pCom->m674 < -35.0f || pCom->m382 < 0)
                && (pCom->m1 != 0 || (DAT_004be564 & 0x800) == 0)) {
                pCom->mpMotion->frame_add_set(467, 64);
                com_damage_change__14classCHARACTERFiii(pCom, 2, 3, 54);
            }
            else {
                pCom->mpMotion->frame_add_set(466, 64);
                pCom->m668++;
            }
        }
        else {
            Pos_set__FP14classOBJ_MODELfff(pCom, 0.0f, pCom->m244, 0.0f);
            pCom->m244 -= 1.0f;
            pCom->m674 = pCom->m244;
        }
        pCom->m30 |= 4;
        break;
    case 4:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        pCom->m30 |= 2;
        break;
    }
    return ret;
}

#endif
