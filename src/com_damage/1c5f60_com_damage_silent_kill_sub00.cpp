// Recovered from com_damage.cpp: com_damage_silent_kill_sub00 at 0x1c5f60,
// 364 bytes. Clamps the silent-kill reaction window from the two gp-relative
// per-material frame tables, bails out when the target is invulnerable, then
// starts the 44/1 silent-kill motion and clears the damage flags.

#ifndef RECOVERED_COM_DAMAGE_SILENT_KILL_SUB00_CPP
#define RECOVERED_COM_DAMAGE_SILENT_KILL_SUB00_CPP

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
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x382 - 0x220];
    short m382;
    char pad3[0x448 - 0x384];
    unsigned long long m448;
    char pad4[0x48c - 0x450];
    unsigned char m48c;
    char pad5[0x48e - 0x48d];
    unsigned char m48e;
    char pad6[0x4c8 - 0x48f];
    unsigned char m4c8;
    char pad7[0x4cd - 0x4c9];
    unsigned char m4cd;
    char pad8[0x665 - 0x4ce];
    signed char m665;
    char pad9[0x668 - 0x666];
    signed char m668;
};

extern unsigned short DAT_004b0b50[] __attribute__((section(".sdata")));
extern unsigned short DAT_004b0b58[] __attribute__((section(".sdata")));
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, int);
extern "C" void func_1b94d0(classCHARACTER *, int, int, int);

int com_damage_silent_kill_sub00(classCHARACTER *pCom, classCHARACTER *pTarget)
{
    int ret = 0;
    if (pCom->m382 >= 0) {
        if (frame_no_get(pCom->mpMotion, 0) > DAT_004b0b50[pCom->m665])
            pCom->m382 = -1;
    }
    if (frame_no_get(pCom->mpMotion, 0) > DAT_004b0b58[pCom->m665] &&
            pCom->m382 < 0) {
        pCom->m668 = 3;
        ret = -1;
        goto done;
    }
    if ((pTarget->m20 & 0x1000000000ULL) != 0)
        goto done;
    switch (pCom->m448 & 7) {
    case 0:
        func_1b94d0(pCom, 44, 3, 54);
        pCom->m665 = 0;
        break;
    case 1:
    case 2:
    case 3:
        func_1b94d0(pCom, 1, 0, 53);
        pCom->m665 = 1;
        break;
    }
    ret = 1;
done:
    if (ret != 0) {
        pCom->m48c = 0;
        pCom->m48e = 0;
        pCom->m4cd = 0;
        pCom->m4c8 = 0;
    }
    return ret;
}

#endif
