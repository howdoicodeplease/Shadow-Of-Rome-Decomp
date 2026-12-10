// Recovered from om9d.cpp: om9d_wait at 0x386200, 836 bytes.
// clean C; om9d_init's om9d_adj_add inline plus a remove twin, ABS macro

// om9d_wait at 0x386200 (om9d.cpp)
// Swinging door: waits for a timer, swings open (spinning the hinge joint up
// to its speed and turning to the open direction, with its hit box removed),
// holds, then swings back and restores the hit box. Rebuilds both joint
// matrices every frame.

#ifndef RECOVERED_OM9D_WAIT_CPP
#define RECOVERED_OM9D_WAIT_CPP

class classWORK_CORE;

struct ADJ_SCR_PRIM_HANDLE {
    unsigned char _pad_0[0xc];
};

class classADJ_SCR_MAN {
public:
    unsigned int *add_cube_model(classWORK_CORE *pParent, ADJ_SCR_PRIM_HANDLE *pHandle,
                                 float *pos, int rot, float *rad0, float *rad1, int type,
                                 int noadj_flag);
    void remove_add_model(ADJ_SCR_PRIM_HANDLE *pHandle);
};

struct _JNT_WK {
    unsigned char _pad_0[0x34];
    float mRot;                     // +0x34
    unsigned char _pad_38[0xe0 - 0x38];
};

class classMODEL {
public:
    unsigned int mAttribute;        // +0x0
    unsigned char _pad_4[0x3c];
    float mPos[4];                  // +0x40
    float mOld[4];                  // +0x50
    short mDir_x;                   // +0x60
    short mDir_y;                   // +0x62
    unsigned char _pad_64[0x80 - 0x64];
    _JNT_WK *mpJnt;                 // +0x80
    unsigned char _pad_84[0xb0 - 0x84];
};

struct OM9D_DATA {
    unsigned char _pad_0[0x60];
    float mRad0[4];                 // +0x60
    float mRad1[4];                 // +0x70
};

struct OM9D_FREE {
    OM9D_DATA *mpData;              // +0x0
    float mSpd;                     // +0x4
    float mAcc;                     // +0x8
    short mDir;                     // +0xc
    unsigned short mDir_spd;        // +0xe
    int mAdd_flag;                  // +0x10
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char mFree0;           // +0x18
    unsigned char mFree1;           // +0x19
    unsigned char mFree2;           // +0x1a
    unsigned char mFree3;           // +0x1b
    unsigned char _pad_1c[0x34];
    classMODEL mModel;              // +0x50
    unsigned char _pad_100[0x170];
    short mTimer0;                  // +0x270
    short mTimer1;                  // +0x272
    unsigned char _pad_274[0x3a2 - 0x274];
    short m3a2;                     // +0x3a2
    unsigned char _pad_3a4[0x76c - 0x3a4];
    ADJ_SCR_PRIM_HANDLE *mpFree;    // +0x76c
    unsigned char _pad_770[0x10];
    unsigned char mOm_free[32];     // +0x780
};

extern classADJ_SCR_MAN DAT_004c8ad0;

void se_call_obj_door(unsigned char, unsigned int);
void om9d_efc_set(classOM *pOm);
int Dir_move(short *, short, short);
void Om_jnt_make_matrix(_JNT_WK *);

#define ABS(a) ((a) < 0.0f ? -(a) : (a))

static inline void om9d_adj_add(classOM *pOm)
{
    OM9D_FREE *pOf = (OM9D_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag == 0) {
        DAT_004c8ad0.add_cube_model((classWORK_CORE *)pOm, pOm->mpFree, pOm->mModel.mPos,
                                    pOm->mModel.mDir_y, pOf->mpData->mRad0, pOf->mpData->mRad1, 16, 0);
        pOf->mAdd_flag = 1;
    }
}

static inline void om9d_adj_remove(classOM *pOm)
{
    OM9D_FREE *pOf = (OM9D_FREE *)pOm->mOm_free;

    if (pOf->mAdd_flag) {
        DAT_004c8ad0.remove_add_model(pOm->mpFree);
        pOf->mAdd_flag = 0;
    }
}

void om9d_wait(classOM *pOm)
{
    OM9D_FREE *pOf = (OM9D_FREE *)pOm->mOm_free;
    classMODEL *pMod = &pOm->mModel;
    _JNT_WK *pJnt = &pMod->mpJnt[1];
    int flag = 0;

    if (pOm->mFree3) {
        int t = pOm->mFree3 * 60;
        if (pOm->mTimer0 < t) {
            pOm->mTimer0 = t;
        }
        pOm->mFree3 = 0;
    }
    switch (pOm->mRno3) {
    case 0:
        pMod->mAttribute &= ~8;
        if (pOm->mTimer0) {
            pOm->mRno3++;
            se_call_obj_door(6, (unsigned int)pOm);
            pOm->mTimer1 = 1;
            om9d_efc_set(pOm);
            pMod->mAttribute |= 8;
            om9d_adj_remove(pOm);
        }
        break;
    case 1:
        om9d_efc_set(pOm);
        if (ABS(pOf->mSpd - pJnt->mRot) <= ABS(pOf->mAcc)) {
            pJnt->mRot = pOf->mSpd;
            flag++;
        } else {
            pJnt->mRot += pOf->mAcc;
        }
        if (!Dir_move(&pOm->mModel.mDir_y, pOf->mDir, 2)) {
            flag++;
        }
        if (flag == 2) {
            pOm->mRno3++;
        }
        break;
    case 2:
        if (pOm->mTimer0) {
            pOm->mTimer0--;
            break;
        }
        pOm->mRno3++;
        pOm->mTimer1 = 1;
        se_call_obj_door(7, (unsigned int)pOm);
        break;
    case 3:
        om9d_efc_set(pOm);
        if (pOm->mTimer0) {
            pOm->mRno3 = 1;
            se_call_obj_door(6, (unsigned int)pOm);
            break;
        }
        if (ABS(pJnt->mRot) <= ABS(pOf->mAcc)) {
            pJnt->mRot = 0.0f;
            flag++;
        } else {
            pJnt->mRot -= pOf->mAcc;
        }
        if (!Dir_move(&pOm->mModel.mDir_y, pOm->m3a2, 2)) {
            flag++;
        }
        if (flag == 2) {
            pOm->mRno3 = 0;
            om9d_adj_add(pOm);
        }
        break;
    }
    Om_jnt_make_matrix(pMod->mpJnt);
    Om_jnt_make_matrix(&pMod->mpJnt[1]);
}

#endif
