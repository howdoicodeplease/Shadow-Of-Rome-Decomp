// Recovered from c_character.cpp: com_damage_life_set at 0x1b8890, 812 bytes.
// group3 clean C

#ifndef RECOVERED_COM_DAMAGE_LIFE_SET_CPP
#define RECOVERED_COM_DAMAGE_LIFE_SET_CPP

class classWEAPON {
public:
    char pad0[0x382];
    short mLife;
};

class classSAVEDATA {
public:
    void gain_career(int, int);
};

class classCHARACTER {
public:
    char pad0;
    unsigned char m1;
    char pad1[0x30 - 2];
    unsigned long m30;
    char pad2[0xe0 - 0x38];
    float (*mpMatrix)[4];
    char pad3[0x468 - 0xe4];
    unsigned short m468;
    char pad4[0x46e - 0x46a];
    unsigned char m46e;
    char pad5[0x534 - 0x46f];
    classWEAPON *mp534;
    classWEAPON *mp538;
    char pad6[0x544 - 0x53c];
    classWEAPON *mp544;
    classWEAPON *mp548;
    int com_damage_life_set_sub(classWEAPON *pWep, unsigned long attr, int dmg);
    void com_damage_life_set(int dmg);
    void com_damage_life_set(unsigned long attr, int dmg);
};

extern classSAVEDATA DAT_00551c00;
int Dir_base_get(float (*)[4], int);
int Dir_base_get2(float (*)[4], int, int);

void classCHARACTER::com_damage_life_set(unsigned long attr, int dmg)
{
    int hit = 0;
    classWEAPON *pWep;
    unsigned char type;

    if (dmg > 0) {
        if ((pWep = mp534) != 0) {
            if (m46e > 3) {
                if (Dir_base_get(mpMatrix, m468) ^ 1) {
                    if (m46e % 3 == 0)
                        hit = 1;
                } else {
                    if (m46e % 3 == 1)
                        hit = 1;
                }
            }
            if (!hit && m46e == 8 && Dir_base_get2(mpMatrix, m468, m46e) == 2)
                hit = 1;
            if (hit) {
                dmg = com_damage_life_set_sub(pWep, attr, dmg);
                if (pWep->mLife <= 0)
                    m30 |= 0x20000000000UL;
            }
        }
        if (!hit && (pWep = mp538) != 0) {
            if (m46e > 3) {
                if (Dir_base_get(mpMatrix, m468) ^ 1) {
                    if (m46e % 3 == 1)
                        hit = 1;
                } else {
                    if (m46e % 3 == 0)
                        hit = 1;
                }
            }
            if (!hit && m46e == 8 && Dir_base_get2(mpMatrix, m468, m46e) == 3)
                hit = 1;
            if (hit) {
                dmg = com_damage_life_set_sub(pWep, attr, dmg);
                if (pWep->mLife <= 0)
                    m30 |= 0x20000000000UL;
            }
        }
        if (!hit && (pWep = mp544) != 0 && m46e >= 7 && m46e < 10) {
            dmg = com_damage_life_set_sub(pWep, attr, dmg);
            hit = 1;
            if (pWep->mLife <= 0) {
                m30 |= 0x10000000000UL;
                if (!m1)
                    DAT_00551c00.gain_career(32, 1);
            }
        }
        if (!hit && (pWep = mp548) != 0 && m46e > 0) {
            dmg = com_damage_life_set_sub(pWep, attr, dmg);
            if (pWep->mLife <= 0)
                m30 |= 0x20000000000UL;
        }
    }
    com_damage_life_set(dmg);
}

#endif
