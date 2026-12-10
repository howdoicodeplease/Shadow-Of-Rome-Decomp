// Same-file build with a never-called double-maths stand-in function
// (zz_unit_double_state / *_unit_double_state, passed as --callee) that
// recreates the unit state where an earlier function of the original
// file did double maths (TOOLS.md section 6, a0/a1 rule). Approved by
// saeid on 2026-12-07.

// Unit state: the retail om05.cpp unit had compiled a function with two-operand
// double arithmetic before this one.  From then on CodeWarrior keeps a0/a1
// away from ordinary temporaries in every later function of the unit that
// uses the double helpers.  This stand-in puts the compiler in the same
// state; it is never called and is not part of the compared code.
double zz_unit_double_state(double a, double b)
{
    return a * b;
}

// Recovered from om05.cpp: om05_gate_explode at 0x1b2420, 540 bytes.
// om05 gate explode: explode joints, release hit/adj, suspend rect

#ifndef RECOVERED_OM05_GATE_OPEN_CPP
#define RECOVERED_OM05_GATE_OPEN_CPP

struct _JNT_WK {
    unsigned char _pad_0[0xc2];
    short mRot_y;                       // +0xc2
    unsigned char _pad_c4[224 - 0xc4];
};

struct ACT_ATR_PARAM;
struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classACT_ATR {
public:
    int hit_delete(ACT_ATR_PARAM *);
};

class classWORK_CORE;

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *);
    unsigned int *add_fence_model(classWORK_CORE *, ADJ_SCR_PRIM_HANDLE *, float *, int, float, float, float, float, float, float, int, int);
};

class classSCENARIO {
public:
    unsigned char item_sub(int, unsigned int, unsigned char);
};

class classMESSAGE {
public:
    int queue(short, unsigned char, unsigned int);
};

class classWORLD_ROUTE {
public:
    int area_rect_suspend_set(int, int, float (*)[4], float *, float *);
};

class classLOCKON {
public:
    void free();
};

class classHEAP {
public:
    void *malloc(unsigned int size, int align);
};

class classMODEL {
public:
    unsigned char _pad_0[0x40];
    float mPos[4];                      // +0x40
    unsigned char _pad_50[0x62 - 0x50];
    short mRot_y;                       // +0x62
    unsigned char _pad_64[0x6a - 0x64];
    unsigned short mJnt_num;            // +0x6a
    unsigned char _pad_6c[0x80 - 0x6c];
    _JNT_WK *mpJnt;                     // +0x80
    unsigned char _pad_84[0x90 - 0x84];
    float (*mpWmat)[4];                 // +0x90
    void parts_disp_change(int disp, int parts);
};

struct OM05_FREE {
    unsigned char _pad_0[0x10];
    float *mpParam;                     // +0x10
    ACT_ATR_PARAM *mpAtr;               // +0x14
    short mAng;                         // +0x18
    unsigned char _pad_1a[0x1c - 0x1a];
    unsigned char mSuspend;             // +0x1c
};

class classOM {
public:
    unsigned char _pad_0[20];
    unsigned char mRno0;                // +0x14
    unsigned char mRno1;                // +0x15
    unsigned char mRno2;                // +0x16
    unsigned char mRno3;                // +0x17
    unsigned char mFree0;               // +0x18
    unsigned char _pad_19;
    unsigned char mFree2;               // +0x1a
    unsigned char _pad_1b[0x50 - 0x1b];
    classMODEL mModel;                  // +0x50
    unsigned char _pad_e4[0x43c - 0xe4];
    classLOCKON mLockon;                // +0x43c
    unsigned char _pad_43d[0x4cd - 0x43d];
    signed char mMuteki;                // +0x4cd
    unsigned char _pad_4ce[0x76c - 0x4ce];
    ADJ_SCR_PRIM_HANDLE *mpAdj_handle;  // +0x76c
    unsigned char _pad_770[0x780 - 0x770];
    OM05_FREE mFree;                    // +0x780
};

extern classACT_ATR DAT_004e8080;
extern classWORLD_ROUTE DAT_00526f50;
extern classADJ_SCR_MAN DAT_004c8a60;
extern classADJ_SCR_MAN DAT_004c8ad0;
extern float DAT_00437560[4];
extern float DAT_00437570[4];
extern classSCENARIO DAT_00551c00;
extern classMESSAGE DAT_004f0830;
extern unsigned short DAT_004be338;
extern unsigned int DAT_00437550[4];
extern unsigned int DAT_00552230[];
extern unsigned char DAT_004b1c10 __attribute__((section(".sdata")));   // wait_timer

extern "C" double cos(double);
void Om_jnt_make_matrix(_JNT_WK *);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

static inline int admn_id_get(void)
{
    bool main = true;
    int kind = (DAT_004be338 >> 4) & 0xf;

    if (kind != 0 && kind != 3) {
        main = false;
    }
    return main ? 0 : (kind == 1 ? 1 : 2);
}

static inline void flag_set(unsigned int no)
{
    DAT_00552230[no >> 5] |= 1 << (no & 0x1f);
}

void om05_gate_open(classOM *pOm)
{
    _JNT_WK *pJnt;
    OM05_FREE *pOf;

    pJnt = pOm->mModel.mpJnt;
    pOf = &pOm->mFree;
    switch (pOm->mRno3) {
    case 0:
        pOm->mRno3++;
        DAT_00551c00.item_sub(admn_id_get(), 254, 1);
        flag_set(DAT_00437550[pOm->mFree0 & 3]);
        DAT_004f0830.queue(6, 255, 0);
        if (pOm->mFree2 && pOm->mpAdj_handle) {
            DAT_004c8a60.remove_add_model(pOm->mpAdj_handle);
            DAT_004c8ad0.remove_add_model(pOm->mpAdj_handle + 1);
            DAT_004c8a60.add_fence_model((classWORK_CORE *)pOm, pOm->mpAdj_handle, pOm->mModel.mPos, pOm->mModel.mRot_y, -55.0f, -55.0f, 55.0f, 55.0f, 0.0f, 220.0f, 0, 14);
            DAT_004c8ad0.add_fence_model((classWORK_CORE *)pOm, pOm->mpAdj_handle + 1, pOm->mModel.mPos, pOm->mModel.mRot_y, -55.0f, -55.0f, 55.0f, 55.0f, 0.0f, 220.0f, 0, 14);
        }
        pOm->mLockon.free();
        if (pOf->mpAtr) {
            DAT_004e8080.hit_delete(pOf->mpAtr);
            pOf->mpAtr = 0;
        }
        if (pOf->mSuspend) {
            pOf->mSuspend = 0;
            DAT_00526f50.area_rect_suspend_set(0, -1, (float (*)[4])pOm->mModel.mpWmat, DAT_00437560, DAT_00437570);
        }
        DAT_004b1c10 = 0;
        break;
    case 1:
        DAT_004b1c10++;
        if (DAT_004b1c10 == 16) {
            se_call(0x2050b00, (unsigned int)pOm, pOm->mModel.mPos, 0, 0, 0);
            pOm->mRno3++;
        }
        break;
    case 2:
        pOf->mAng += 64;
        if (pOf->mAng >= 10240) {
            pOf->mAng = 10240;
            pOm->mRno3++;
        }
        if (pOm->mModel.mJnt_num > 1) {
            pJnt[1].mRot_y = -(short)(512.0 + 512.0 * -cos((float)((pOf->mAng >> 2) & 0xfff) * 3.1415927f / 2048.0f));
            Om_jnt_make_matrix(&pJnt[1]);
        }
        break;
    case 3:
        break;
    }
    pOm->mMuteki = 1;
}

#endif
