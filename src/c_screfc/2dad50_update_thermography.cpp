// Recovered from c_screfc.cpp: update_thermography at 0x2dad50, 352 bytes.
// big10 clean C

#ifndef RECOVERED_UPDATE_THERMOGRAPHY_CPP
#define RECOVERED_UPDATE_THERMOGRAPHY_CPP

// classSCREFC::update_thermography at 0x2dad50, 352 bytes.
// Unless the effect is paused, writes 16 pairs of random UV offsets (the
// thermography noise) into the next marked packet slots.

typedef unsigned long u_long;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_THERMOGRAPHY : public SCREFC_HDR {
public:
    float start_z;
    float end_z;
    unsigned char depth[16];
    unsigned char depth_t[16];
    unsigned int depth_num;
    unsigned int color[16];
    unsigned char color_t[16];
    unsigned int color_num;
    unsigned int feedback;
    unsigned char color_id[16];
    unsigned char alpha_id[16];
    unsigned int noise;
    int ___DATA_END___;
};

extern unsigned int DAT_004ec270;

#define RAND_STEP()     (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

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
    void update_thermography(SCREFC_THERMOGRAPHY *pWk);
};

inline void classSCREFC::pkt_set(u_long data, u_long reg)
{
    u_long *p = (u_long *)(pModule->pBase + pModule->mark[pModule->mark_pt++] * 16);
    p[0] = data;
    p[1] = reg;
}

void classSCREFC::update_thermography(SCREFC_THERMOGRAPHY *pWk)
{
    unsigned int y;
    unsigned int x;
    int u;
    int v;

    if (pWk->attr & 0x10) {
        return;
    }
    for (y = 0; y < 256; y += 64) {
        for (x = 0; x < 112; x += 32) {
            u = RAND_STEP() & 0x3f;
            v = RAND_STEP() & 0x1f;
            pkt_set((u_long)(u * 16 + 8) | (u_long)(v * 16 + 8) << 16, 3);
            pkt_set((u_long)((u + 64) * 16 + 9) | (u_long)((v + 32) * 16 + 9) << 16, 3);
        }
    }
}

#endif
