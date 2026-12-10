#ifndef RECOVERED_EMFA_WEPDD_CK_CPP
#define RECOVERED_EMFA_WEPDD_CK_CPP

// Recovered from emfa.cpp: emfa_wepdd_ck at 0x4012b0, 212 bytes.
// Weapon durability gate.  pEm->mpWep (+0x51c) must be non-null and its type
// byte at +2 must be 221.  A bool `result` then selects between two range
// tests on the global mode byte at 0x4be304:
//   mode == 3: result = (m382 <= m380 / 2)
//   otherwise: result = (m382 < 7681)
// with m380/m382 the signed shorts at pEm+0x380/+0x382.  When result is set
// the weapon's mLife (+0x382) is checked: at <= 10 the function returns,
// otherwise it calls 0x1a20c0(pWep, 1, 10).  When result is clear the call
// uses mLife_max (+0x380) as the third argument.
//
// The mode dispatch must be a switch, not if/else: the switch produces
// retail's beq/`b` layout with the then arm out of line.  The result local
// must be bool so the assignments use daddiu and the test uses beqz on the
// register (an int gives addiu, an unsigned char adds an andi 0xff).  The
// early-out test must be written `mLife <= 10`; the equivalent `< 11`
// changes the slti destination from at to v1.

extern unsigned char DAT_004be304;

class classWEAPON {
public:
    char pad0[2];
    unsigned char m2;
    char pad1[0x380 - 3];
    short mLife_max;
    short mLife;
};

class classEMNPC_CORE {
public:
    char pad0[0x380];
    short m380;
    short m382;
    char pad1[0x51c - 0x384];
    classWEAPON *mpWep;
};

extern "C" void ext_001a20c0(classWEAPON *, int, int);

void emfa_wepdd_ck(classEMNPC_CORE *pEm)
{
    classWEAPON *pWep = pEm->mpWep;
    bool result;
    if (pWep == 0)
        return;
    if (pWep->m2 != 221)
        return;
    result = 0;
    switch (DAT_004be304) {
    case 3:
        if (pEm->m382 <= pEm->m380 / 2)
            result = 1;
        break;
    default:
        if (pEm->m382 < 7681)
            result = 1;
        break;
    }
    if (result) {
        if (pWep->mLife <= 10)
            return;
        ext_001a20c0(pWep, 1, 10);
    } else {
        ext_001a20c0(pWep, 1, pWep->mLife_max);
    }
}

#endif
