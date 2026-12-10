// Recovered from ctrl13.cpp: ctrl13_move at 0x353860, 700 bytes.
// clean C (by-value color_chg inline)

// ctrl13_move at 0x353860 (ctrl13.cpp)
// Waits for the switch to be hit, then lights the fire: effects, the
// flag bit, the sound and the light. While burning it pulses the vertex
// colour of both models and fades the gauge, then moves to state 2.

#ifndef RECOVERED_CTRL13_MOVE_CPP
#define RECOVERED_CTRL13_MOVE_CPP

class EFC_SET_DATA;
struct MD_PARTS_WORK { char pad[0x180]; };
struct MOD_GROUP_TBL;
struct MOD_GROUP { char pad0[0x30]; MOD_GROUP_TBL *pTbl; char pad34[0x50 - 0x34]; };

class classMODEL_DATA {
public:
    char pad0[0x78];
    MOD_GROUP *mpGroup;
    MD_PARTS_WORK *mpParts;
};

struct FVEC { float v[4]; };

struct HIT_WORK {
    char pad0[0x78];
    unsigned long mFlag;
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int);
    void all_param_clear(void);
};

class classLOCKON {
public:
    char pad0;
};

class classLOCKON_MAN {
public:
    void lockon_entry(classLOCKON *, unsigned char);
};

class classLIGHT {
public:
    void set_active(unsigned int, bool);
};

class classCTRL {
public:
    char pad0[4];
    unsigned char mId;
    char pad5[0x14 - 5];
    unsigned char mRno0;
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    char pad18[0x90 - 0x18];
    FVEC mPos;
    char pada0[0x270 - 0xa0];
    short mTimer;
    char pad272[900 - 0x272];
    classHIT mHit;
    char pad385[0x390 - 0x385];
    classLOCKON mLockon;
};

struct GAUGE_WORK {
    char pad0[0xc];
    float mRate;
};

class classGAUGE_BASE {
public:
    char pad0[0x24];
    GAUGE_WORK *mpWork[8];
};

class classGAUGE_PAD {
public:
    char pad0[20];
};

class classGAUGE {
public:
    char pad0[20];
    classGAUGE_BASE mBase;
};

extern classGAUGE *DAT_00504804;
extern EFC_SET_DATA *DAT_00472b30[];
extern unsigned int DAT_00472b20[];
extern unsigned int DAT_00552548[];
extern classLIGHT DAT_00503b80;
extern classLOCKON_MAN DAT_004e7080;
extern classMODEL_DATA *DAT_004c45c0;
extern classMODEL_DATA *DAT_004c67e0;
extern unsigned char DAT_004ea14a;

extern "C" float FUN_0011f6b0(float);
extern "C" float FUN_0011f4e8(float);
void Set_single_package_effect(EFC_SET_DATA *, unsigned int);
void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void vert_color_ofs_chg_parts(MD_PARTS_WORK *, MOD_GROUP_TBL *, int, float, int);

static inline void flag_on(unsigned int *pFlag, unsigned int no)
{
    pFlag[no >> 5] |= 1 << (no & 31);
}

static inline void color_chg(MD_PARTS_WORK *pParts, MOD_GROUP *pGroup, float ratio)
{
    vert_color_ofs_chg_parts(pParts, pGroup->pTbl, 0, ratio, DAT_004ea14a);
}

void ctrl13_move(classCTRL *pCtrl)
{
    unsigned int index;
    unsigned int cnt;
    float ratio;
    classGAUGE_BASE *pGauge = DAT_00504804 ? &DAT_00504804->mBase : 0;

    switch (pCtrl->mRno1) {
    case 0:
        if (pCtrl->mHit.get_hit_work_adr(0)->mFlag & 0x4000) {
            pCtrl->mRno1++;
            pCtrl->mTimer = 0;
            index = pCtrl->mId * 4;
            for (cnt = 0; cnt < 4; cnt++) {
                Set_single_package_effect(DAT_00472b30[index++], 1);
            }
            flag_on(DAT_00552548, pCtrl->mId);
            se_call(DAT_00472b20[pCtrl->mId], (unsigned int)pCtrl, pCtrl->mPos.v, 0, 0, 0);
            DAT_00503b80.set_active(pCtrl->mId + 8, 1);
        }
        pCtrl->mHit.all_param_clear();
        DAT_004e7080.lockon_entry(&pCtrl->mLockon, 0);
        break;
    case 1:
        ratio = FUN_0011f4e8(FUN_0011f6b0(2.0f * (3.1415927f * (pCtrl->mTimer / 256.0f))));
        color_chg(&DAT_004c45c0->mpParts[pCtrl->mId], &DAT_004c45c0->mpGroup[pCtrl->mId], ratio);
        color_chg(&DAT_004c67e0->mpParts[pCtrl->mId], &DAT_004c67e0->mpGroup[pCtrl->mId], ratio);
        pGauge->mpWork[pCtrl->mId]->mRate = pCtrl->mTimer / 64.0f;
        if (++pCtrl->mTimer >= 64) {
            pCtrl->mRno0 = 2;
            pCtrl->mRno1 = 0;
            pCtrl->mRno2 = 0;
            pCtrl->mRno3 = 0;
        }
        break;
    }
}

#endif
