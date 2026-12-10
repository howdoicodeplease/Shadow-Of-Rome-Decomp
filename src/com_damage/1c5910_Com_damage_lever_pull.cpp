// Recovered from com_damage.cpp: Com_damage_lever_pull at 0x1c5910, 256 bytes.
// Lever pull: state 0 ORs 1 into m30, plays frame 0x200005ba with blend 64, calls Call_dmg_se(0x0500090d) and advances; state 1 on motion end runs func_23e230, sets the return and advances; case 2 breaks to the tail, which ORs 0x20000000000000 into m20 and 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_LEVER_PULL_CPP
#define RECOVERED_COM_DAMAGE_LEVER_PULL_CPP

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
    char pad3[0x668 - 0x220];
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

int Com_damage_lever_pull(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        pCom->mpMotion->frame_add_set(0x200005ba, 64);
        Call_dmg_se(pCom, 0x0500090d, 0);
        pCom->m668++;
    case 1:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            ret = 1;
            pCom->m668++;
        }
        break;
    case 2:
        break;
    }
    pCom->m20 |= 0x20000000000000ULL;
    pCom->m30 |= 2;
    return ret;
}

#endif
