#ifndef RECOVERED_C_EMNPC_UNIT_INTO_WORLD_CPP
#define RECOVERED_C_EMNPC_UNIT_INTO_WORLD_CPP

// Recovered from c_emnpc_unit.cpp: classEMNPC_UNIT::into_world at 0x28cf80,
// 212 bytes.  A single-case switch on the 64-bit +0xc90 value (16 << 32)
// bumps the +0x14 byte and needs the switch form to keep the out-of-line
// branch-over layout.  The +0xc88/+0xc90 values are then copied to the +0x20/
// +0x28 and +0x30/+0x38 pairs with chained assignments (one load each), the
// +0x90 controller runs target_recalc (0x235010), and the unit bars are reset
// to 0x82/0x3c (the 0x3c pair only when the signed +0x698 flag is clear)
// before clearing the controller state and +0x63d.

class classEM_CONTROLLER {
public:
    char pad0[0x630];
    unsigned char m630;
    char pad1[0x63d - 0x631];
    signed char m63d;
    char pad2[0x698 - 0x63e];
    signed char m698;

    void target_recalc();
};

class classEMNPC_UNIT {
public:
    char pad0[0x14];
    unsigned char m14b;
    char pad1[0x20 - 0x15];
    unsigned long m20;
    unsigned long m28;
    unsigned long m30;
    unsigned long m38;
    char pad2[0xc88 - 0x40];
    unsigned long mC88;
    unsigned long mC90;
    char pad3[0xca0 - 0xc98];
    short mca0;
    short mca2;
    signed char mca4;

    void into_world();
};

void classEMNPC_UNIT::into_world()
{
    classEM_CONTROLLER *pCtrl =
        (classEM_CONTROLLER *)((char *)this + 0x90);

    switch (mC90) {
    case 0x1000000000UL:
        *(unsigned int *)&m14b = m14b + 0x200;
        break;
    }
    m20 = m28 = mC88;
    m30 = m38 = mC90;
    pCtrl->target_recalc();
    mca0 = 0x82;
    mca2 = 0x82;
    mca4 &= ~1;
    pCtrl->m630 = 0;
    if (pCtrl->m698 == 0) {
        mca0 = 0x3c;
        mca2 = 0x3c;
        mca4 &= ~1;
    }
    mca0 = 0x82;
    mca2 = 0x82;
    mca4 &= ~1;
    pCtrl->m63d = 0;
}

#endif
