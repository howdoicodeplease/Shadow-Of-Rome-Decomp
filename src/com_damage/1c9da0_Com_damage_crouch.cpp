// Recovered from com_damage.cpp: Com_damage_crouch at 0x1c9da0, 524 bytes.

#ifndef RECOVERED_COM_DAMAGE_CROUCH_CPP
#define RECOVERED_COM_DAMAGE_CROUCH_CPP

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
    char pad0[0x20 - 2];
    unsigned long long m20;
    char pad1[0x30 - 0x28];
    unsigned long long m30;
    char pad2[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x382 - 0x220];
    short m382;
    char pad4[0x448 - 0x384];
    unsigned long long m448;
    char pad5[0x46f - 0x450];
    unsigned char m46f;
    char pad6[0x665 - 0x470];
    signed char m665;
    short m666;
    signed char m668;
};

extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

int Com_damage_crouch(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->m30 |= 1;
        pCom->mpMotion->frame_add_set(969, 64);
        Call_dmg_se(pCom, 0x0500090d, 0);
        pCom->m665 = 1;
        pCom->m668++;
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->mpMotion->v1(0) != 0) {
            func_23e230(pCom->mpMotion, 0, 0);
            pCom->m668++;
        }
        break;
    case 3:
        if (pCom->m382 < 0) {
            pCom->m30 |= 0x400000000ULL;
            return 1;
        }
        if (pCom->m1 == 0) {
            pCom->m666 = 0;
            if ((pCom->m448 & 0xc0) != 0) {
                pCom->m30 |= 0x2000000000ULL;
                return 1;
            }
        }        if (--pCom->m666 < 0) {
            pCom->mpMotion->frame_add_set(470, 64);
            pCom->m668++;
        }
        break;
    case 4:
        if (pCom->mpMotion->v1(0) != 0)
            ret = 1;
        break;
    }
    pCom->m20 |= 0x80;
    pCom->m30 |= 0x18;
    return ret;
}

#endif
