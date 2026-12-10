// Recovered from c_player.cpp: classPLAYER::player_after_main at 0x14cea0, 820 bytes.
// End-of-frame work for the player. It swaps the model's work buffers and
// updates which body parts are drawn. For a live player it updates the
// matrices, moves the chain and draws the model, and joins the 128-entry
// draw list. Unless the game is paused it rebuilds the player's hit:
// guard attributes and material (with bit 56 set while the motion has the
// 0x80000 flag), or no hit while invincible. Then it adds the hit, and the
// lock-on target while alive. Last it adds the distance moved this frame to
// the run/ride career counters.

#ifndef RECOVERED_PLAYER_AFTER_MAIN_CPP
#define RECOVERED_PLAYER_AFTER_MAIN_CPP

#include "include/vu0.h"

extern "C" float sqrtf(float);
inline int Fsqrti(float x) { int r; asm volatile("sqrt.s %1,%1
	cvt.w.s %0,%1" : "=f"(r) : "f"(x)); return r; }


class classCHAIN;
class classCHARACTER;
class classHIT_MAN;
class classLOCKON;
class classLOCKON_MAN;
class classMOTION_SPLINE;
class classSAVEDATA;

class classMODEL_BASE {
public:
    void swap_wb(void);
};

class classHIT;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x6f];
    unsigned long mAttr;            // +0x70
    unsigned char _pad_78[0x38];
    unsigned long mMaterial;        // +0xb0
};

class classHIT {
public:
    void all_param_clear(void);
    HIT_WORK *get_hit_work_adr(int);
};

class classWORK_HEAD {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char _pad_1[1];
    unsigned char mId;              // +0x2
    unsigned char _pad_3[3];
    unsigned short mWork_status;    // +0x6
    unsigned char _pad_8[0x18];
    union { unsigned long mCondition; long mCondition_s; };       // +0x20
    unsigned char _pad_28[0x28];
};

class classPLAYER : public classWORK_HEAD {
public:
    classMODEL_BASE mModel;         // +0x50
    unsigned char _pad_51[0x3f];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mPos_old;         // +0xa0
    unsigned char _pad_b0[0x30];
    void *mpJnt;                    // +0xe0
    unsigned char _pad_e4[312];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[12];
    classCHAIN *mpChain;            // +0x22c
    unsigned char _pad_230[338];
    short mLife;                    // +0x382
    unsigned char _pad_384[0xac];
    unsigned char mHit[0xc];        // +0x430
    unsigned char mLockon[0x91];    // +0x43c
    signed char mMuteki_flag;       // +0x4cd
    unsigned long cond(unsigned long m) { return mCondition & m; }
    int move_dist_get(void) {
        float dx = mPos_old[0] - mPos[0];
        float dy = mPos_old[1] - mPos[1];
        float dz = mPos_old[2] - mPos[2];
        dx = dx * dx;
        dy = dy * dy;
        return Fsqrti(dx + dy + dz * dz);
    }
    void player_after_main(void);
};

struct PL_DRAW_LIST {
    int m0;
    int pPl;
};

struct PL_DRAW_MAN {
    PL_DRAW_LIST mList[128];
    int mPad;
    int mNum;
};
extern PL_DRAW_MAN DAT_00568960;
extern classLOCKON_MAN DAT_004e7080;
extern classSAVEDATA DAT_00551c00;
extern unsigned int DAT_004ea170;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

extern "C" void Pl_parts_disp_control(classPLAYER *);
extern "C" void com_update_matrix(classPLAYER *);
extern "C" void move(classCHAIN *, classMODEL_BASE *, bool, classMODEL_BASE *);
extern "C" void draw_entry(classMODEL_BASE *, void *);
extern "C" unsigned long guard_attr_get(classPLAYER *);
extern "C" unsigned int seq_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned long guard_material_get(classPLAYER *, int);
extern "C" void com_damage_buttobi_hit_param_set(classPLAYER *);
extern "C" int hit_entry(classHIT_MAN *, classHIT *);
extern "C" int lockon_entry(classLOCKON_MAN *, void *, unsigned char);
extern "C" int gain_career(classSAVEDATA *, int, int);

void classPLAYER::player_after_main(void)
{
    int dist;
    signed long hit_attr;

    classMODEL_BASE *pMdl = &mModel;
    if (pMdl) pMdl->swap_wb();
    Pl_parts_disp_control(this);
    if (mWork_status & 2) {
        com_update_matrix(this);
        if (mpChain) {
            move(mpChain, &mModel, !(mBe_flag & 1) | (DAT_004ea170 & 0x80000000), 0);
        }
        draw_entry(&mModel, 0);
        if (DAT_00568960.mNum < 128 && mpJnt) {
            DAT_00568960.mList[DAT_00568960.mNum].pPl = (int)this;
            DAT_00568960.mList[DAT_00568960.mNum].m0 = 0;
            DAT_00568960.mNum++;
        }
    }
    if (!(DAT_004ea170 & 0x80000000)) {
        ((classHIT *)mHit)->all_param_clear();
        ((classHIT *)mHit)->get_hit_work_adr(0)->mAttr = 0;
        if (mMuteki_flag == 0) {
            hit_attr = guard_attr_get(this) | 0x0c00000000000000;
            if (seq_get(mpMotion, 0) & 0x80000) {
                hit_attr |= 0x0100000000000000;
                ((classHIT *)mHit)->get_hit_work_adr(0)->mAttr = hit_attr;
            } else {
                ((classHIT *)mHit)->get_hit_work_adr(0)->mAttr = hit_attr;
            }
            hit_attr = guard_material_get(this, -1);
            ((classHIT *)mHit)->get_hit_work_adr(0)->mMaterial = hit_attr;
            ((classHIT *)mHit)->get_hit_work_adr(0)->mFlag = 1;
        } else {
            ((classHIT *)mHit)->get_hit_work_adr(0)->mFlag = 0;
        }
        com_damage_buttobi_hit_param_set(this);
        hit_entry(&DAT_004b1c08, (classHIT *)mHit);
        if (mLife >= 0) {
            lockon_entry(&DAT_004e7080, mLockon, 0);
        }
    }
    if (mId != 3) {
        dist = move_dist_get();
        if (cond(0x80) && cond(6)) {
            gain_career(&DAT_00551c00, 39, dist);
            gain_career(&DAT_00551c00, 137, dist);
        } else if (mCondition_s & 0x18) {
            gain_career(&DAT_00551c00, 39, dist);
            gain_career(&DAT_00551c00, 135, dist);
        } else if (mCondition_s & 6) {
            gain_career(&DAT_00551c00, 39, dist);
            gain_career(&DAT_00551c00, 136, dist);
        }
    }
}

#endif
