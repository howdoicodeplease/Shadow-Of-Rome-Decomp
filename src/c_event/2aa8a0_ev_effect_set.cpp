// Recovered from c_event.cpp: ev_effect_set at 0x2aa8a0, 292 bytes.
// group1 clean C

#ifndef RECOVERED_EV_EFFECT_SET_CPP
#define RECOVERED_EV_EFFECT_SET_CPP

// Recovered from c_event.cpp: classEVENT::ev_effect_set at 0x2aa8a0, 292 bytes.
// Event command: effect <no> <keep> <on>. Starts, pauses or ends one of
// the event's common effects.

class classOBJ_MODEL;

class classEFC_SYS_COMMON {
public:
    void entry_change(unsigned int, int, unsigned char);
    void quit(unsigned int, int);
    void overlay_single_set(unsigned int, unsigned char, unsigned char, classOBJ_MODEL *, float *, unsigned char, unsigned char);
};

extern classEFC_SYS_COMMON DAT_004e7490;

class classEVENT {
public:
    char pad0[0x2b0];
    unsigned char *mp2b0;           // +0x2b0
    int ev_effect_set();
};

int classEVENT::ev_effect_set()
{
    unsigned char no;
    int keep;
    int on;

    mp2b0 = mp2b0 + 1;
    no = *mp2b0++;
    keep = *mp2b0++;
    on = *mp2b0++;
    if (keep != 0) {
        if (on != 0) {
            DAT_004e7490.entry_change(2, no, 1);
        } else {
            DAT_004e7490.entry_change(2, no, 0);
        }
    } else if (on != 0) {
        DAT_004e7490.overlay_single_set(2, no, 1, 0, 0, 0, 0);
        DAT_004e7490.entry_change(2, no, 0);
    } else {
        DAT_004e7490.entry_change(2, no, 0);
        DAT_004e7490.quit(2, no);
    }
    return 1;
}

#endif
