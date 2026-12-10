// Recovered from com_damage.cpp: Com_damage_duck_high at 0x1bc700, 984 bytes.
// duck high hit: thrown up/back, clamped speeds

// Com_damage_duck_high at 0x1bc700, 984 bytes.
// High hit while ducking: the character is thrown up and back (speeds
// scaled by the hit power and clamped), flies until it lands, then
// slides to a stop and gets up.

#ifndef RECOVERED_COM_DAMAGE_DUCK_HIGH_CPP
#define RECOVERED_COM_DAMAGE_DUCK_HIGH_CPP

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int frame, int blend);
    char pad0[0x30];
    int m34;
};
class classCHARACTER {
public:
    char pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    char pad0[0x30 - 3];
    unsigned long long m30;
    char pad1[0x90 - 0x38];
    float mPos[4];                  // +0x90
    char pad2[0xb2 - 0xa0];
    short mDir_y;
    char pad3[0xe0 - 0xb4];
    char *mpWmat;                   // +0xe0
    char pad3b[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion;
    char pad4[0x244 - 0x220];
    float m244;
    float m248;
    char pad5[0x306 - 0x24c];
    short m306;
    char pad7[0x468 - 0x308];
    unsigned short mDamage_dir;
    char pad7b[0x46e - 0x46a];
    unsigned char m46e;
    unsigned char m46f;
    char pad8[0x4c8 - 0x470];
    signed char m4c8;
    char pad9[0x5de - 0x4c9];
    short m5de;
    char pad10[0x668 - 0x5e0];
    signed char m668;
    signed char m669;
    char pad11[0x674 - 0x66a];
    float m674;
};

extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void hit_stop_init(classCHARACTER *, unsigned int, unsigned int, unsigned int);
extern "C" void Pos_set(classCHARACTER *, float, float, float);

int Com_damage_duck_high(classCHARACTER *pCom)
{
    unsigned int ret_flag = 0;

    switch (pCom->m668) {
    case 0:
        pCom->mpMotion->set(282, 64);
        pCom->mDir_y = (pCom->mDamage_dir + 2048) & 0xfff;
        pCom->m248 = 3.0f * (pCom->m306 / 100);
        pCom->m244 = 10.0f * (pCom->m306 / 100) * (4 - (pCom->m46e + 2) / 3);
        if (pCom->m248 < 6.0f)
            pCom->m248 = 6.0f;
        if (pCom->m248 > 20.0f)
            pCom->m248 = 20.0f;
        if (pCom->m244 < 12.0f)
            pCom->m244 = 12.0f;
        if (pCom->m244 > 30.0f)
            pCom->m244 = 30.0f;
        pCom->m4c8 = 1;
        pCom->m668++;
        pCom->m669 = 0;
        se_call_setid_com(0x054c090e, (unsigned int)pCom, pCom->mGroup, pCom->mId, pCom->mPos, 0, 0, 0);
        Set_all_tbl_efc_pos(59, 2048, (float *)(pCom->mpWmat + 48));
        pCom->m30 |= 5;
        break;
    case 1:
        hit_stop_init(pCom, pCom->m46f, 0, 0);
        pCom->m668++;
    case 2:
        if (pCom->m4c8 == 0) {
            if (pCom->m669 == 0) {
                pCom->mpMotion->set(283, 64);
                pCom->m4c8 = 1;
                pCom->m244 = -pCom->m674 / 4.0f;
                Pos_set(pCom, 0.0f, pCom->m244, -pCom->m248);
                pCom->m669 = 1;
            } else {
                pCom->mpMotion->set(285, 64);
                Pos_set(pCom, 0.0f, 0.0f, -pCom->m248);
                pCom->m668++;
            }
        } else if (pCom->m5de == 0) {
            Pos_set(pCom, 0.0f, pCom->m244, -pCom->m248);
            pCom->m244 -= 1.0f;
        }
        pCom->m674 = pCom->m244;
        if (pCom->m4c8)
            pCom->mpMotion->m34 |= 8;
        pCom->m30 |= 4;
        break;
    case 3:
        if (pCom->mpMotion->end_check(0)) {
            pCom->mpMotion->set(286, 64);
            ret_flag = 1;
            pCom->m668++;
        }
    case 4:
        pCom->m30 |= 8;
        break;
    }
    return ret_flag;
}

#endif
