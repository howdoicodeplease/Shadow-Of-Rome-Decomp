// Recovered from c_actor.cpp: act_motion_setup at 0x2abe30, 660 bytes.
// small clean C

// classACTOR::act_motion_setup  0x2abe30  (660 bytes)
// Sets up an actor's motion once. An actor without a model type gets the
// plain motion set (4/0/0/7). Groups 4 and 8 and actors without a weapon
// motion slot get nothing; otherwise the motion init table comes from the
// default (group 0 and the group 2 id 241), the group 2 table or the other
// groups' table. Its work is allocated and the motion classes built; the
// spline motion is initialised with its lower/upper body masks and first
// frame, or the other motion gets its first frame. Finally the weapon extra
// motion is set.

#ifndef RECOVERED_ACT_MOTION_SETUP_CPP
#define RECOVERED_ACT_MOTION_SETUP_CPP

class classHEAP;
class classMODEL;

struct EM_MOTION_INIT_TBL {
    unsigned char mType0;           // +0x0
    unsigned char mType1;           // +0x1
    unsigned char mType2;           // +0x2
    unsigned char mType3;           // +0x3
    unsigned char _pad_4[4];
    unsigned long mLower;           // +0x8
    unsigned long mUpper;           // +0x10
};

class classMOTION_BASE {
public:
    virtual void v0();
    virtual void v1(int no);
    virtual void v2(int a, int b);
    virtual void v3();
    virtual void v4(float *pos);
    void setup(classMODEL *pModel, unsigned int attr);
};

class classMOTION_SPLINE : public classMOTION_BASE {
public:
    void work_init(signed char, signed char, signed char, signed char);
    void lower_upper_init(unsigned long, unsigned long);
};

class classCHARACTER {
public:
    unsigned char _pad_0[8];
    unsigned char mGroup;           // +0x8
    unsigned char mId;              // +0x9
    unsigned char _pad_a[0x18 - 0xa];
    unsigned char mModel_type;      // +0x18
    unsigned char _pad_19[0x50 - 0x19];
    unsigned char mModel[0x40];     // +0x50
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x214 - 0xa0];
    classMOTION_BASE *mpMotion;     // +0x214
    classMOTION_BASE *mpMotion_base; // +0x218
    classMOTION_SPLINE *mpMot;      // +0x21c
    classMOTION_BASE *mpMotion_sub; // +0x220
    unsigned char _pad_224[0x4e2 - 0x224];
    unsigned char mWep_motion_id_base; // +0x4e2
    unsigned char _pad_4e3[0x69c - 0x4e3];
    unsigned char *mpMotion_buf;    // +0x69c
    unsigned char _pad_6a0[0x6a6 - 0x6a0];
    signed char mWep_ex_motion;     // +0x6a6
    unsigned char _pad_6a7;
    signed char mMotion_setup;      // +0x6a8
    void com_wep_motion_adrs_set();
    void com_wep_motion_set();
    void com_wep_ex_motion_set(int, int);
};

class classACTOR : public classCHARACTER {
public:
    void act_motion_setup();
};

extern classHEAP DAT_004bd6c0;
extern EM_MOTION_INIT_TBL DAT_004650c0;
extern EM_MOTION_INIT_TBL **DAT_0043a820[];
extern EM_MOTION_INIT_TBL **DAT_004418f0[];

unsigned int Motion_need_work_size(unsigned char, unsigned char, unsigned char, unsigned char);
unsigned int Motion_class_set(unsigned char *, void *, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);

class classHEAP {
public:
    unsigned int *malloc(unsigned int size, int align);
};

void classACTOR::act_motion_setup()
{
    unsigned int mot_size;
    unsigned char group;
    unsigned char id;
    EM_MOTION_INIT_TBL *pMotion_tbl;

    group = mGroup;
    id = mId;
    if (!mMotion_setup) {
        mMotion_setup = 1;
        if (!(mModel_type & 0xf)) {
            mot_size = Motion_need_work_size(4, 0, 0, 7);
            mpMotion_buf = (unsigned char *)DAT_004bd6c0.malloc(mot_size, 16);
            Motion_class_set(mpMotion_buf, this, 4, 0, 0, 7, 0);
            mpMotion_base->setup((classMODEL *)mModel, 0);
        } else if (group != 4 && group != 8 && mWep_ex_motion >= 0) {
            if (group == 0 || (group == 2 && id == 241))
                pMotion_tbl = &DAT_004650c0;
            else if (group == 2)
                pMotion_tbl = *DAT_0043a820[id];
            else
                pMotion_tbl = *DAT_004418f0[id];
            if (pMotion_tbl) {
                mot_size = Motion_need_work_size(pMotion_tbl->mType0, pMotion_tbl->mType1, pMotion_tbl->mType2, pMotion_tbl->mType3);
                mpMotion_buf = (unsigned char *)DAT_004bd6c0.malloc(mot_size, 16);
                com_wep_motion_adrs_set();
                Motion_class_set(mpMotion_buf, this, pMotion_tbl->mType0, pMotion_tbl->mType1, pMotion_tbl->mType2, pMotion_tbl->mType3, mWep_motion_id_base);
                mpMotion->setup((classMODEL *)mModel, 0);
                if (mpMotion == mpMot) {
                    mpMot->work_init(0, 1, 2, 3);
                    com_wep_motion_set();
                    mpMot->lower_upper_init(pMotion_tbl->mLower, pMotion_tbl->mUpper);
                    mpMot->v0();
                    mpMot->v2(0, 0);
                    mpMot->v1(0);
                    mpMot->v4(mPos);
                } else if (mpMotion == mpMotion_sub) {
                    mpMotion_sub->v2(0, 0);
                    mpMotion_sub->v4(mPos);
                }
            }
            com_wep_ex_motion_set(5, mWep_ex_motion);
        }
    }
}

#endif
