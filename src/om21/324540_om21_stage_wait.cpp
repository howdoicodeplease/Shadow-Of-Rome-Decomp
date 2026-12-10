// Recovered from om21.cpp: om21_stage_wait at 0x324540, 396 bytes.
// om21_stage_wait: m382 -= (short)damage, flag bit set as inline bset(unsigned short) with (unsigned int)n >> 5

// om21_stage_wait at 0x324540, 396 bytes.

#ifndef RECOVERED_OM21_STAGE_WAIT_CPP
#define RECOVERED_OM21_STAGE_WAIT_CPP

#include "include/vu0.h"

class classHIT;
class classMODEL;
class classEFFECT;
struct HIT_WORK;
struct OM21_FREE;

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char m14;     // +0x14
    unsigned char m15;     // +0x15
    unsigned char m16;     // +0x16
    unsigned char m17;     // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    float m90[4];          // +0x90
    unsigned char _pad_a0[0x4cd - 0xa0];
    unsigned char m4cd;    // +0x4cd
    unsigned char _pad_4ce[0x6b0 - 0x4ce];
    unsigned short m6b0;   // +0x6b0
};

extern unsigned int DAT_00552264[] __attribute__((section(".data")));

extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" HIT_WORK * get_hit_work_adr(classHIT *, int);
extern "C" classEFFECT * Set_all_tbl_efc_pos(unsigned short, unsigned int,
                                             float *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int,
                        signed char, unsigned char);
extern "C" void parts_disp_change(classMODEL *, int, int);

static inline void bset(unsigned short n) { DAT_00552264[(unsigned int)n >> 5] |= 1 << (n & 0x1f); }
void om21_stage_wait(classOM * pOm)
{
    sceVu0FVECTOR pos;
    HIT_WORK * pHit;
    classMODEL * pMod = (classMODEL *)((char *)pOm + 0x50);
    int damage;

    damage = damage_check(pOm, 0, 1);
    if (damage == 0) {
        return;
    }

    *(short *)((char *)pOm + 0x382) -= (short)damage;
    *(unsigned char *)((char *)pOm + 0x4cd) = 10;

    pHit = get_hit_work_adr((classHIT *)((char *)pOm + 0x430), 0);

    sceVu0CopyVector(pos, (float *)((char *)pHit + 0x90));
    *(float *)0x700002e0 = 1.0f / pos[3];
    pos[0] = pos[0] * *(float *)0x700002e0;
    pos[1] = pos[1] * *(float *)0x700002e0;
    pos[2] = pos[2] * *(float *)0x700002e0;
    pos[3] = 1.0f;

    Set_all_tbl_efc_pos(46, 2048, pos);
    se_call(0x1210b00, (unsigned int)pOm,
            (float *)((char *)pOm + 0x90), 0, 0, 0);

    if (*(short *)((char *)pOm + 0x382) <= 0) {
        if (*(unsigned short *)((char *)pOm + 0x6b0) != 0) {
            bset(*(unsigned short *)((char *)pOm + 0x6b0));
        }

        Set_all_tbl_efc_pos(42, 2048, pos);
        parts_disp_change(pMod, 1, 21);
        *(unsigned char *)((char *)pOm + 0x14) = 1;
        *(unsigned char *)((char *)pOm + 0x15) = 1;
        *(unsigned char *)((char *)pOm + 0x16) = 2;
        *(unsigned char *)((char *)pOm + 0x17) = 0;
    }
}

#endif
