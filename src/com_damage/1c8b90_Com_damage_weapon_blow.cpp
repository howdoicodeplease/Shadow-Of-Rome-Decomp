// Recovered from com_damage.cpp: Com_damage_weapon_blow at 0x1c8b90, 236 bytes.
// Weapon blow: OR 1, weapon_blow_auto_set(pCom,m665), m665&=3, frame 0x370|(m665<<28) blend 64 and mB2=(m468+table[0x4b0b48][m665])&0xfff; state 1 returns 1 when the motion ends; tail ORs 2.

#ifndef RECOVERED_COM_DAMAGE_WEAPON_BLOW_CPP
#define RECOVERED_COM_DAMAGE_WEAPON_BLOW_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER;
extern unsigned short DAT_004b0b48[] __attribute__((section(".sdata")));
extern "C" void weapon_blow_auto_set(classCHARACTER *, int);

int Com_damage_weapon_blow(classCHARACTER *pCom)
{
    unsigned char *p = (unsigned char *)pCom;
    int ret = 0;
    switch (*(signed char *)(p + 0x668)) {
    case 0:
        *(unsigned long long *)(p + 0x30) |= 1;
        weapon_blow_auto_set(pCom, *(signed char *)(p + 0x665));
        *(signed char *)(p + 0x665) &= 3;
        (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(
            0x370 | (*(signed char *)(p + 0x665) << 28), 64);
        *(short *)(p + 0xb2) =
            (*(unsigned short *)(p + 0x468)
             + DAT_004b0b48[*(signed char *)(p + 0x665)]) & 0xfff;
        (*(signed char *)(p + 0x668))++;
    case 1:
        if ((*(classMOTION_SPLINE **)(p + 0x21c))->v1(0) != 0)
            ret = 1;
        break;
    }
    *(unsigned long long *)(p + 0x30) |= 2;
    return ret;
}

#endif
