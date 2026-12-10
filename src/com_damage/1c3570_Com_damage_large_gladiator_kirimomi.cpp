// Recovered from com_damage.cpp: Com_damage_large_gladiator_kirimomi at 0x1c3570, 368 bytes.
// Large-gladiator kirimomi: state 0 picks frame 908/907 and mB2 offset 2432/1664 by m665, ORs 1, advances and calls func_1bbf10(0x900090d); state 1 calls func_1b3fe0(m46f,0,m665) and falls into state 2, which sets m665/m66b and calls func_1b94d0(36,4,-1) when the motion ends; tail ORs 4 and returns 0.

#ifndef RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_KIRIMOMI_CPP
#define RECOVERED_COM_DAMAGE_LARGE_GLADIATOR_KIRIMOMI_CPP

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

int Com_damage_large_gladiator_kirimomi(classCHARACTER *pCom)
{
    unsigned char *p = (unsigned char *)pCom;
    switch (*(signed char *)(p + 0x668)) {
    case 0:
        if (*(signed char *)(p + 0x665) == 0) {
            *(short *)(p + 0xb2) = (*(unsigned short *)(p + 0x468) + 2432) & 0xfff;
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(908, 64);
        } else {
            *(short *)(p + 0xb2) = (*(unsigned short *)(p + 0x468) + 1664) & 0xfff;
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(907, 64);
        }
        *(unsigned long long *)(p + 0x30) |= 1;
        (*(signed char *)(p + 0x668))++;
        func_1bbf10(pCom, 0x900090d, 0);
        break;
    case 1:
        func_1b3fe0(pCom, p[0x46f], 0, *(signed char *)(p + 0x665));
        (*(signed char *)(p + 0x668))++;
    case 2:
        if ((*(classMOTION_SPLINE **)(p + 0x21c))->v1(0) != 0) {
            func_23e230(*(classMOTION_SPLINE **)(p + 0x21c), 0, 0);
            *(signed char *)(p + 0x665) = 1;
            *(signed char *)(p + 0x66b) = 1;
            func_1b94d0(pCom, 36, 4, -1);
        }
        break;
    case 3:
        break;
    }
    *(unsigned long long *)(p + 0x30) |= 4;
    return 0;
}

#endif
