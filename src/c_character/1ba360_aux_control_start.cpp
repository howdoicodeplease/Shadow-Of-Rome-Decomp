// Recovered from c_character.cpp: aux_control_start at 0x1ba360, 468 bytes.
// aux control start; packed rno word store; no helpers

// classCHARACTER::aux_control_start  0x1ba360  (468 bytes)
// Starts an auxiliary control (an object driving the character through a
// callback). Nest 1 saves the routine numbers, condition, status, motion
// speeds and frame for aux_control_end to restore; nest 0 / -1 only check
// the condition. Returns 0, or -1 when the character cannot be taken over.

#ifndef RECOVERED_AUX_CONTROL_START_CPP
#define RECOVERED_AUX_CONTROL_START_CPP

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    int frame_add_get(unsigned int no);
    void frame_add_set(int frame, unsigned int attr);
};

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mChr_type;        // +0x1
    unsigned char _pad_2[0x14 - 2];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned long mStatus;          // +0x28
    unsigned long mStatus2;         // +0x30
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float mMot_spd;                 // +0x244
    float mMot_spd2;                // +0x248
    unsigned char _pad_24c[0x382 - 0x24c];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x48c - 0x384];
    unsigned char m48c;             // +0x48c
    unsigned char _pad_48d;
    signed char m48e;               // +0x48e
    unsigned char _pad_48f[0x4c8 - 0x48f];
    unsigned char m4c8;             // +0x4c8
    unsigned char _pad_4c9[0x4cd - 0x4c9];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x558 - 0x4ce];
    unsigned int mAux_param;        // +0x558
    signed char mAux_nest;          // +0x55c
    unsigned char mAux_rno1;        // +0x55d
    unsigned char mAux_rno2;        // +0x55e
    unsigned char mAux_rno3;        // +0x55f
    int mAux_frame;                 // +0x560
    unsigned char _pad_564[4];
    unsigned long mAux_condition;   // +0x568
    unsigned long mAux_status;      // +0x570
    float mAux_mot_spd;             // +0x578
    float mAux_mot_spd2;            // +0x57c
    void *mpAux_func;               // +0x580
    void *mpAux_obj;                // +0x584
    unsigned char _pad_588[0x6cc - 0x588];
    void *m6cc;                     // +0x6cc
    int aux_control_start(classOBJ_MODEL *pObj, void *func, unsigned int param, unsigned int nest);
};

int classCHARACTER::aux_control_start(classOBJ_MODEL *pObj, void *func, unsigned int param, unsigned int nest)
{
    if (mChr_type == 0 && mRno1 == 67) {
        return -1;
    }
    if (mLife < 0) {
        return -1;
    }
    mAux_nest = nest;
    switch ((signed char)nest) {
    case 0:
    case -1:
        if (nest == 0) {
            if (!(mCondition & 0x5b)) {
                return -1;
            }
        } else {
            if (mCondition & 0x0420000000000000UL) {
                return -1;
            }
        }
        break;
    case 1:
        if (!mChr_type && m6cc) {
            return -1;
        }
        if ((mCondition & 0x0420000040000000UL) || (mStatus2 & 0x4fe)) {
            return -1;
        }
        mAux_rno1 = mRno1;
        mAux_rno2 = mRno2;
        mAux_rno3 = mRno3;
        mAux_condition = mCondition;
        mAux_status = mStatus;
        mAux_mot_spd = mMot_spd;
        mAux_mot_spd2 = mMot_spd2;
        mAux_frame = mpMot->frame_add_get(0);
        mpMot->frame_add_set(0, 0);
        break;
    }
    mpAux_func = func;
    mAux_param = param;
    mpAux_obj = pObj;
    mMot_spd = 0.0f;
    mMot_spd2 = 0.0f;
    if (!mChr_type) {
        m6cc = 0;
        *(unsigned int *)&mRno0 = mRno0 + 0x4300;
    }
    return 0;
}

#endif
