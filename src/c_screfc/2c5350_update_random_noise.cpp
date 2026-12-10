// Recovered from c_screfc.cpp: update_random_noise at 0x2c5350, 552 bytes.
// big10 clean C

#ifndef RECOVERED_UPDATE_RANDOM_NOISE_CPP
#define RECOVERED_UPDATE_RANDOM_NOISE_CPP

// classSCREFC::update_random_noise at 0x2c5350, 552 bytes.
// Unless the game or the effect is paused, reseeds the noise every <wait>
// frames, replays the random sequence from the seed and writes a grid of
// random UV offset pairs (spaced by the scale) into the marked packet slots.

typedef unsigned long u_long;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_RANDOM_NOISE : public SCREFC_HDR {
public:
    unsigned int wait;
    unsigned int reserve1;
    unsigned int reserve2;
    unsigned int blend;
    unsigned int modulate;
    unsigned int scale_x;
    unsigned int scale_y;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned int shuffle;
    int ___DATA_END___;
    unsigned int count;
    unsigned int seed;
};

extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ec270;

#define RAND_NEXT(s) ((((s) << 1) + ((s) >> 31) + 1) ^ 0x873ca9e5u)
#define RAND_STEP() (DAT_004ec270 = RAND_NEXT(DAT_004ec270))

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
};

class classSCREFC {
public:
    unsigned char pad0000[0x7840];
    SCREFC_MODULE *pModule;     // +0x7840

    void pkt_set(u_long data, u_long reg);
    void update_random_noise(SCREFC_RANDOM_NOISE *pWk);
};

inline void classSCREFC::pkt_set(u_long data, u_long reg)
{
    u_long *p = (u_long *)(pModule->pBase + pModule->mark[pModule->mark_pt++] * 16);
    p[0] = data;
    p[1] = reg;
}

void classSCREFC::update_random_noise(SCREFC_RANDOM_NOISE *pWk)
{
    unsigned int step_y;
    unsigned int step_x;
    unsigned int y;
    unsigned int x;
    int u;
    int v;

    if (DAT_004ea16c & 0x40000000) {
        return;
    }
    if (pWk->attr & 0x10) {
        return;
    }
    if (++pWk->count > pWk->wait) {
        pWk->count = 0;
        pWk->seed = RAND_STEP();
    }
    DAT_004ec270 = RAND_NEXT(pWk->seed);
    step_y = pWk->scale_x * 64 / 100;
    step_x = pWk->scale_y * 32 / 100;
    for (y = 0; y < 512; y += step_y) {
        for (x = 0; x < 224; x += step_x) {
            u = RAND_STEP() & 0x3f;
            v = RAND_STEP() & 0x1f;
            pkt_set((u_long)(u * 16 + 8) | (u_long)(v * 16 + 8) << 16, 3);
            pkt_set((u_long)((u + 64) * 16 + 9) | (u_long)((v + 32) * 16 + 9) << 16, 3);
        }
    }
}

#endif
