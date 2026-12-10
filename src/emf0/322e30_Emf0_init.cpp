// Recovered from emf0.cpp: Emf0_init at 0x322e30, 776 bytes.
// group2 clean C: chop table search; pFree re-derived in an inline with an int arg; break out of the outer loop

// Emf0_init at 0x322e30, 776 bytes.

#ifndef RECOVERED_EMF0_INIT_CPP
#define RECOVERED_EMF0_INIT_CPP

struct EM_MOTION_INIT_TBL;
struct EM_ADJ_SCR_INIT_TBL;
struct EM_HIT_INIT_TBL;
class classENEMY_MAN;
class classEMNPC_CORE;

class classWEAPON {
public:
    void weapon_quit(void);
};

struct EM_INIT_PARAM_TBL {
    EM_MOTION_INIT_TBL *mpMotion;   // +0x0
    void *m4;
    EM_ADJ_SCR_INIT_TBL *mpAdj_scr; // +0x8
};

struct EM_PARAM_TBL {
    short mLife;                    // +0x00
    short mWeight;                  // +0x02
    unsigned char _pad_4[4];
    unsigned long mAttr;            // +0x08
};

struct EM_CHOP_SRC_TBL {
    short mNo;
    unsigned char _pad_2[10];
};

struct EM_BODY_CHOP_FUNC_TBL {
    unsigned char mId;              // +0x0
    signed char mChop;              // +0x1
    short mSrc_no;                  // +0x2
    void (*mpFunc)(classEMNPC_CORE *); // +0x4
    int mParam;                     // +0x8
    EM_HIT_INIT_TBL *mpHit;         // +0xc
};

struct EMF0_FREE {
    int mParam;                     // +0x0
    EM_CHOP_SRC_TBL *mpSrc;         // +0x4
};

typedef void (*EMNPC_FUNC)(classEMNPC_CORE *);

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;         // +0x0
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char mType;            // +0x3
    unsigned char mKind;            // +0x4
    unsigned char _pad_5[11];
    unsigned char m10;              // +0x10
    unsigned char _pad_11[7];
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char mFree2;           // +0x1a
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x74];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x260];
    float mWeight;                  // +0x300
    short mLife_base;               // +0x304
    unsigned char _pad_306[0x7a];
    short m380;                     // +0x380
    short m382;                     // +0x382
    unsigned char _pad_384[0xc4];
    unsigned long mCom_attr;        // +0x448
    unsigned char _pad_450[0x83];
    unsigned char m4d3;             // +0x4d3
    unsigned char _pad_4d4[0x48];
    classWEAPON *mpWeapon[13];      // +0x51c
    unsigned char _pad_550[0x94];
    short m5e4;                     // +0x5e4
    unsigned char _pad_5e6[0xb2];
    EMNPC_FUNC mpMove;              // +0x698
    unsigned char _pad_69c[0x74];
    unsigned int m710;              // +0x710
    unsigned char _pad_714[0x3b];
    unsigned char m74f;             // +0x74f
    unsigned char _pad_750[0x28];
    short m778;                     // +0x778
    unsigned char _pad_77a[2];
    unsigned char m77c;             // +0x77c
    signed char m77d[4];
    signed char m781;               // +0x781
    unsigned char _pad_782[0x21e];
    unsigned char mEmnpc_free[1];   // +0x9a0

    void model_com_init(void);
    void core_erase(void);
    int init_param_motion_init(EM_MOTION_INIT_TBL *);
    void init_param_adj_scr_init(EM_ADJ_SCR_INIT_TBL *);
    void last_com_init(void);
    void burned_change_set(int);
    void chop_parts_disp_off2(void);
    void init_param_hit_init(EM_HIT_INIT_TBL *);
};

class classENEMY_MAN {
public:
    void set_fail_num_remove(classEMNPC_CORE *);
};

