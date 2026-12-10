// Recovered from c_om.cpp: core_move at 0x1989e0, 652 bytes.
// object model per-frame update

#ifndef RECOVERED_CORE_MOVE_CPP
#define RECOVERED_CORE_MOVE_CPP

// Recovered from c_om.cpp: classOM::core_move at 0x1989e0, 652 bytes.
// Per-frame update of an object model: shifts the condition words, saves the
// old position, prepares hit, object and screen adjust, runs the muteki
// timer, then (unless the game is paused, or the object runs while paused)
// the object program and the object adjust. It follows its parent joint,
// swaps the model work buffers, and when visible updates the matrices, runs
// the after program, chain, physics and drawing, and records itself in the
// shadow list. Finally it enters its hit unless muteki.

#ifndef RECOVERED_C_OM_CORE_MOVE_CPP
#define RECOVERED_C_OM_CORE_MOVE_CPP

#include "include/vu0.h"

class classOM;
class classHIT;
class classHIT_MAN;
class classADJ_OBJ;
class classADJ_SCR;
class classCHAIN;
class classPHYSICS;
class classMODEL_BASE;

struct OM_SHADOW_ENTRY {
    int type;
    classOM *pWork;
};

extern int DAT_004ea170;
extern OM_SHADOW_ENTRY DAT_00568960[];
extern int DAT_00568d64;
extern classHIT_MAN DAT_004b1c08 __attribute__((section(".sdata")));

extern "C" void prepare(classHIT *);
extern "C" void FUN_00171ce0(classADJ_OBJ *);
extern "C" void FUN_00158510(classADJ_SCR *);
extern "C" void muteki_ctrl(classOM *);
extern "C" int Obj_adjust(classADJ_OBJ *, unsigned int);
extern "C" void jnt_parent_set_dir(classMODEL_BASE *, unsigned char, classMODEL_BASE *, signed char, float, float, float, short, short, short);
extern "C" void swap_wb(classMODEL_BASE *);
extern "C" void update_matrix(classMODEL_BASE *, unsigned int);
extern "C" void move(classCHAIN *, classMODEL_BASE *, unsigned char, classMODEL_BASE *);
extern "C" void FUN_0032c710(classPHYSICS *, int);
extern "C" void draw(classPHYSICS *);
extern "C" void draw_entry(classMODEL_BASE *, void *);
extern "C" int hit_entry(classHIT_MAN *, classHIT *);

class classOM {
public:
    unsigned char mBe_flag;         // +0x00
    unsigned char _pad_1[5];
    unsigned short mWork_status;    // +0x06
    unsigned char _pad_8[0x20 - 0x8];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition_old;   // +0x28
    unsigned long mCondition2;      // +0x30
    unsigned long mCondition2_old;  // +0x38
    unsigned char _pad_40[0x50 - 0x40];
    unsigned int mModel;            // +0x50 (classMODEL_BASE, first word is its flag)
    unsigned char _pad_54[0x90 - 0x54];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mPos_old;         // +0xa0
    unsigned char _pad_b0[0xe0 - 0xb0];
    void *mpShadow;                 // +0xe0
    unsigned char _pad_e4[0x1b4 - 0xe4];
    void *mpMotion;                 // +0x1b4
    unsigned char _pad_1b8[0x22c - 0x1b8];
    classCHAIN *mpChain;            // +0x22c
    unsigned char _pad_230[0x234 - 0x230];
    classPHYSICS *mpPhysics;        // +0x234
    unsigned char _pad_238[0x280 - 0x238];
    unsigned char mAdj_obj[0x3b0 - 0x280];   // +0x280
    unsigned char mAdj_scr[0x430 - 0x3b0];   // +0x3b0
    unsigned char mHit[0x4cd - 0x430];       // +0x430
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x690 - 0x4ce];
    classOM *mpParent;              // +0x690
    signed char mParent_jnt_no;     // +0x694
    unsigned char _pad_695[3];
    float mJnt_ofs_x;               // +0x698
    float mJnt_ofs_y;               // +0x69c
    float mJnt_ofs_z;               // +0x6a0
    short mJnt_rot_x;               // +0x6a4
    short mJnt_rot_y;               // +0x6a6
    short mJnt_rot_z;               // +0x6a8
    unsigned char _pad_6aa[0x760 - 0x6aa];
    void (*mpProg_adr)(classOM *);       // +0x760
    void (*mpAfter_prog_adr)(classOM *); // +0x764
    void core_move(void);
};

#define MODEL(p) ((classMODEL_BASE *)&(p)->mModel)

void classOM::core_move(void)
{
    unsigned int hit_entry_flag = 0;
    classMODEL_BASE *pMod;

    mCondition_old = mCondition;
    mCondition = 0;
    mCondition2_old = mCondition2;
    mCondition2 = 0;
    sceVu0CopyVector(mPos_old, mPos);
    prepare((classHIT *)mHit);
    FUN_00171ce0((classADJ_OBJ *)mAdj_obj);
    FUN_00158510((classADJ_SCR *)mAdj_scr);
    muteki_ctrl(this);
    if (!(DAT_004ea170 & 0x1000000)) {
        if (!(DAT_004ea170 & 0x1000000) || (mWork_status & 0x100)) {
            if (mBe_flag & 1) {
                if (mpProg_adr) {
                    mpProg_adr(this);
                }
            }
            Obj_adjust((classADJ_OBJ *)mAdj_obj, 0);
            hit_entry_flag = 1;
        }
    }
    if (mpParent) {
        jnt_parent_set_dir(MODEL(this), 0, MODEL(mpParent), mParent_jnt_no,
                           mJnt_ofs_x, mJnt_ofs_y, mJnt_ofs_z,
                           mJnt_rot_x, mJnt_rot_y, mJnt_rot_z);
    }
    pMod = MODEL(this);
    if (pMod) {
        swap_wb(pMod);
    }
    if (mWork_status & 2) {
        update_matrix(MODEL(this), 0);
        if (mpAfter_prog_adr) {
            mpAfter_prog_adr(this);
        }
        if (mpChain && mpMotion && !(mModel & 0x40)) {
            if (!(DAT_004ea170 & 0x1000000)) {
                move(mpChain, MODEL(this), !(mBe_flag & 1), 0);
            } else {
                move(mpChain, MODEL(this), 1, 0);
            }
        }
        if (mpPhysics) {
            FUN_0032c710(mpPhysics, 0);
        }
        if (mpPhysics) {
            draw(mpPhysics);
        }
        draw_entry(MODEL(this), 0);
        if (DAT_00568d64 < 128 && mpShadow) {
            DAT_00568960[DAT_00568d64].pWork = this;
            DAT_00568960[DAT_00568d64].type = 3;
            DAT_00568d64++;
        }
    }
    if (!mMuteki_flag && hit_entry_flag) {
        hit_entry(&DAT_004b1c08, (classHIT *)mHit);
    }
}

#endif

#endif
