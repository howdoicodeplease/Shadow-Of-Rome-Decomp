// Recovered from c_character.cpp: com_damage_life_set_sub at 0x1b8640, 580 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_LIFE_SET_SUB_CPP
#define RECOVERED_COM_DAMAGE_LIFE_SET_SUB_CPP

class classWEAPON {
public:
    char pad0[2];
    unsigned char mNo;
    char pad1[0x90 - 3];
    float mPos[4];
    void life_set(int, int);
};

class classCHARACTER {
public:
    char pad0;
    unsigned char m1;
    char pad1[0x90 - 2];
    float mPos[4];
    int com_damage_life_set_sub(classWEAPON *pWep, unsigned long attr, int dmg);
};

struct WEP_PARAM {
    short mGuard_rate;
    char pad[0x26];
};

extern WEP_PARAM DAT_00451fc4[];
void Set_hit_particle(float *);
void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

int classCHARACTER::com_damage_life_set_sub(classWEAPON *pWep, unsigned long attr, int dmg)
{
    int rate = DAT_00451fc4[pWep->mNo].mGuard_rate;
    int wdmg;
    int d;
    int w;
    unsigned long id;

    if (rate != 0) {
        if (attr & 0x1000000) {
            d = dmg * 40 / 100;
            w = dmg * 60 / 100;
        } else if (attr & 0x2000000) {
            d = dmg * 20 / 100;
            w = dmg * 30 / 100;
        } else if (attr & 0x4000000) {
            d = dmg * 40 / 100;
            w = dmg * 30 / 100;
        } else {
            d = dmg * 10 / 100;
            w = 0;
        }
        dmg = d * rate / 100;
        wdmg = w * rate / 100;
        if (wdmg != 0) {
            pWep->life_set(0, -wdmg);
            Set_hit_particle(pWep->mPos);
        }
        id = m1 == 0 ? 0x14000600 : 0x32000600;
        se_call_setid_com(id, (unsigned int)this, 4, pWep->mNo, mPos, 0, 0, 0);
    }
    return dmg;
}

#endif
