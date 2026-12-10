// Recovered from ctrl13.cpp: ctrl13_init at 0x353b20, 480 bytes.
// ctrl13_init: hit/lockon setup; vector copy as struct{float v[4]} assignment (loads all then stores)

#ifndef RECOVERED_CTRL13_INIT_CPP
#define RECOVERED_CTRL13_INIT_CPP

class classOBJ_MODEL;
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

class classHIT {
public:
    void *init(classOBJ_MODEL *, int);
    void *hit_work_set(int, int, int, float (*)[4], float (*)[4], float, float, int, float);
};

class classLOCKON {
public:
    void *init(classOBJ_MODEL *, int);
    void *lockon_work_set(int, unsigned char, unsigned char, float (*)[4][4], float (*)[4], float);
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
    char pada0[900 - 0xa0];
    classHIT mHit;
    char pad385[0x390 - 0x385];
    classLOCKON mLockon;
    char pad391[0x3b0 - 0x391];
    FVEC mFree0;
};

extern classMODEL_DATA *DAT_004c45c0;
extern classMODEL_DATA *DAT_004c67e0;
extern unsigned int DAT_00472b20[];

void vert_color_ofs_chg_parts(MD_PARTS_WORK *, MOD_GROUP_TBL *, int, float, int);
void Se_kill(unsigned int, unsigned int);
void ctrl13_move(classCTRL *);

void ctrl13_init(classCTRL *pCtrl)
{
    int cnt;

    pCtrl->mRno0 = 1;
    pCtrl->mRno1 = 0;
    pCtrl->mRno2 = 0;
    pCtrl->mRno3 = 0;
    pCtrl->mFree0 = pCtrl->mPos;
    pCtrl->mFree0.v[1] = -110.0f;
    pCtrl->mHit.init((classOBJ_MODEL *)pCtrl, 1);
    pCtrl->mHit.hit_work_set(0, 9, (int)pCtrl, (float (*)[4])&pCtrl->mPos, (float (*)[4])&pCtrl->mPos, 25.0f, 25.0f, 1, 1.0f);
    pCtrl->mLockon.init((classOBJ_MODEL *)pCtrl, 1);
    pCtrl->mLockon.lockon_work_set(0, 1, 0, 0, (float (*)[4])&pCtrl->mFree0, 400.0f);
    for (cnt = 0; cnt < 4; cnt++) {
        vert_color_ofs_chg_parts(&DAT_004c45c0->mpParts[cnt], DAT_004c45c0->mpGroup[cnt].pTbl, 0, 0.0f, 0);
        vert_color_ofs_chg_parts(&DAT_004c45c0->mpParts[cnt], DAT_004c45c0->mpGroup[cnt].pTbl, 0, 0.0f, 1);
        vert_color_ofs_chg_parts(&DAT_004c67e0->mpParts[cnt], DAT_004c67e0->mpGroup[cnt].pTbl, 0, 0.0f, 0);
        vert_color_ofs_chg_parts(&DAT_004c67e0->mpParts[cnt], DAT_004c67e0->mpGroup[cnt].pTbl, 0, 0.0f, 1);
    }
    Se_kill(DAT_00472b20[pCtrl->mId], (unsigned int)pCtrl);
    ctrl13_move(pCtrl);
}

#endif
