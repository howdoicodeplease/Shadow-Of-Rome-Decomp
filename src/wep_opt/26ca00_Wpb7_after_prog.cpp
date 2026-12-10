// Recovered from wep_opt.cpp: Wpb7_after_prog at 0x26ca00, 232 bytes.

#ifndef RECOVERED_WPB7_AFTER_PROG_CPP
#define RECOVERED_WPB7_AFTER_PROG_CPP

// Sibling clone of Wp0f_after_prog (0x270490) onto Wpb7_after_prog (0x26ca00) by tools/siblings.py.
// Calls, globals and immediates were mapped from the aligned retail code;
// check the substitutions (README.md) before trusting names.

// Wpb7_after_prog at 0x26ca00, 232 bytes: wall hit (wall_adj) or line cross
// (classADJ_SCR_LINE::cross_check) plays a hit sound for weapon kind 11.

extern "C" int wall_adj(void *, float *, int);
extern "C" int cross_check__17classADJ_SCR_LINEFUiPfPf(void *, unsigned int, float *, float *);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);

class classWEAPON {
public:
    unsigned char pad0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char pad3[0x90 - 0x3];
    float mPos[4];                  // +0x90
    unsigned char pad1[0x397 - 0xa0];
    signed char m397;               // +0x397
    unsigned char pad398;
    signed char m399;               // +0x399
    unsigned char pad2[0x3f0 - 0x39a];
    float m3f0[4];                  // +0x3f0
    unsigned char pad4[0x4bc - 0x400];
    int m4bc;                       // +0x4bc
    unsigned char pad5[0x4e1 - 0x4c0];
    unsigned char m4e1;             // +0x4e1
};

void Wpb7_after_prog(classWEAPON* w)
{
    float v2[4];
    float v1[4];

    if (w->m397 != 11) {
        return;
    }
    if (*(int *)0x4ea170 & 0x00400000) {
        return;
    }
    if (w->m399 != 6) {
        return;
    }
    int r = wall_adj(w->m3f0, v1, 4);
    w->m4bc = r;
    if (r != 0) {
        w->m4e1 = 0;
        se_call_setid_com(0x12000600, (unsigned int)w, w->mGroup, w->mId, w->mPos, 0, 0, 0);
    } else if (cross_check__17classADJ_SCR_LINEFUiPfPf(w->m3f0, 14, v2, v1) != 0) {
        w->m4e1 = 0;
        se_call_setid_com(0x13000600, (unsigned int)w, w->mGroup, w->mId, w->mPos, 0, 0, 0);
    }
}

#endif
