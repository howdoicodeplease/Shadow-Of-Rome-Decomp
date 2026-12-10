// Recovered from area042.cpp: Prisoner_voice_control at 0x312670, 524 bytes.
// random prisoner voices for area 042

// Recovered from area042.cpp: Prisoner_voice_control at 0x312670, 524 bytes.
// Plays random prisoner voices in area 042. Each of the 4 voice channels
// has a timer; the first call starts them at random values below 48. When a
// timer runs out the channel plays one of 4 voices from one of the first
// three prisoner positions and waits another 120 to 299 frames.

#ifndef RECOVERED_PRISONER_VOICE_CONTROL_CPP
#define RECOVERED_PRISONER_VOICE_CONTROL_CPP

void se_call(unsigned int G_I_T_R, unsigned int dis_id, float *Fv, unsigned int flg,
             signed char Par0, unsigned char Par1);

// Shared pseudo-random seed, stepped in place as one assignment expression.
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

// The original keeps these as statics of the function.
extern short voice_timer[4] __attribute__((section(".sdata")));
extern signed char voice_init __attribute__((section(".sdata")));

void Prisoner_voice_control(void)
{
    float prisoner_pos[4][4] __attribute__((aligned(16))) = {
        {1649.0f, 0.0f, -3.0f, 1.0f},
        {1590.0f, 0.0f, -423.0f, 1.0f},
        {1408.0f, 0.0f, -808.0f, 1.0f},
        {847.0f, 0.0f, -1435.0f, 1.0f},
    };
    unsigned char i;
    unsigned int rnd;

    if (voice_init == 0) {
        for (i = 0; i < 4; i++) {
            voice_timer[i] = RAND_STEP() & 0x2f;
        }
        voice_init = 1;
    }
    for (i = 0; i < 4; i++) {
        if (voice_timer[i] <= 0) {
            rnd = RAND_STEP();
            se_call((((rnd >> 7) & 3) + 1) << 24 | 0x130c00, 1057 + i,
                    prisoner_pos[rnd % 3], 0, 0, 0);
            voice_timer[i] = RAND_STEP() % 180 + 120;
        }
        voice_timer[i]--;
    }
}

#endif
