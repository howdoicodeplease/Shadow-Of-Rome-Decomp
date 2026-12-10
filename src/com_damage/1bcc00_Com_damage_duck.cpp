// Recovered from com_damage.cpp: Com_damage_duck at 0x1bcc00, 244 bytes.
// Duck: frames 2576/2577 by m665 with blend 64, Set_all_tbl_efc_pos(59,2048,mE0+48), OR 1 and advance; state 1 returns 1 when the motion ends; tail OR 2.

#ifndef RECOVERED_COM_DAMAGE_DUCK_CPP
#define RECOVERED_COM_DAMAGE_DUCK_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};
class classCHARACTER;
extern "C" void func_3e8da0(int, int, void *);

int Com_damage_duck(classCHARACTER *pCom)
{
    unsigned char *p = (unsigned char *)pCom;
    int ret = 0;
    switch (*(signed char *)(p + 0x668)) {
    case 0:
        if (*(signed char *)(p + 0x665) == 0)
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(2576, 64);
        else
            (*(classMOTION_SPLINE **)(p + 0x21c))->frame_add_set(2577, 64);
        func_3e8da0(59, 2048, (void *)(*(unsigned int *)(p + 0xe0) + 48));
        *(unsigned long long *)(p + 0x30) |= 1;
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
