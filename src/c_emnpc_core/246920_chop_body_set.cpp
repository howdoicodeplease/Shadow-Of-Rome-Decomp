// Recovered from c_emnpc_core.cpp: chop_body_set at 0x246920, 876 bytes.
// chop_body_set

#ifndef RECOVERED_CHOP_BODY_SET_CPP
#define RECOVERED_CHOP_BODY_SET_CPP

#include "include/vu0.h"

class classWORK_MAN;
class classSAVEDATA;

#define B(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define UH(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))

class classEMNPC_CORE {
public:
    void * chop_body_set(int type);
};

extern classWORK_MAN DAT_004e69e0;
extern classSAVEDATA DAT_00551c00;
extern unsigned char DAT_00551410;
extern unsigned char DAT_00551403;

extern "C" void * chop_body_set_jpn(classEMNPC_CORE *, int);
extern "C" classEMNPC_CORE * malloc(classWORK_MAN *, int, int, int, int);
extern "C" void se_call(unsigned int, classEMNPC_CORE *, float *, unsigned int, signed char, unsigned char);
extern "C" void weapon_equip_send(classEMNPC_CORE *, classEMNPC_CORE *, int);
extern "C" int gain_career(classSAVEDATA *, int, int);
extern "C" int Dir_base_get(void *, int);
extern "C" void weapon_blow_set(classEMNPC_CORE *, int, int);
extern "C" void chop_parts_disp_off2(classEMNPC_CORE *);

void * classEMNPC_CORE::chop_body_set(int type)
{
    classEMNPC_CORE * pEm;
    int mask;

    if (DAT_00551410) {
        return chop_body_set_jpn(this, type);
    }
    if (DAT_00551403 & 2) {
        return 0;
    }
    pEm = malloc(&DAT_004e69e0, 2, 240, 0, 0);
    if (!pEm) {
        return 0;
    }
    sceVu0CopyVector((float *)((char *)pEm + 0x390), (float *)((char *)this + 0x90));
    H(pEm, 0x3a0) = H(this, 0xb0);
    H(pEm, 0x3a2) = H(this, 0xb2);
    H(pEm, 0x3a4) = H(this, 0xb4);
    B(pEm, 0x18) = B(this, 1);
    B(pEm, 0x19) = B(this, 2);
    B(pEm, 0x1a) = B(this, 3);
    B(pEm, 0x1b) = B(this, 4);
    B(pEm, 0x10) = type;
    B(pEm, 0x450) = B(this, 0x450);
    B(pEm, 0x451) = B(this, 0x451);
    W(pEm, 0x760) = W(this, 0x760);
    SB(pEm, 0x7d5) = SB(this, 0x7d5);
    UH(pEm, 0x468) = UH(this, 0x468);
    B(pEm, 0x46e) = B(this, 0x46e);
    SB(pEm, 0x781) = SB(this, 0x781);
    B(pEm, 0x6f8) = 1;
    B(pEm, 0x11) = 0;
    se_call(0x05390600, pEm, (float *)((char *)pEm + 0x90), 0, 0, 0);
    switch (type) {
    case 0:
        weapon_equip_send(this, pEm, 10);
        mask = 4;
        if (W(this, 0x47c)) {
            gain_career(&DAT_00551c00, 100, 1);
        }
        break;
    case 1:
        if (W(this, 0x524)) {
            weapon_blow_set(this, 2, Dir_base_get(*(void **)((char *)this + 0xe0), UH(this, 0x468)) ^ 1);
        }
        if (W(this, 0x520) && (*(unsigned long *)(*(char **)((char *)this + 0x520) + 0x4e8) & 0x200000000000UL)) {
            weapon_blow_set(this, 1, Dir_base_get(*(void **)((char *)this + 0xe0), UH(this, 0x468)) ^ 1);
        }
        weapon_equip_send(this, pEm, 0);
        mask = 1;
        if (W(this, 0x47c)) {
            gain_career(&DAT_00551c00, 101, 1);
        }
        break;
    case 2:
        if (W(this, 0x528)) {
            weapon_blow_set(this, 3, Dir_base_get(*(void **)((char *)this + 0xe0), UH(this, 0x468)) ^ 1);
        }
        weapon_equip_send(this, pEm, 1);
        mask = 2;
        if (W(this, 0x47c)) {
            gain_career(&DAT_00551c00, 101, 1);
        }
        break;
    case 3:
        weapon_equip_send(this, pEm, 10);
        weapon_equip_send(this, pEm, 0);
        weapon_equip_send(this, pEm, 1);
        weapon_equip_send(this, pEm, 6);
        weapon_equip_send(this, pEm, 7);
        mask = 15;
        if (W(this, 0x47c)) {
            gain_career(&DAT_00551c00, 102, 1);
        }
        break;
    }
    W(pEm, 0x6e8) = W(this, 0x6e8) & mask;
    W(this, 0x6ec) = W(this, 0x6e8);
    W(this, 0x6e8) &= ~mask;
    chop_parts_disp_off2(this);
    return pEm;
}

#endif
