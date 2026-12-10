// Recovered from area0c6.cpp: area0c6_lamp_fall_check at 0x3e4ec0, 308 bytes.
// small thread: area0c6_lamp_fall_check

#ifndef RECOVERED_AREA0C6_LAMP_FALL_CHECK_CPP
#define RECOVERED_AREA0C6_LAMP_FALL_CHECK_CPP

// area0c6_lamp_fall_check  0x3e4ec0  (308 bytes)  from area0c6.cpp
// When the player triggers lamp `type`'s action attribute, set that
// lamp's event flag, mark the attribute used, rumble the pad, shake the
// screen and play the crash sound.  Returns -1 when it fell, 0 if not.

struct ACT_ATR_PARAM {
    unsigned char _pad_0[4];
    unsigned short mFlag; // +0x4
};

class classPLAYER {
public:
    unsigned char _pad_0[0x6c2];
    unsigned char mPad_no; // +0x6c2
};

class classACT_ATR {
public:
    ACT_ATR_PARAM *act_atr_check(unsigned char, unsigned char, unsigned char, unsigned char);
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int, float (*)[4]);
};

class classPAD {
public:
    void vib_set_large(int, unsigned char, unsigned char, unsigned short);
};

class classSCREEN_EFFECT {
public:
    void quake_on(unsigned char, unsigned short, unsigned short, unsigned short);
};

extern classACT_ATR DAT_004e8080;
extern classWORK_MAN DAT_004e69e0;
extern classPAD DAT_004bc400;
extern classSCREEN_EFFECT DAT_004e6980;
extern unsigned int DAT_00552230[];
extern unsigned int DAT_004887d0[];
extern unsigned char DAT_004b19a4[] __attribute__((section(".sdata")));

void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

int area0c6_lamp_fall_check(unsigned char type)
{
    ACT_ATR_PARAM *pAp;
    int ret;
    classPLAYER *pPl;

    ret = 0;
    pAp = DAT_004e8080.act_atr_check(0, 5, DAT_004b19a4[type], 255);
    if (pAp) {
        pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
        ret = -1;
        DAT_00552230[DAT_004887d0[type] >> 5] |= 1 << (DAT_004887d0[type] & 31);
        if (pAp)
            pAp->mFlag |= 2;
        if (pPl)
            DAT_004bc400.vib_set_large(pPl->mPad_no, 255, 84, 60);
        DAT_004e6980.quake_on(0, 0, 4096, 60);
        se_call(0x480c00, 0xc61, 0, 0, 0, 0);
    }
    return ret;
}

#endif
