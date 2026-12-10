// Recovered from c_player.cpp: player_main at 0x14d1e0, 188 bytes.
// sibling clone of 0x24f9b0 emnpc_main (tools/siblings.py)

#ifndef RECOVERED_PLAYER_MAIN_CPP
#define RECOVERED_PLAYER_MAIN_CPP

// Sibling clone of emnpc_main (0x24f9b0) onto player_main (0x14d1e0) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Recovered from c_emnpc_core.cpp: player_main at 0x24f9b0, 188 bytes.
// player_main matched (group2), PTMF table core_init/core_move/core_erase

#ifndef RECOVERED_EMNPC_MAIN_CPP
#define RECOVERED_EMNPC_MAIN_CPP

// classPLAYER::player_main at 0x24f9b0 (c_emnpc_core.cpp).

class classPLAYER {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;       // +0x14
    void player_main(void);
    void core_init(void);
    void core_move(void);
    void core_erase(void);
};

void classPLAYER::player_main(void)
{
    void (classPLAYER::*pFunc[3])(void) = {
        &classPLAYER::core_init,
        &classPLAYER::core_move,
        &classPLAYER::core_erase,
    };

    (this->*pFunc[mRno0])();
}

#endif

#endif
