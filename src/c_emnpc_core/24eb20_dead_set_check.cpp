#ifndef RECOVERED_C_EMNPC_CORE_DEAD_SET_CHECK_CPP
#define RECOVERED_C_EMNPC_CORE_DEAD_SET_CHECK_CPP

// Recovered from c_emnpc_core.cpp: classEMNPC_CORE::dead_set_check at
// 0x24eb20, 136 bytes.  Returns 0 unless the core's +0x710 word has bit
// 0x800000.  The dead path sets die type 4 (+0x71e), clears the +0x382
// term to -1, calls die_start(0), clears the +0x77c byte, notifies the
// global ENEMY_MAN at 0x4e7ce0 through kill_set(this), then calls the
// per-entity callback at +0x694 indexed by the +0x15 byte; returns 1.
//
// The positive guard (`if (m710 & 0x800000) { ... rep = 1; } return rep;`)
// with rep = 0 keeps v0 zero across the check and gives retail's beqz
// layout.  `m77c = 0;` must come before the kill_set call so the address
// materialisation stays ahead of the jal and the byte store fills its
// delay slot.

class classEMNPC_CORE;

class classENEMY_MAN {
public:
    void kill_set(classEMNPC_CORE *pEm);
};

extern classENEMY_MAN DAT_004e7ce0;

class classEMNPC_CORE {
public:
    char pad0[0x15];
    unsigned char m15;
    char pad1[0x382 - 0x16];
    short m382;
    char pad2[0x694 - 0x384];
    void (*mFn[1])(classEMNPC_CORE *);
    char pad3[0x710 - 0x698];
    unsigned int m710;
    char pad4[0x71e - 0x714];
    unsigned char m71e;
    char pad5[0x77c - 0x71f];
    unsigned char m77c;

    int dead_set_check();
    void die_start(int type);
};

int classEMNPC_CORE::dead_set_check()
{
    int rep = 0;
    if ((m710 & 0x800000) != 0) {
        m71e = 4;
        m382 = -1;
        die_start(0);
        m77c = 0;
        DAT_004e7ce0.kill_set(this);
        void (*fn)(classEMNPC_CORE *) = mFn[m15];
        if (fn != 0)
            fn(this);
        rep = 1;
    }
    return rep;
}

#endif
