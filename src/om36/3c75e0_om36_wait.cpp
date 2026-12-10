// Recovered from om36.cpp: om36_wait at 0x3c75e0, 848 bytes.

// Recovered from om36.cpp: om36_wait at 0x3c75e0, 848 bytes.
// Idle state of the four-part breakable object. Each part with life left
// takes a point of damage from a hit with attribute 0x4000. A part that
// breaks turns off its hit and lock-on, swaps its chain and model parts to
// the broken pieces and plays the break sound; a part that only takes a
// hit plays the hit sound and sparks. After a hit the part's hit stays off
// for 10 frames. Once every part is broken the object removes its shadow
// models, sets the 0x10 progress flag, plays the collapse sound and moves
// to the next state. It stays a lock-on target throughout.

#ifndef RECOVERED_OM36_WAIT_CPP
#define RECOVERED_OM36_WAIT_CPP

#include "include/vu0.h"

struct ADJ_SCR_PRIM_HANDLE;
class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
};

class classCHAIN {
public:
    void set_active(unsigned char, bool);
};

class classMODEL_BASE {
public:
    int get_parts_no(unsigned int);
    void parts_disp_off(int);
    void parts_disp_on(int);
};

struct HIT_WORK {
    unsigned char be_flag;          // +0x0
    unsigned char _pad_1[0x8f];
    sceVu0FVECTOR pos;              // +0x90
};

class classHIT {
public:
    unsigned long get_all_damage_attr(void);
    HIT_WORK *get_hit_work_adr(int);
};

struct LOCKON_WORK {
    unsigned char be_flag;          // +0x0
};

class classLOCKON {
public:
    LOCKON_WORK *get_hit_work_adr(int);
};

class classLOCKON_MAN;

struct OM36_FREE {
    unsigned char _pad_0[0x10];
    int mShadow;                    // +0x10
    unsigned char mLife[4];         // +0x14
    unsigned char mWait[4];         // +0x18
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x38];
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_51[0x3f];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x18c];
    classCHAIN *mpChain;            // +0x22c
    unsigned char _pad_230[0x200];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0xb];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_43d[0x32f];
    ADJ_SCR_PRIM_HANDLE *mpShadow;  // +0x76c
    unsigned char _pad_770[0x10];
    OM36_FREE mFree;                // +0x780
};

extern unsigned int DAT_00484dc0[4];
extern unsigned int DAT_00484dd0[4];
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern classLOCKON_MAN DAT_004e7080;
extern unsigned int DAT_00552238;

extern "C" int damage_check(classOM *, unsigned int, unsigned int);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
void *Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" int lockon_entry(classLOCKON_MAN *, classLOCKON *, unsigned char);

// Removes the shadow models once; the same pattern as in Om36_quit_prog.
static inline void om36_shadow_off(classOM *pOm)
{
    OM36_FREE *pOf = &pOm->mFree;
    if (pOf->mShadow && pOm->mpShadow) {
        DAT_004c8a60.remove_add_model(pOm->mpShadow);
        DAT_004c8ad0.remove_add_model((ADJ_SCR_PRIM_HANDLE *)((char *)pOm->mpShadow + 12));
        pOf->mShadow = 0;
    }
}

extern "C" void om36_wait(classOM * pOm)
{
    sceVu0FVECTOR pos;
    OM36_FREE * pOf = &pOm->mFree;
    unsigned long attr;
    float ratio;
    unsigned int i;
    int life = 0;

    for (i = 0; i < 4; i++) {
        if (pOf->mLife[i]) {
            attr = pOm->mHit.get_all_damage_attr();
            if (damage_check(pOm, i, 1) && (attr & 0x4000)) {
                pOf->mLife[i]--;
                pOf->mWait[i] = 10;
                if (pOf->mLife[i] == 0) {
                    pOm->mHit.get_hit_work_adr(i)->be_flag = 0;
                    pOm->mLockon.get_hit_work_adr(i)->be_flag = 0;
                    pOm->mpChain->set_active(i * 3, 0);
                    pOm->mpChain->set_active(i * 3 + 1, 1);
                    pOm->mpChain->set_active(i * 3 + 2, 1);
                    pOm->mModel.parts_disp_off(pOm->mModel.get_parts_no(DAT_00484dc0[i]));
                    pOm->mModel.parts_disp_on(pOm->mModel.get_parts_no(DAT_00484dd0[i]));
                    Vu0CopyVector(pos, pOm->mHit.get_hit_work_adr(i)->pos);
                    se_call(0x5360b00, pOm, pos, 0, 0, 0);
                } else {
                    Vu0CopyVectorMove(pos, pOm->mHit.get_hit_work_adr(i)->pos);
                    se_call(0x6360b00, pOm, pos, 0, 0, 0);
                    ratio = 1.0f / pos[3];
                    pos[0] *= ratio;
                    pos[1] *= ratio;
                    pos[2] *= ratio;
                    pos[3] = 1.0f;
                    Set_all_tbl_efc_pos(73, 0x800, pos);
                }
            }
            if (pOf->mWait[i]) {
                pOf->mWait[i]--;
                pOm->mHit.get_hit_work_adr(i)->be_flag = 0;
            } else {
                pOm->mHit.get_hit_work_adr(i)->be_flag = 1;
            }
        }
        life += pOf->mLife[i];
    }
    if (life == 0) {
        om36_shadow_off(pOm);
        DAT_00552238 |= 0x10;
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 1;
        pOm->mRno3 = 0;
        se_call(0x1360b00, pOm, pOm->mPos, 0, 0, 0);
    }
    lockon_entry(&DAT_004e7080, &pOm->mLockon, 0);
}

#endif
