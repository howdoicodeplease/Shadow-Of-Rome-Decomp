// Recovered from c_emnpc_core.cpp: emnpc_main at 0x24f9b0, 188 bytes.
// emnpc_main matched (group2), PTMF table core_init/core_move/core_erase

#ifndef RECOVERED_EMNPC_MAIN_CPP
#define RECOVERED_EMNPC_MAIN_CPP

// classEMNPC_CORE::emnpc_main at 0x24f9b0 (c_emnpc_core.cpp).

class classEMNPC_CORE {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    void emnpc_main(void);
    void core_init(void);
    void core_move(void);
    void core_erase(void);
};

void classEMNPC_CORE::emnpc_main(void)
{
    void (classEMNPC_CORE::*pFunc[3])(void) = {
        &classEMNPC_CORE::core_init,
        &classEMNPC_CORE::core_move,
        &classEMNPC_CORE::core_erase,
    };

    (this->*pFunc[mRno0])();
}

#endif
