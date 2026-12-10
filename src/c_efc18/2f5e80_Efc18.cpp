#ifndef RECOVERED_C_EFC18_EFC18_CPP
#define RECOVERED_C_EFC18_EFC18_CPP

// Recovered from c_efc18.cpp: Efc18 at 0x2f5e80, 164 bytes.
// Dense dispatch on the classEFC18 state byte at +3: states 0..6 call the
// blood-smoke/earth/pline/neck/neck2/earth2/stick bodies.  MWCC emits the
// 7-entry jump table at 0x4a0b20 (pinned with --rodata).

class classEFFECT;

class classEFC18 {
public:
    char pad0[3];
    unsigned char m3;

    void efc1800_blood_smoke();
    void efc1801_blood_earth();
    void efc1802_blood_pline();
    void efc1803_blood_neck();
    void efc1804_blood_neck2();
    void efc1805_blood_earth2();
    void efc1806_blood_stick();
};

void Efc18(classEFFECT *pEfc)
{
    classEFC18 *p = (classEFC18 *)pEfc;

    switch (p->m3) {
    case 0:
        p->efc1800_blood_smoke();
        break;
    case 1:
        p->efc1801_blood_earth();
        break;
    case 2:
        p->efc1802_blood_pline();
        break;
    case 3:
        p->efc1803_blood_neck();
        break;
    case 4:
        p->efc1804_blood_neck2();
        break;
    case 5:
        p->efc1805_blood_earth2();
        break;
    case 6:
        p->efc1806_blood_stick();
        break;
    }
}

#endif
