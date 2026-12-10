// Recovered from c_saveload.cpp: continue_data_set at 0x33db40, 132 bytes.
// struct copies of the save block and its backup, then memcpy to the save buffer

#ifndef RECOVERED_CONTINUE_DATA_SET_CPP
#define RECOVERED_CONTINUE_DATA_SET_CPP

#ifndef RECOVERED_C_SAVELOAD_CONTINUE_DATA_SET_CPP
#define RECOVERED_C_SAVELOAD_CONTINUE_DATA_SET_CPP

// Recovered from c_saveload.cpp: classSAVELOAD::continue_data_set at
// 0x33db40, 132 bytes. Restores the continue block from its backup and
// copies the game data to the global save buffer.

extern "C" void* memcpy(void* dst, const void* src, unsigned int size);

struct SAVE_GAME_DATA {
    long data[620];
};

struct SAVE_HEADER {
    char data[24];
};

class classSAVELOAD {
public:
    unsigned char _pad_0[0xca8];
    SAVE_GAME_DATA game;            // +0x0ca8
    SAVE_HEADER header;             // +0x2008
    int value_a;                    // +0x2020
    int value_b;                    // +0x2024
    SAVE_GAME_DATA saved_game;      // +0x2028
    SAVE_HEADER continue_header;    // +0x3388
    int continue_a;                 // +0x33a0
    int continue_b;                 // +0x33a4
    void continue_data_set(void);
};

extern unsigned char DAT_00551c00[] __attribute__((section(".data")));

void classSAVELOAD::continue_data_set(void)
{
    game = saved_game;
    header = continue_header;
    value_a = continue_a;
    value_b = continue_b;
    memcpy(DAT_00551c00, &game, sizeof(SAVE_GAME_DATA));
}

#endif

#endif
