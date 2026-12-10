// Recovered from c_emnpc_unit.cpp: unit_main at 0x28d9e0, 188 bytes.
// sibling clone of 0x24f9b0 emnpc_main (tools/siblings.py)

#ifndef RECOVERED_UNIT_MAIN_CPP
#define RECOVERED_UNIT_MAIN_CPP

// Sibling clone of emnpc_main (0x24f9b0) onto unit_main (0x28d9e0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_emnpc_core.cpp: unit_main at 0x24f9b0, 188 bytes.
// unit_main matched (group2), PTMF table core_init/core_move/core_erase

#ifndef RECOVERED_EMNPC_MAIN_CPP
#define RECOVERED_EMNPC_MAIN_CPP

// classEMNPC_UNIT::unit_main at 0x24f9b0 (c_emnpc_core.cpp).

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    void unit_main(void);
    void core_init(void);
    void core_move(void);
    void core_erase(void);
};

void classEMNPC_UNIT::unit_main(void)
{
    void (classEMNPC_UNIT::*pFunc[3])(void) = {
        &classEMNPC_UNIT::core_init,
        &classEMNPC_UNIT::core_move,
        &classEMNPC_UNIT::core_erase,
    };

    (this->*pFunc[mRno0])();
}

#endif

#endif
