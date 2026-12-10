// Recovered from com_damage.cpp: Com_damage_decius_catch_kick at 0x1bd120, 404 bytes.
// Decius catch kick: state 0 aims at m584's mB2 plus 2022, clears m270, runs hold_pos_move(pCom, target, 0x437c70, 1,1,5,1), plays frame 0x00010aa3/64 and advances; state 1 increments m270 below 30 or advances to state 2; state 2 spawns se_call_setid_com(0x0500050c,p+0x90) at frame 28, Set_SOR_blood(0x00401458,0x437b80,0xffff) at frame 35, and on motion end func_23e230 and returns 1; tail ORs 0x80 into m30.

#ifndef RECOVERED_COM_DAMAGE_DECIUS_CATCH_KICK_CPP
#define RECOVERED_COM_DAMAGE_DECIUS_CATCH_KICK_CPP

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
    unsigned char m2;
    char pad0[0x30 - 3];
    unsigned long long m30;
    char pad1[0xb2 - 0x38];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x270 - 0x220];
    short m270;
    char pad4[0x584 - 0x272];
    classCHARACTER *m584;
    char pad5[0x668 - 0x588];
    signed char m668;
};
extern float DAT_00437b80[];
extern float DAT_00437c70[];
extern "C" void hold_pos_move(classCHARACTER *, classCHARACTER *, float *, int, int, int, unsigned char);
extern "C" void se_call_setid_com__FUiUiUcUcPfUiScUc(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Set_SOR_blood(classCHARACTER *, classCHARACTER *, unsigned int, float *, unsigned short);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);

int Com_damage_decius_catch_kick(classCHARACTER *pCom)
{
    int ret = 0;
    classCHARACTER *target = pCom->m584;
    switch (pCom->m668) {
    case 0:
        pCom->mB2 = target->mB2 + 2022;
        pCom->m270 = 0;
        hold_pos_move(pCom, target, DAT_00437c70, 1, 1, 5, 1);
        pCom->mpMotion->frame_add_set(0x00010aa3, 64);
        pCom->m668++;
        break;
    case 1:
        if (pCom->m270 < 30)
            pCom->m270++;
        else
            pCom->m668++;
    case 2:
        if (frame_no_get(pCom->mpMotion, 0) == 28)
            se_call_setid_com__FUiUiUcUcPfUiScUc(0x0500050c, (unsigned int)pCom,
                pCom->m1, pCom->m2, (float *)((char *)pCom + 0x90), 0, 0, 0);
        if (frame_no_get(pCom->mpMotion, 0) == 35)
            Set_SOR_blood(pCom, 0, 0x00401458, DAT_00437b80, 0xffff);
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            ret = 1;
        }
        break;
    }
    pCom->m30 |= 0x80;
    return ret;
}

#endif
