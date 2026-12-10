// Recovered from c_weapon.cpp: weapon_move_hold at 0x1a4210, 288 bytes.

// weapon_move_hold at 0x1a4210, 288 bytes.

#ifndef RECOVERED_WEAPON_MOVE_HOLD_CPP
#define RECOVERED_WEAPON_MOVE_HOLD_CPP

#include "include/vu0.h"

class classOBJ_MODEL;
class classMODEL_BASE;

class classWEAPON {
public:
    void weapon_move_hold();
};

extern "C" int hold_pos_set(classWEAPON *, int);
extern "C" void release_set(classWEAPON *, classOBJ_MODEL *, unsigned char);
extern "C" void jnt_parent_reset_all(classMODEL_BASE *);
extern "C" void weapon_move_put(classWEAPON *);

void classWEAPON::weapon_move_hold()
{
    if (*(unsigned char *)((char *)this + 0x15) == 0) {
        if (hold_pos_set(this, 3) == 0) {
            *(unsigned short *)((char *)this + 6) &= 0xfffd;

            if (*(unsigned int *)((char *)this + 0x384) != 0) {
                if (*(unsigned int *)((char *)this + 0x384) != (unsigned int)this) {
                    release_set(this,
                                *(classOBJ_MODEL **)((char *)this + 0x384), 0);
                }
                *(unsigned char *)((char *)this + 0x4f9) = 0;
                *(unsigned int *)((char *)this + 0x384) = 0;
            }

            jnt_parent_reset_all((classMODEL_BASE *)((char *)this + 0x50));
            *(unsigned int *)((char *)this + 0x14) = 2;
            *(unsigned long long *)((char *)this + 0x30) |= 4ULL << 32;
            return;
        }

        *(unsigned char *)((char *)this + 0x4f9) = 0;
        *(unsigned char *)((char *)this + 0x15) += 1;
        goto update_pos;
    }

    unsigned int * obj = *(unsigned int **)((char *)this + 0x384);
    if ((*(unsigned char *)obj & 8) ||
        (*(unsigned long long *)((char *)obj + 0x30) & (8ULL << 32))) {
        if (*(signed char *)((char *)this + 0x397) != 4) {
            *(unsigned char *)((char *)this + 0x397) = 4;
            *(unsigned char *)((char *)this + 0x15) = 0;
        }
        weapon_move_put(this);
        return;
    }

update_pos:
    sceVu0CopyVector((float *)((char *)this + 0x90),
                     (const float *)(*(unsigned int *)((char *)this + 0xe0) + 0xf0));
    *(unsigned long long *)((char *)this + 0x20) |= 1ULL;
}

#endif