extern classENEMY_MAN DAT_004e7ce0;
extern short DAT_004e7cee;
extern EM_INIT_PARAM_TBL *DAT_0043a820[];
extern EM_PARAM_TBL *DAT_0043b970[];
extern EM_BODY_CHOP_FUNC_TBL DAT_0046b300[];
extern EM_CHOP_SRC_TBL DAT_0046b6d0[];

extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
void Emf0_move(classEMNPC_CORE *);

static inline void emf0_src_set(classEMNPC_CORE *pEm, int no)
{
    EMF0_FREE *pFree = (EMF0_FREE *)pEm->mEmnpc_free;
    EM_CHOP_SRC_TBL *pSrc = DAT_0046b6d0;

    pFree->mpSrc = 0;
    if (no != -1) {
        for (; pSrc->mNo != -1; pSrc++) {
            if (pSrc->mNo == no) {
                pFree->mpSrc = pSrc;
                break;
            }
        }
    }
}

void Emf0_init(classEMNPC_CORE *pEm)
{
    EM_PARAM_TBL *pParam_tbl;
    EM_BODY_CHOP_FUNC_TBL *pChop_tbl;
    EMF0_FREE *pFree;
    EM_INIT_PARAM_TBL *pSrc_param;
    int i;

    pFree = (EMF0_FREE *)pEm->mEmnpc_free;
    pEm->mGroup = pEm->mFree0;
    pEm->mId = pEm->mFree1;
    pEm->mType = pEm->mFree2;
    pEm->mKind = pEm->mFree3;
    pEm->model_com_init();
    if (pEm->mBe_flag & 8) {
        DAT_004e7ce0.set_fail_num_remove(pEm);
        pEm->core_erase();
        for (i = 0; i < 13; i++) {
            if (pEm->mpWeapon[i]) {
                pEm->mpWeapon[i]->weapon_quit();
            }
        }
        return;
    }
    pSrc_param = DAT_0043a820[pEm->mId];
    if (pSrc_param) {
        if (pEm->init_param_motion_init(pSrc_param->mpMotion) < 0) {
            pEm->core_erase();
            for (i = 0; i < 13; i++) {
                if (pEm->mpWeapon[i]) {
                    pEm->mpWeapon[i]->weapon_quit();
                }
            }
            return;
        }
        pEm->init_param_adj_scr_init(pSrc_param->mpAdj_scr);
    }
    pParam_tbl = DAT_0043b970[pEm->mId];
    pEm->m382 = -1;
    pEm->m380 = -1;
    if (pParam_tbl) {
        pEm->mLife_base = pParam_tbl->mLife;
        pEm->mWeight = pParam_tbl->mWeight;
        pEm->mCom_attr = pParam_tbl->mAttr;
        pEm->m5e4 = -1;
    }
    pEm->last_com_init();
    pEm->m74f = 32;
    pEm->m77c = 1;
    pEm->mGroup = 2;
    pEm->mId = 240;
    pEm->mType = 0;
    pEm->mKind = 0;
    pEm->mBe_flag &= ~0x40;
    if (pEm->m781) {
        pEm->burned_change_set(1);
    }
    pEm->m4d3 = 0;
    pEm->m778 = DAT_004e7cee;
    pEm->mpMove = Emf0_move;
    pEm->m710 |= 0x100008;
    pEm->chop_parts_disp_off2();
    se_call(0x5390600, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
    for (pChop_tbl = DAT_0046b300; (signed char)pChop_tbl->mId != -1; pChop_tbl++) {
        if (pChop_tbl->mId == pEm->mFree1 && pChop_tbl->mChop == pEm->m10) {
            if (pChop_tbl->mpFunc) {
                pChop_tbl->mpFunc(pEm);
            }
            pFree->mParam = pChop_tbl->mParam;
            if (pChop_tbl->mpHit) {
                pEm->init_param_hit_init(pChop_tbl->mpHit);
            }
            emf0_src_set(pEm, pChop_tbl->mSrc_no);
            break;
        }
    }
}

#endif
