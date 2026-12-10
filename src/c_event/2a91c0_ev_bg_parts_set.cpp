// Recovered from c_event.cpp: ev_bg_parts_set at 0x2a91c0, 224 bytes.
// BG model array at 0x4c45b0, stride 0x2220

// Recovered from c_event.cpp: classEVENT::ev_bg_parts_set at 0x2a91c0, 224 bytes.

#ifndef RECOVERED_EV_BG_PARTS_SET_CPP
#define RECOVERED_EV_BG_PARTS_SET_CPP

class classMODEL_BASE {
public:
    void parts_disp_off(int);
    void parts_disp_auto(int);
};

struct BG_MODEL {
    char pad0[0x20];
    classMODEL_BASE model;
    char pad1[0x2220 - 0x21];
};

extern BG_MODEL DAT_004c45b0[];

class classEVENT {
public:
    int ev_bg_parts_set();
    char pad0[0x284];
    unsigned int m284;
    char pad1[0x2b0 - 0x288];
    unsigned char *mp2b0;
};

int classEVENT::ev_bg_parts_set()
{
    unsigned char id;
    unsigned char parts;
    mp2b0++;
    id = *mp2b0++;
    parts = *mp2b0++;
    if ((m284 & 0x802) == 0) {
        if (*mp2b0 == 0) {
            DAT_004c45b0[id].model.parts_disp_off(parts);
        } else {
            DAT_004c45b0[id].model.parts_disp_auto(parts);
        }
    }
    mp2b0++;
    return 1;
}

#endif
