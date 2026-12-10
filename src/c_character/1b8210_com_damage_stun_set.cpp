// Recovered from c_character.cpp: com_damage_stun_set at 0x1b8210, 248 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_STUN_SET_CPP
#define RECOVERED_COM_DAMAGE_STUN_SET_CPP

class classWEAPON {
public:
    unsigned char m0;
    unsigned char m1;
    unsigned char mKind;           // +0x2
};

struct WEAPON_INFO {
    short mStun_guard;             // +0x0
    unsigned char _pad_2[38];
};

class classCHARACTER {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x1
    unsigned char _pad_2[0x470 - 2];
    short mStun_result;            // +0x470
    unsigned char _pad_472[0x544 - 0x472];
    classWEAPON *pWep_hd;          // +0x544
    unsigned char _pad_548[0x5e4 - 0x548];
    short mStun_point_max;         // +0x5e4
    short mStun_point;             // +0x5e6
    void com_damage_stun_set(void);
};

extern WEAPON_INFO DAT_00451fc4[];
extern unsigned char DAT_004b1a90[] __attribute__((section(".sdata")));
extern unsigned char DAT_004b1ab8[] __attribute__((section(".sdata")));
extern unsigned char DAT_004be304;

void classCHARACTER::com_damage_stun_set(void)
{
    classWEAPON *pWep_hd;
    int stun;

    pWep_hd = this->pWep_hd;
    if (pWep_hd && DAT_00451fc4[pWep_hd->mKind].mStun_guard)
        return;
    if (mGroup == 0)
        stun = mStun_result * DAT_004b1a90[DAT_004be304] / 100;
    else
        stun = mStun_result * DAT_004b1ab8[DAT_004be304] / 100;
    mStun_point += (short)stun;
    if (mStun_point > mStun_point_max)
        mStun_point = mStun_point_max;
}

#endif
