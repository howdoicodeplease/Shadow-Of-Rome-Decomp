// Recovered from com_damage.cpp: Com_damage_swoon at 0x1c49e0, 200 bytes.
// Swoon: state 0 plays frame 2734/80, clears m48c, m48e and m4cd, sets bit 4 in 0x552230 and advances; the shared tail sets m71f=1 when m1 is 1 or 2 and ORs 0x100000008 into m30, returning 0.

#ifndef RECOVERED_COM_DAMAGE_SWOON_CPP
#define RECOVERED_COM_DAMAGE_SWOON_CPP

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
    char pad0[0x30 - 2];
    unsigned long long m30;
    char pad1[0x21c - 0x38];
    classMOTION_SPLINE *mpMotion;
    char pad1b[0x48c - 0x220];
    unsigned char m48c;
    char pad2[0x48e - 0x48d];
    unsigned char m48e;
    char pad3[0x4cd - 0x48f];
    unsigned char m4cd;
    char pad4[0x668 - 0x4ce];
    signed char m668;
    char pad5[0x71f - 0x669];
    unsigned char m71f;
};
extern int DAT_00552230 __attribute__((section(".data")));

int Com_damage_swoon(classCHARACTER *pCom)
{
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(2734, 80);
        pCom->m48c = 0;
        pCom->m48e = 0;
        pCom->m4cd = 0;
        DAT_00552230 |= 0x10;
        pCom->m668++;
    case 1:
        break;
    }
    if (pCom->m1 == 2 || pCom->m1 == 1)
        pCom->m71f = 1;
    pCom->m30 |= 0x100000008ULL;
    return 0;
}

#endif
