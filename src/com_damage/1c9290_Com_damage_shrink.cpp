// Recovered from com_damage.cpp: Com_damage_shrink at 0x1c9290, 500 bytes.

#ifndef RECOVERED_COM_DAMAGE_SHRINK_CPP
#define RECOVERED_COM_DAMAGE_SHRINK_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(unsigned int frame, int blend);
};
class classCHARACTER {
public:
    char pad0[1];
    unsigned char m1;
    char pad1[0x30 - 2];
    unsigned long long m30;
    char pad2[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x47c - 0x220];
    int m47c;
    char pad4[0x665 - 0x480];
    signed char m665;
    short m666;
    signed char m668;
};

extern "C" unsigned int DAT_004ec270;
extern "C" int DAT_004e6e60;
extern "C" void *func_173230(void *, int);
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" int Pl_pad_input_check(void);

int Com_damage_shrink(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        if (pCom->m665 == 0) {
            pCom->mpMotion->frame_add_set(2725, 64);
        } else {
            unsigned int rng = DAT_004ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5;
            DAT_004ec270 = rng;
            pCom->mpMotion->frame_add_set(
                0x10000aa5 | ((rng & 0x7f) << 16), 64);
            pCom->m30 |= 0x1001;
            {
                unsigned long long *work =
                    (unsigned long long *)func_173230(
                        (char *)pCom + 0x430, 0);
                if ((*(unsigned long long *)((char *)work + 0xb8)
                     & 0x10000000000ULL) != 0 && pCom->m1 == 2)
                    pCom->m47c = DAT_004e6e60;
            }
        }
        Call_dmg_se(pCom, 0x0700090d, 0);
        {
            unsigned int rng = DAT_004ec270;
            rng = ((rng << 1) + (rng >> 31) + 1) ^ 0x873ca9e5;
            DAT_004ec270 = rng;
            pCom->m666 = (rng & 0x1f) + 100;
        }
        pCom->m668++;
        break;
    case 1:
        if (pCom->m1 == 0 && pCom->m665 != 0)
            pCom->m666 -= Pl_pad_input_check() * 10 + 1;
        else
            pCom->m666--;
        if (pCom->m666 < 0)
            ret = 1;
        break;
    }
    pCom->m30 |= 0x40;
    return ret;
}

#endif
