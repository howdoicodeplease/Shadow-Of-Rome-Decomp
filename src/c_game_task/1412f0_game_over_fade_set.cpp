// Recovered from c_game_task.cpp: game_over_fade_set at 0x1412f0, 556 bytes.
// clean C; colour is rr + (gg << 8) + (bb << 16), case 2 of DAT_004be2fa sets bb first

// classGAME_TASK::game_over_fade_set at 0x1412f0 (c_game_task.cpp)
// Picks the game-over fade times from the game mode and the fade colour from
// the colour setting, then starts a fade in (fade_type 1) or a fade out.

#ifndef RECOVERED_GAME_OVER_FADE_SET_CPP
#define RECOVERED_GAME_OVER_FADE_SET_CPP

class classFADE_TASK {
public:
    void fade_in(unsigned short time, unsigned int col, unsigned int flag, unsigned char alpha, unsigned int z);
    void fade_out(unsigned short time, unsigned int col, unsigned int flag, unsigned char alpha, unsigned int z);
};

class classGAME_TASK {
public:
    void game_over_fade_set(int fade_type);
};

extern classFADE_TASK DAT_00503b40;
extern unsigned char DAT_004be2f8;
extern unsigned char DAT_004be2f9;
extern unsigned char DAT_004be2fa;

void classGAME_TASK::game_over_fade_set(int fade_type)
{
    unsigned int rr;
    unsigned int gg;
    unsigned int bb;
    unsigned short in_time;
    unsigned short out_time;

    switch (DAT_004be2f8) {
    case 0:
        in_time = out_time = 60;
        break;
    case 1:
        in_time = out_time = 60;
        break;
    case 2:
        switch (DAT_004be2f9) {
        case 3:
        case 4:
        case 5:
        case 6:
            return;
        }
        out_time = 120;
        in_time = 60;
        break;
    case 3:
    default:
        out_time = 10;
        in_time = 30;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        out_time = 90;
        in_time = 60;
        break;
    }
    switch (DAT_004be2fa) {
    case 1:
    default:
        bb = 0;
        gg = 0;
        rr = 0;
        break;
    case 2:
        bb = 255;
        gg = bb;
        rr = bb;
        break;
    case 3:
        rr = 72;
        bb = 0;
        gg = 0;
        break;
    }
    if (fade_type == 1) {
        DAT_00503b40.fade_in(in_time, rr + (gg << 8) + (bb << 16), 0, 255, 0xfffffd);
    } else if (DAT_004be2fa == 3) {
        DAT_00503b40.fade_out(out_time, rr + (gg << 8) + (bb << 16), 0, 4, 0xfffffd);
    } else if (DAT_004be2fa != 1) {
        DAT_00503b40.fade_out(out_time, rr + (gg << 8) + (bb << 16), 0, 255, 0xfffffd);
    } else {
        DAT_00503b40.fade_out(out_time, rr + (gg << 8) + (bb << 16), 0x100000, 255, 0xfffffd);
    }
}

#endif
