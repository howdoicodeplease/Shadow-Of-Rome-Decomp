// Recovered from c_screfc.cpp: update_after_image at 0x2d8a10, 304 bytes.
// big10 clean C

// Recovered from c_screfc.cpp: classSCREFC::update_after_image at 0x2d8a10, 304 bytes.
// Writes the after-image alpha and texture registers into the next two
// marked packet slots, then steps the frame count (skipping 0 on wrap).

#ifndef RECOVERED_UPDATE_AFTER_IMAGE_CPP
#define RECOVERED_UPDATE_AFTER_IMAGE_CPP

typedef unsigned long u_long;

class SCREFC_HDR {
public:
    unsigned char id, displv, pri, active;
    unsigned short attr, data_size;
    unsigned int hashcode;
    void *pModule;
};

class SCREFC_AFTER_IMAGE : public SCREFC_HDR {
public:
    unsigned char alpha[16];
    unsigned char alpha_t[16];
    unsigned int alpha_num;
    unsigned char object_id[16];
    unsigned int p_rate;
    unsigned int c_rate;
    unsigned char bias;
    unsigned char power;
    unsigned char reserved[2];
    int ___DATA_END___;
    unsigned int count;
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
    void update_after_image(SCREFC_AFTER_IMAGE *pWk);
};

inline void classSCREFC::pkt_set(u_long data, u_long reg)
{
    u_long *p = (u_long *)(pModule->pBase + pModule->mark[pModule->mark_pt++] * 16);
    p[0] = data;
    p[1] = reg;
}

void classSCREFC::update_after_image(SCREFC_AFTER_IMAGE *pWk)
{
    m7845 = 1;
    if (pWk->count) {
        pkt_set(0x30000, 0x48);
    } else {
        pkt_set(0x10000, 0x48);
    }
    if (pWk->attr & 0x10) {
        pkt_set(790, 0);
    } else {
        pkt_set(854, 0);
    }
    pWk->count++;
    if (pWk->count == 0) {
        pWk->count = 2;
    }
}

#endif
