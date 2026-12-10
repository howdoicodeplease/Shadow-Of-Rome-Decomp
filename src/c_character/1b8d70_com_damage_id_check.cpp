// Recovered from c_character.cpp: com_damage_id_check at 0x1b8d70, 1512 bytes.
// fable2 clean C

// Recovered from com_damage.cpp: com_damage_id_check at 0x1b8d70, 1512 bytes.
// Filters the hit flags against the character's state (stun and guard meters,
// armour, flying) and returns the damage id to start.

#ifndef RECOVERED_COM_DAMAGE_ID_CHECK_CPP
#define RECOVERED_COM_DAMAGE_ID_CHECK_CPP

struct WEP_TBL {
    short m0;
    char pad[38];
};
extern WEP_TBL DAT_00451fc4[];
extern unsigned char DAT_004be2fd;

class classWEAPON {
public:
    char pad0[2];
    unsigned char m2;
};
class classCHARACTER {
public:
    char pad00[1];
    unsigned char mGroup;
    char pad01[0x20 - 2];
    unsigned long mCondition;
    unsigned long m28;
    char pad02[0x38 - 0x30];
    unsigned long m38;
    char pad1[0x306 - 0x40];
    short m306;
    char pad2[0x382 - 0x308];
    short m382;
    char pad3[0x46a - 0x384];
    unsigned short m46a;
    unsigned short m46c;
    char pad4[0x4c8 - 0x46e];
    signed char m4c8;
    char pad5[0x4d8 - 0x4c9];
    short m4d8;
    short m4da;
    short m4dc;
    short m4de;
    char pad6[0x544 - 0x4e0];
    classWEAPON *m544;
    char pad7[0x6d0 - 0x548];
    short m6d0;

    int com_damage_id_check(unsigned long id, unsigned int type);
};

int classCHARACTER::com_damage_id_check(unsigned long id, unsigned int type)
{
    if (id & 0x100000) {
        return 22;
    }
    if (id & 0x200000) {
        if (!(m28 & 0x20000000000UL)) {
            if (m4da < m46a) {
                m4da = m46a;
            }
        }
        else {
            if (m4d8 < m46a / 10) {
                m4d8 = m46a / 10;
            }
        }
    }
    if (id & 0xc4000) {
        if (!(m28 & 0x20000000000UL)
            && ((id & 0x200000) || (m28 & 0x40000000000UL))) {
            if ((m4d8 = m4da / 10) < 180) {
                m4d8 = 180;
            }
            m4da = 0;
            mCondition |= 0x80000000000000UL;
            if (m4c8 == 0 && !(id & 0x20030)) {
                return 20;
            }
        }
        if (id & 0xc0000) {
            id &= 0xfffffdffffffffffUL;
        }
    }
    id &= 0xffffffffffd7ffffUL;
    if (id & 0x400000) {
        if (m4dc < m46c) {
            m4dc = m46c;
        }
        id &= 0xffffffffffbfffffUL;
    }
    if (id & 0x10000) {
        if (!(m38 & 8)) {
            id &= 0xfffffffffffeffffUL;
            m4de = 30;
        }
    }
    if (id & 0x2000) {
        if (mGroup == 0 && !(m28 & 0x18)) {
            id &= 0xffffffffffffdfffUL;
        }
        if (m38 & 0x14000004feUL) {
            id &= 0xffffffffffffdfffUL;
        }
        if ((id & 0xffffff) == 0) {
            id &= 0xfffffdffffffffffUL;
        }
    }
    if (id & 0x7ad3cf) {
        unsigned long armor = m38 & 8;

        if (armor && (id & 0x20000000000UL)) {
            id |= 0x40;
        }
        if (DAT_004be2fd != 1) {
            if ((!(id & 0x80000000000UL) && type >= 4) || m4c8 != 0 || armor) {
                id |= 8;
                if (m306 < 100) {
                    m306 = 100;
                }
            }
        }
    }
    if (m4c8 != 0) {
        id &= 0xffffffffffffffbfUL;
    }
    if (id & 0x100) {
        id &= 0xfffffffffffffeffUL;
        id |= 8;
    }
    if (id & 1) {
        if (!(m28 & 0x40000000)) {
            id &= 0xfffffffffffffffeUL;
            id |= 2;
        }
    }
    if (id & 0x20000) {
        return 25;
    }
    if (mGroup == 0 && (id & 0xffffff)) {
        if ((m28 & 0x100) && m382 >= 0) {
            return 24;
        }
        if ((m28 & 0x80) && m6d0 != 0) {
            return 23;
        }
    }
    if (id & 0x80) {
        return 5;
    }
    if (id & 0x40) {
        if (m544 != 0 && DAT_00451fc4[m544->m2].m0 != 0 && !(m38 & 8)) {
            return 1;
        }
        return 15;
    }
    if (id & 0x20) {
        return 4;
    }
    if (id & 0x10) {
        return 3;
    }
    if (id & 8) {
        return 2;
    }
    if (id & 4) {
        return 1;
    }
    if (id & 2) {
        return 0;
    }
    if ((id & 0x4000) && m382 >= 0) {
        return 18;
    }
    if (id & 0x8000) {
        return 19;
    }
    if ((id & 0x200) && !(m38 & 0x40) && m382 >= 0) {
        return 10;
    }
    if (id & 0x400) {
        return 11;
    }
    if (id & 0x800) {
        return 12;
    }
    if (id & 1) {
        return 14;
    }
    if (id & 0x40000) {
        return 21;
    }
    return (id & 0x2000) ? 17 : 27;
}

#endif
