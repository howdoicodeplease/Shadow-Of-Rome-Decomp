// Recovered from em_human_func.cpp: Human_talk_main at 0x24fe10, 224 bytes.
// talk step switch

// Recovered from em_human_func.cpp: Human_talk_main at 0x24fe10, 224 bytes.
// Step 0 plays the talk motion (unless +0x710 bit 31) and shows message
// +0x758 from list 4 (or 1 when DAT_0055140f is clear); step 1 waits for the
// message to close, then returns to motion 0 and advances +0x16.

#ifndef RECOVERED_HUMAN_TALK_MAIN_CPP
#define RECOVERED_HUMAN_TALK_MAIN_CPP

class classEMNPC_EX {
public:
    char pad0[0x16];
    unsigned char m16;
    unsigned char m17;
    char pad18[0x710 - 0x18];
    unsigned int m710;
    char pad714[0x758 - 0x714];
    short m758;
};
class classMESSAGE {
public:
    void set(short, unsigned char, unsigned int);
};
extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern short DAT_004f5742;
extern "C" void Human_motion_set(classEMNPC_EX *, unsigned int, unsigned int, unsigned int);

void Human_talk_main(classEMNPC_EX *pEm)
{
    switch (pEm->m17) {
    case 0:
        if ((pEm->m710 & 0x80000000) == 0) {
            Human_motion_set(pEm, 24, 10, 64);
        }
        DAT_004f0830.set(pEm->m758, DAT_0055140f ? 4 : 1, 0);
        pEm->m17++;
    case 1:
        if (DAT_004f5742 == 0) {
            if ((pEm->m710 & 0x80000000) == 0) {
                Human_motion_set(pEm, 0, 10, 64);
            }
            pEm->m16++;
            pEm->m17 = 0;
        }
        break;
    }
}

#endif
