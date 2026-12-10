// Recovered from c_emnpc_core.cpp: chop_body_set_jpn at 0x246660, 704 bytes.

#ifndef RECOVERED_CHOP_BODY_SET_JPN_CPP
#define RECOVERED_CHOP_BODY_SET_JPN_CPP

class classSAVEDATA {
public:
    int gain_career(int id, int n);
};
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_00551410;

class classCHARACTER {
public:
    char pad0[0x4e8];
    unsigned long m4e8;
    char pad1[0x551 - 0x4f0];
    unsigned char m551;
    unsigned short m552;
    void weapon_blow_set(int no, int dir);
};

int Dir_base_get(float (*pBase)[4], int dir);

class classEMNPC_CORE {
public:
    char pad0[0xe0];
    float (*mpBase)[4];
    char pad1[0x468 - 0xe4];
    unsigned short mDam_dir;
    char pad2[0x47c - 0x46a];
    int m47c;
    char pad3[0x520 - 0x480];
    classCHARACTER *m520;
    int m524;
    int m528;
    char pad4[0x544 - 0x52c];
    classCHARACTER *m544;
    char pad5[0x6e8 - 0x548];
    unsigned int m6e8;
    unsigned int m6ec;
    char pad6[0x7d5 - 0x6f0];
    signed char m7d5;

    int chop_body_set_jpn(int type);
    void chop_parts_disp_off2(void);
    void blow(int no) { ((classCHARACTER *)this)->weapon_blow_set(no, Dir_base_get(mpBase, mDam_dir) ^ 1); }
};

static inline void neck_blood_set(classEMNPC_CORE *pEm)
{
    classCHARACTER *p;
    if (DAT_00551410 && pEm->m7d5 == 0 && (p = pEm->m544) != 0) {
        p->m551 = 4;
        p->m552 = 180;
    }
}

int classEMNPC_CORE::chop_body_set_jpn(int type)
{
    unsigned int bit;

    switch (type) {
    case 0:
        neck_blood_set(this);
        blow(10);
        bit = 4;
        if (m47c) DAT_00551c00.gain_career(100, 1);
        break;
    case 1:
        if (m524) blow(2);
        if (m520 && (m520->m4e8 & 0x200000000000ULL)) blow(1);
        blow(0);
        bit = 1;
        if (m47c) DAT_00551c00.gain_career(101, 1);
        break;
    case 2:
        if (m528) blow(3);
        blow(1);
        bit = 2;
        if (m47c) DAT_00551c00.gain_career(101, 1);
        break;
    case 3:
        bit = 15;
        neck_blood_set(this);
        blow(10);
        blow(0);
        blow(1);
        if (m47c) DAT_00551c00.gain_career(102, 1);
        break;
    }
    m6ec = m6e8;
    m6e8 &= ~bit;
    chop_parts_disp_off2();
    return 0;
}

#endif
