// Recovered from c_screfc.cpp: update_cross_fade at 0x2bded0, 520 bytes.
// big10 clean C

#ifndef RECOVERED_UPDATE_CROSS_FADE_CPP
#define RECOVERED_UPDATE_CROSS_FADE_CPP

// classSCREFC::update_cross_fade at 0x2bded0, 520 bytes.
// Cross fade: a new request starts at full strength; each unpaused frame
// the rate falls by 1/frame. At 0 the effect hides itself; otherwise it
// writes the blend (alpha times the rate, or plain when no capture is
// ready) into the marked packet slot.

typedef unsigned long u_long;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_CROSS_FADE : public SCREFC_HDR {
public:
    unsigned int frame;             // +0x10
    unsigned int color;             // +0x14
    int ___DATA_END___;             // +0x18
    unsigned int start;             // +0x1c
    float rate;                     // +0x20
};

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
    unsigned char za_cache;     // +0x7844
    unsigned char m7845;        // +0x7845

    void pkt_set(u_long data, u_long reg);
    void update_cross_fade(SCREFC_CROSS_FADE *pWk);
};

inline void classSCREFC::pkt_set(u_long data, u_long reg)
{
    u_long *p = (u_long *)(pModule->pBase + pModule->mark[pModule->mark_pt++] * 16);
    p[0] = data;
    p[1] = reg;
}

void classSCREFC::update_cross_fade(SCREFC_CROSS_FADE *pWk)
{
    if (pWk->start) {
        pWk->start = 0;
        pWk->attr |= 0x4800;
        pWk->rate = 1.0f;
        return;
    }
    if (pWk->attr & 0x4000) {
        pWk->attr &= ~0x4000;
    }
    if (!(pWk->attr & 0x10)) {
        pWk->rate -= 1.0f / (float)pWk->frame;
    }
    if (pWk->rate < 0.0f) {
        pWk->rate = 0.0f;
    }
    if (pWk->rate == 0.0f) {
        pWk->attr |= 0x800;
        m7845 = 0;
        return;
    }
    pWk->attr &= ~0x800;
    if (m7845) {
        pkt_set((u_long)(unsigned int)(pWk->rate * (float)(pWk->color >> 24)) << 32 | 100, 67);
    } else {
        pkt_set(100, 67);
    }
}

#endif
