// Recovered from c_character.cpp: com_damage_weapon_life_set at 0x1b8310, 808 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_WEAPON_LIFE_SET_CPP
#define RECOVERED_COM_DAMAGE_WEAPON_LIFE_SET_CPP

class classWEAPON {
public:
    char pad0[2];
    unsigned char mNo;
    char pad1[0x382 - 3];
    short mLife;
    char pad2[0x4e8 - 0x384];
    unsigned long m4e8;
    void life_set(int, int);
};

class classCHARACTER {
public:
    char pad0[0x30];
    unsigned long m30;
    char pad1[0x4c9 - 0x38];
    signed char mGuard_type;
    char pad2[0x51c - 0x4ca];
    classWEAPON *mp51c;
    classWEAPON *mp520;
    void com_damage_weapon_life_set(unsigned long attr, int dmg, int flag);
};

struct WEP_PARAM {
    short mGuard_rate;
    short m2;
    short m4;
    short mLife_rate;
    char pad[0x20];
};

extern WEP_PARAM DAT_00451fc4[];

void classCHARACTER::com_damage_weapon_life_set(unsigned long attr, int dmg, int flag)
{
    classWEAPON *p51c = mp51c;
    classWEAPON *p520 = mp520;

    if (flag) {
        switch (mGuard_type & 0xf) {
        case 1:
            if (p51c) {
                if (p51c->m4e8 & 0x0400000000000000UL) {
                    p51c->life_set(1, 0);
                } else {
                    dmg = dmg * DAT_00451fc4[p51c->mNo].mLife_rate / 100;
                    p51c->life_set(0, -dmg);
                    if (p51c->mLife <= 0)
                        m30 |= 0x80000000000UL;
                }
            }
            break;
        case 2:
            if (p520) {
                p520->life_set(0, -(dmg * DAT_00451fc4[p520->mNo].mLife_rate / 100));
                if (p520->mLife <= 0)
                    m30 |= 0x40000000000UL;
            }
            break;
        }
    } else if (mGuard_type && (attr & 0x3e)) {
        switch (mGuard_type & 0xf) {
        case 1:
            if (p51c) {
                if (p51c->m4e8 & 0x0400000000000000UL) {
                    p51c->life_set(1, 0);
                } else {
                    p51c->life_set(0, -(dmg * DAT_00451fc4[p51c->mNo].mLife_rate / 100) / 2);
                    if (p51c->mLife <= 0)
                        m30 |= 0x80000000000UL;
                }
            }
            break;
        case 2:
            if (p520) {
                p520->life_set(0, -(dmg * DAT_00451fc4[p520->mNo].mLife_rate / 100) / 2);
                if (p520->mLife <= 0)
                    m30 |= 0x40000000000UL;
            }
            break;
        }
    }
}

#endif
