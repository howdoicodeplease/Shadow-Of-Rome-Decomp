// Recovered from com_damage.cpp: Com_damage_small_gladiator_middle at 0x1c2b30, 492 bytes.
// Small gladiator middle: state 0 plays DAT_00437be0[m665]|0xa00 with blend 64, sets mB2 from m468+DAT_004b0b48[m665] masked to 0xfff, when m38 bit 5 is clear and m5e6>=m5e4 sets m66d=1 and zeroes m5e6 if m1==0, then Call_dmg_se(0x0500090d), OR 1 into m30 and advance; state 1 hit_stop_init(m46f,0,m665) and advance; state 2 when m1==0 and frame > 25 calls Pl_guard_ck and stores guard_flag_get into m4c9, and on motion end either com_damage_init(11,1,com_damage_stun_time_get(0),0,m670) when m66d and m382>=0 or returns 1; tail ORs 2 into m30.

#ifndef RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_MIDDLE_CPP
#define RECOVERED_COM_DAMAGE_SMALL_GLADIATOR_MIDDLE_CPP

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
    unsigned long long m38;
    char pad1[0xb2 - 0x40];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;
    char pad3[0x382 - 0x220];
    short m382;
    char pad4[0x468 - 0x384];
    unsigned short m468;
    char pad5[0x46f - 0x46a];
    unsigned char m46f;
    char pad5b[0x4c9 - 0x470];
    unsigned char m4c9;
    char pad6[0x5e4 - 0x4ca];
    short m5e4;
    short m5e6;
    char pad7[0x665 - 0x5e8];
    signed char m665;
    char pad8[0x668 - 0x666];
    signed char m668;
    char pad9[0x66d - 0x669];
    signed char m66d;
    char pad10[0x670 - 0x66e];
    signed char m670;
};
extern int DAT_00437be0[] __attribute__((section(".data")));
extern unsigned short DAT_004b0b48[] __attribute__((section(".sdata")));
extern "C" void Call_dmg_se(classCHARACTER *, unsigned int, unsigned char);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int Pl_guard_ck(void *);
extern "C" int guard_flag_get(classCHARACTER *);
extern "C" int com_damage_stun_time_get(classCHARACTER *, int);
extern "C" void com_damage_init(classCHARACTER *, int, int, int, int, signed char);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);

int Com_damage_small_gladiator_middle(classCHARACTER *pCom)
{
    int ret = 0;
    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->frame_add_set(DAT_00437be0[pCom->m665] | 0xa00, 64);
        pCom->mB2 = (pCom->m468 + DAT_004b0b48[pCom->m665]) & 0xfff;
        if ((pCom->m38 & 0x20) == 0 && pCom->m5e6 >= pCom->m5e4) {
            pCom->m66d = 1;
            if (pCom->m1 == 0)
                pCom->m5e6 = 0;
        }
        Call_dmg_se(pCom, 0x0500090d, 0);
        pCom->m30 |= 1;
        pCom->m668++;
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, pCom->m665);
        pCom->m668++;
    case 2:
        if (pCom->m1 == 0 && frame_no_get(pCom->mpMotion, 0) > 25) {
            if (Pl_guard_ck(pCom) != 0)
                pCom->m4c9 = guard_flag_get(pCom);
        }
        if (pCom->mpMotion->v1(0) != 0) {
            if (pCom->m66d != 0 && pCom->m382 >= 0)
                com_damage_init(pCom, 11, 1, com_damage_stun_time_get(pCom, 0), 0, pCom->m670);
            else
                ret = 1;
        }
        break;
    }
    pCom->m30 |= 2;
    return ret;
}

#endif
