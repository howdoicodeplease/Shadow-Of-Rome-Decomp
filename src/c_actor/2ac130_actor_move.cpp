// Recovered from c_actor.cpp: actor_move at 0x2ac130, 1548 bytes.

// actor_move at 0x2ac130, 1548 bytes.

#ifndef RECOVERED_ACTOR_MOVE_CPP
#define RECOVERED_ACTOR_MOVE_CPP

#include "include/vu0.h"

class classCHAIN;
class classCHARACTER;
class classMODEL;
class classMODEL_BASE;
class classWEAPON;

class classMIMESEQ {
public:
    unsigned char _pad_0[0x18];
    unsigned int mFrame;            // +0x18
};

class classMOTION_SPLINE {
public:
    virtual void move();
    virtual int end_check(int no);
    virtual void set(unsigned int no, unsigned int blend);
    virtual void v20();
    virtual void pos_set(float *pos);
    virtual void after();
};

class classMOTION_BASE {
public:
    virtual void v8();
    virtual void v12();
    virtual void v16();
    virtual void set(unsigned int no, unsigned int blend);
    virtual void move(float *pos);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x2
};

class classACTOR {
public:
    unsigned char _pad_0[6];
    unsigned short mWork_status;    // +0x6
    unsigned char mType;            // +0x8
    unsigned char mNo;              // +0x9
    unsigned char _pad_a[14];
    unsigned char mAct_flag;        // +0x18
    unsigned char mMotion_no;       // +0x19
    unsigned short mMotion_hi;      // +0x1a
    unsigned char _pad_1c[0x34];
    unsigned int mModel;            // +0x50
    unsigned char _pad_54[0x3c];
    sceVu0FVECTOR mPos;             // +0x90
    sceVu0FVECTOR mPos_old;         // +0xa0
    unsigned char _pad_b0[2];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x1c];
    float *mpJnt;                   // +0xd0
    unsigned char _pad_d4[0xe0];
    void *m1b4;                     // +0x1b4
    unsigned char _pad_1b8[0x60];
    classMOTION_BASE *mpMotion_base; // +0x218
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0xc];
    classCHAIN *mpChain;            // +0x22c
    classMIMESEQ *mpMime;           // +0x230
    unsigned char _pad_234[0xc];
    float mSway;                    // +0x240
    unsigned char _pad_244[0x1c];
    float mScale[3];                // +0x260
    unsigned char _pad_26c[0x2b0];
    classWEAPON *mpWeapon;          // +0x51c
    unsigned char _pad_520[0x180];
    unsigned short mFrame;          // +0x6a0
    unsigned short mMotion_mid;     // +0x6a2
    unsigned char _pad_6a4;
    signed char mR_hand_old;        // +0x6a5
    signed char mR_hand;            // +0x6a6
    signed char mMotion_req;        // +0x6a7
    unsigned char _pad_6a8;
    unsigned char mPos_req;         // +0x6a9
    short mPos_x;                   // +0x6aa
    short mPos_y;                   // +0x6ac
    short mPos_z;                   // +0x6ae
    classMODEL_BASE *mpChain_mdl;   // +0x6b0
    float mScale_req;               // +0x6b4
    float mAng_spd;                 // +0x6b8
    float mAng;                     // +0x6bc
    unsigned int mParts_on[4];      // +0x6c0
    unsigned int mParts_off[4];     // +0x6d0
    void actor_move(void);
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

extern float DAT_004232f0[];
extern PL_DRAW_MAN DAT_00568960;
extern unsigned int DAT_004ea170;
extern unsigned short DAT_0053e320;
extern unsigned short DAT_0053e326;
extern unsigned short DAT_0053e440;
extern short DAT_004b1410[] __attribute__((section(".sdata")));

