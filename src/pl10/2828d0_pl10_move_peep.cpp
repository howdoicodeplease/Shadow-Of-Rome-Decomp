// pl10_move_peep  0x2828d0  (500 bytes)  from pl10.cpp
// Peep (lean) leaf.  atr_deg is read once at entry from
// mAct_atr_param->pOya_model->mModel.mDir_y and kept in s3; state 0 installs
// the weapon-ex motion, runs motion 0xa1f with 80, then turns mDir_y toward
// atr_deg: Dir_diff_get is called once in the test and again in each arm (the
// negative arm negates in the b delay slot), and if the absolute difference is
// under 1024 mDir_y is snapped, else set to (atr_deg + 2048) & 0xfff.  The two
// table offsets use the 50.0f sine table at 0x4232f0.  State 0 falls into state
// 1, which sets cam_flag 0x400/0x800 from mPad_custom.On bits 28/29 and queues
// the wait-param reset unless get_search_common_status() == 5.
//
// mAct_atr_param must be dereferenced inline at each use rather than cached in
// a local: the store to m90 may alias the pointer member, so retail reloads it
// and keeps only four saved registers (80-byte frame).  A local pointer costs
// s4 and the whole 96-byte frame.  The condition constant is
// 0x0810000000000080UL, which materialises as lui a0,0x810; dsll32.

class classMOTION {
public:
    virtual void v0();
    virtual int v1(int);
    virtual void v4(int, int);
};

class classMODEL {
public:
    char pad0[0x60];
    short mDir_x;
    short mDir_y;
    short mDir_z;
    short mDir_w;
};

class classOBJ_MODEL {
public:
    char pad0[0x50];
    classMODEL mModel;
};

class ACT_ATR_PARAM {
public:
    char pad0[0x10];
    classOBJ_MODEL *pOya_model;
    char pad1[0x30 - 0x14];
    float Pos0[4];
};

class PAD_CUSTOM {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Rep;
    unsigned int Chg;
};

class classPLAYER {
public:
    char pad0[0x16];
    unsigned char m16;
    char pad1[0x20 - 0x17];
    unsigned long mCondition;
    char pad2[0x90 - 0x28];
    float m90;
    float m94;
    float m98;
    char pad2b[0xb2 - 0x9c];
    short mDir_y;
    char pad3[0x21c - 0xb4];
    classMOTION *m21c;
    char pad4[0x270 - 0x220];
    short m270;
    char pad5[0x588 - 0x272];
    ACT_ATR_PARAM *mAct_atr_param;
    char pad6[0x7ec - 0x58c];
    PAD_CUSTOM mPad_custom;
};

extern float DAT_004232f0[];

extern "C" int com_wep_ex_motion_calc__14classCHARACTERFi(void *, int);
extern "C" void com_wep_ex_motion_set__14classCHARACTERFii(void *, int, int);
extern "C" int Dir_diff_get__Fii(int, int);
extern "C" signed char get_search_common_status__Fv(void);
extern "C" void Pl_wait_param_set__FP11classPLAYERi(void *, int);

unsigned int pl10_move_peep(classPLAYER *pPl)
{
    int atr_deg = pPl->mAct_atr_param->pOya_model->mModel.mDir_y;
    int cam_flag = 0;
    int ret_flag = 0;
    switch (pPl->m16) {
    case 0:
        com_wep_ex_motion_set__14classCHARACTERFii(
            pPl, com_wep_ex_motion_calc__14classCHARACTERFi(pPl, 0), 0);
        pPl->m21c->v4(0xa1f, 64);
        {
            int d = Dir_diff_get__Fii(pPl->mDir_y, atr_deg);
            if (d < 0) {
                d = -Dir_diff_get__Fii(pPl->mDir_y, atr_deg);
            }
            else {
                d = Dir_diff_get__Fii(pPl->mDir_y, atr_deg);
            }
            if (d < 1024) {
                pPl->mDir_y = atr_deg;
            }
            else {
                pPl->mDir_y = (atr_deg + 2048) & 0xfff;
            }
        }
        pPl->m90 = pPl->mAct_atr_param->Pos0[0]
                   - 50.0f * DAT_004232f0[pPl->mDir_y & 0xfff];
        pPl->m98 = pPl->mAct_atr_param->Pos0[2]
                   - 50.0f * DAT_004232f0[(pPl->mDir_y + 1024) & 0xfff];
        pPl->m270 = 0;
        pPl->m16 = pPl->m16 + 1;
    case 1:
        if ((pPl->mPad_custom.On & 0x10000000) != 0) {
            cam_flag |= 0x400;
        }
        else if ((pPl->mPad_custom.On & 0x20000000) != 0) {
            cam_flag |= 0x800;
        }
        if (get_search_common_status__Fv() != 5) {
            Pl_wait_param_set__FP11classPLAYERi(pPl, 0);
            ret_flag = 1;
        }
        break;
    }
    *(int *)0x5233a4 = cam_flag;
    pPl->mCondition |= 0x0810000000000080UL;
    return ret_flag;
}
