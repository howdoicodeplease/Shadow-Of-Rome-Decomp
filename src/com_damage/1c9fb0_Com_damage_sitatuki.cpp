// Recovered from com_damage.cpp: Com_damage_sitatuki at 0x1c9fb0, 336 bytes.
// Generic sitatuki: frames 372/373 with blend 0x40040; state 2 calls func_1b94d0(2,4,54) when the motion ends or when mId==2 and m666 is negative; tail ORs 0x18.

#ifndef RECOVERED_COM_DAMAGE_SITATUKI_CPP
#define RECOVERED_COM_DAMAGE_SITATUKI_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER;
extern "C" void func_1bbf10(void *, int, int);
extern "C" void func_1b3fe0(void *, int, int, int);
extern "C" void func_1b94d0(void *, int, int, int);

int Com_damage_sitatuki(classCHARACTER *pCom)
{
    unsigned char *p = (unsigned char *)pCom;
    switch (*(signed char *)(p + 0x668)) {
    case 0:
        *(unsigned long long *)(p + 0x30) |= 1;
        if (*(signed char *)(p + 0x665) == 0)
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(372, 0x40040);
        else
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(373, 0x40040);
        func_1bbf10(pCom, 0x900090d, 0);
        (*(signed char *)(p + 0x668))++;
        break;
    case 1:
        func_1b3fe0(pCom, p[0x46f], 0, 0);
        (*(signed char *)(p + 0x668))++;
    case 2:
        if ((*(classMOTION_SPLINE **)(p + 0x21c))->v1(0) != 0
            || (p[1] == 2 && *(short *)(p + 0x666) < 0))
            func_1b94d0(pCom, 2, 4, 54);
        break;
    }
    *(unsigned long long *)(p + 0x30) |= 0x18;
    return 0;
}

#endif