extern "C" void model_scale(unsigned int *);
extern "C" void parts_disp_right_hand(unsigned int *, short);
extern "C" void parts_disp_on(unsigned int *, int);
extern "C" void parts_disp_off(unsigned int *, int);
extern "C" void act_motion_setup(classACTOR *);
extern "C" void motion_id_set(classWEAPON *, int);
extern "C" void com_wep_motion_set(classACTOR *);
extern "C" void com_wep_ex_motion_set(classACTOR *, int, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void ik_world_calc(classMOTION_SPLINE *);
extern "C" void ik_local_calc(classMOTION_SPLINE *, float *);
extern "C" void snd_seq_call(classACTOR *);
extern "C" void swap_wb(unsigned int *);
extern "C" void seek_frame(classMIMESEQ *, unsigned int);
extern "C" void proceed_frame(classMIMESEQ *, unsigned int);
extern "C" void update(classMIMESEQ *);
extern "C" void move_update(classMIMESEQ *);
extern "C" void update_matrix(unsigned int *, unsigned int);
extern "C" void set_state(classCHAIN *, int, int);
extern "C" void move(classCHAIN *, unsigned int *, unsigned char, classMODEL_BASE *);
extern "C" void draw_entry(unsigned int *, void *);

void classACTOR::actor_move(void)
{
    unsigned int cnt;
    int parts;

    if (!(DAT_004ea170 & 0x80000) && mType == 8 && mNo == 55) {
        mSway = mSway + 6.826667f;
        mpJnt[70] = 10.0f * DAT_004232f0[(int)mSway & 0xfff];
        mpJnt[126] = -10.0f * DAT_004232f0[(int)mSway & 0xfff];
    }
    if (mPos_req && (mAct_flag & 0xf) == 1) {
        mPos[0] = mPos_x;
        mPos[1] = mPos_y;
        mPos[2] = mPos_z;
        mPos_req = 0;
    }
    if (mScale_req) {
        mScale[0] = mScale_req;
        mScale[1] = mScale_req;
        mScale[2] = mScale_req;
        model_scale(&mModel);
    }
    if (mR_hand != mR_hand_old) {
        parts = DAT_004b1410[mR_hand];
        if (parts >= 0) {
            parts_disp_right_hand(&mModel, (short)parts);
        }
        mR_hand_old = mR_hand;
    }
    for (cnt = 0; cnt < 128; cnt++) {
        if (mParts_on[cnt >> 5] & (1 << (cnt & 31))) {
            parts_disp_on(&mModel, cnt);
            mParts_on[cnt >> 5] &= ~(1 << (cnt & 31));
        }
        if (mParts_off[cnt >> 5] & (1 << (cnt & 31))) {
            parts_disp_off(&mModel, cnt);
            mParts_off[cnt >> 5] &= ~(1 << (cnt & 31));
        }
    }
    sceVu0CopyVector(mPos_old, mPos);
    if (mMotion_req) {
        if (!(mAct_flag & 0x80)) {
            act_motion_setup(this);
            if ((mAct_flag & 0xf) == 0) {
                mpMotion_base->set(mMotion_no | (mMotion_mid << 8), 0);
            } else {
                if (mpWeapon) {
                    motion_id_set(mpWeapon, mpWeapon->mId);
                }
                com_wep_motion_set(this);
                if (mType == 0 && mNo >= 16 && mNo < 24) {
                    com_wep_ex_motion_set(this, 4, 230);
                }
                mpMotion->set(mMotion_hi << 16 | (mMotion_no | (mMotion_mid << 8)), 64);
                frame_add_set(mpMotion, mFrame, 0);
            }
        }
        mMotion_req = 0;
    }
    if (!(DAT_004ea170 & 0x80000)) {
        mAng = mAng + mAng_spd;
        mAng_y = (int)mAng;
        if (!(mAct_flag & 0x80)) {
            if ((mAct_flag & 0xf) == 0) {
                mpMotion_base->move(mPos);
            } else {
                mpMotion->move();
                mpMotion->end_check(0);
                mpMotion->pos_set(mPos);
                ik_world_calc(mpMotion);
                ik_local_calc(mpMotion, mPos);
                mpMotion->after();
                snd_seq_call(this);
            }
        }
    }
    if (&mModel) {
        swap_wb(&mModel);
    }
    if (mWork_status & 2) {
        if (mpMime) {
            if (mpMime->mFrame != DAT_0053e320) {
                seek_frame(mpMime, DAT_0053e320);
            } else {
                proceed_frame(mpMime, 1);
            }
            update(mpMime);
            move_update(mpMime);
        }
        if ((mAct_flag & 0xf) == 0) {
            update_matrix(&mModel, 1);
        } else {
            update_matrix(&mModel, 0);
        }
        if (mpChain && m1b4 && !(mModel & 0x40)) {
            if (DAT_0053e326 == 1) {
                set_state(mpChain, 1, 60);
                set_state(mpChain, 0, 1);
            } else {
                set_state(mpChain, 1, 1);
            }
            set_state(mpChain, 4, DAT_0053e440);
            move(mpChain, &mModel, (DAT_004ea170 & 0x80000) != 0, mpChain_mdl);
        }
        draw_entry(&mModel, 0);
        if (DAT_00568960.mNum < 128) {
            DAT_00568960.mList[DAT_00568960.mNum].pPl = (int)this;
            DAT_00568960.mList[DAT_00568960.mNum].m0 = 4;
            DAT_00568960.mNum++;
        }
    }
}

#endif
