// Recovered from com_damage.cpp: Com_damage_female_gladiator_sitatuki at 0x1bf640, 312 bytes.
// Female gladiator sitatuki: state 0 ORs 1, plays frame 373/372 by m665 with blend 64, calls func_1bbf10(0x900090d) and advances; state 1 calls func_1b3fe0(m46f) and falls into state 2, which calls func_23e230 and func_1b94d0(52,4,-1) and clears m4cd; tail ORs 0x18.

#ifndef RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_SITATUKI_CPP
#define RECOVERED_COM_DAMAGE_FEMALE_GLADIATOR_SITATUKI_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER;
extern "C" void func_1bbf10(void *, int, int);
extern "C" void func_1b3fe0(void *, int, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);
extern "C" void func_1b94d0(void *, int, int, int);

int Com_damage_female_gladiator_sitatuki(classCHARACTER *pCom)
{
    unsigned char *p = (unsigned char *)pCom;
    switch (*(signed char *)(p + 0x668)) {
    case 0:
        *(unsigned long long *)(p + 0x30) |= 1;
        if (*(signed char *)(p + 0x665) == 0)
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(373, 64);
        else
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(372, 64);
        (*(signed char *)(p + 0x668))++;
        func_1bbf10(pCom, 0x900090d, 0);
        break;
    case 1:
        func_1b3fe0(pCom, p[0x46f], 0, 0);
        (*(signed char *)(p + 0x668))++;
    case 2:
        if ((*(classMOTION_SPLINE **)(p + 0x21c))->v1(0) != 0) {
            func_23e230(*(classMOTION_SPLINE **)(p + 0x21c), 0, 0);
            func_1b94d0(pCom, 52, 4, -1);
            p[0x4cd] = 0;
        }
        break;
    }
    *(unsigned long long *)(p + 0x30) |= 0x18;
    return 0;
}

#endif
