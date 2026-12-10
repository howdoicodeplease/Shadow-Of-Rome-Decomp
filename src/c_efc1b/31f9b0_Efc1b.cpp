// Recovered from c_efc1b.cpp: Efc1b at 0x31f9b0, 180 bytes.
// Eight-case EFC1B dispatcher: Efc18 plus the case 7 block (efc1b07_move); the switch table lives at 0x4a1120.

#ifndef RECOVERED_EFC1B_CPP
#define RECOVERED_EFC1B_CPP

#ifndef RECOVERED_C_EFC18_EFC18_CPP
#define RECOVERED_C_EFC18_EFC18_CPP

// Recovered from c_efc18.cpp: Efc18 at 0x2f5e80, 164 bytes.
// Dense dispatch on the classEFC18 state byte at +3: states 0..6 call the
// blood-smoke/earth/pline/neck/neck2/earth2/stick bodies.  MWCC emits the
// 7-entry jump table at 0x4a1120 (pinned with --rodata).

class classEFFECT;

class classEFC18 {
public:
    char pad0[3];
    unsigned char m3;

    void efc1b00_move();
    void efc1b01_move();
    void efc1b02_move();
    void efc1b03_move();
    void efc1b04_move();
    void efc1b05_move();
    void efc1b06_move();
    void efc1b07_move();
};

void Efc1b(classEFFECT *pEfc)
{
    classEFC18 *p = (classEFC18 *)pEfc;

    switch (p->m3) {
    case 0:
        p->efc1b00_move();
        break;
    case 1:
        p->efc1b01_move();
        break;
    case 2:
        p->efc1b02_move();
        break;
    case 3:
        p->efc1b03_move();
        break;
    case 4:
        p->efc1b04_move();
        break;
    case 5:
        p->efc1b05_move();
        break;
    case 6:
        p->efc1b06_move();
        break;
    case 7:
        p->efc1b07_move();
        break;
    }
}

#endif

#endif
