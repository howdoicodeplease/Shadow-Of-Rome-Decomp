// Recovered from em42.cpp: em42_last_func at 0x38d670, 724 bytes.
// em42_last_func

#ifndef RECOVERED_EM42_LAST_FUNC_CPP
#define RECOVERED_EM42_LAST_FUNC_CPP

#include "include/vu0.h"

class classEFFECT;
class classMOTION_SPLINE;
class classSCREEN_EFFECT;
class classWORK_MAN;
struct VIB_WORK;

class classPLAYER {
public:
    unsigned char _pad_0[0x6c2];
    unsigned char m6c2;
};

struct EM42_SHARE {
    unsigned char _pad_0[9];
    unsigned char m9;
    unsigned char _pad_a[6];
    float m10;
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0xe0];
    unsigned char *me0;
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion_spline;
    unsigned char _pad_220[0x73b - 0x220];
    unsigned char mEmnpc_rno3;
};

extern EM42_SHARE * DAT_004b1f0c __attribute__((section(".sdata")));
extern VIB_WORK DAT_004b1ba4 __attribute__((section(".sdata")));
extern classWORK_MAN DAT_004e69e0;
extern classSCREEN_EFFECT DAT_004e6980;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" signed char set_common_vib(VIB_WORK *, unsigned char, int, signed char);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);

static inline void em42_vib(classEMNPC_CORE *pEm, classPLAYER *pPl)
{
    signed char vib;
    int n;

    if (DAT_004b1f0c->m9 == 36 && pEm->mEmnpc_rno3 == 2) {
        n = (int)(DAT_004b1f0c->m10 / 200.0f);
        if (n > 4) n = 4;
        vib = (unsigned char)n;
        if (vib >= 0) set_common_vib(&DAT_004b1ba4, pPl->m6c2, 5, 1);
    }
}

void em42_last_func(classEMNPC_CORE * pEm)
{
    classPLAYER * pPl;
    sceVu0FVECTOR pos;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (seq_get(pEm->mpMotion_spline, 0) & 0x100) {
        sceVu0CopyVector(pos, (float *)(pEm->me0 + 0x5b0));
        pos[1] += -90.0f;
        quake_on(&DAT_004e6980, 0, 0, 768, 20);
        em42_vib(pEm, pPl);
        Set_tbl_efc_pos(50, 1, 0x8000, pos);
    }
    if (seq_get(pEm->mpMotion_spline, 0) & 0x200) {
        sceVu0CopyVector(pos, (float *)(pEm->me0 + 0x570));
        pos[1] += -90.0f;
        quake_on(&DAT_004e6980, 0, 0, 768, 20);
        em42_vib(pEm, pPl);
        Set_tbl_efc_pos(50, 1, 0x8000, pos);
    }
    if (seq_get(pEm->mpMotion_spline, 0) & 0x400) {
        sceVu0CopyVector(pos, (float *)(pEm->me0 + 0x1b0));
        pos[1] += -50.0f;
        Set_tbl_efc_pos(50, 1, 0x8000, pos);
    }
    if (seq_get(pEm->mpMotion_spline, 0) & 0x800) {
        sceVu0CopyVector(pos, (float *)(pEm->me0 + 0xf0));
        pos[1] += -50.0f;
        Set_tbl_efc_pos(50, 1, 0x8000, pos);
    }
}

#endif
