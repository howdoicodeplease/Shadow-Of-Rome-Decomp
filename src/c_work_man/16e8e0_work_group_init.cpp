// Recovered from c_work_man.cpp: work_group_init at 0x16e8e0, 424 bytes.
// group3 clean C

#ifndef RECOVERED_WORK_GROUP_INIT_CPP
#define RECOVERED_WORK_GROUP_INIT_CPP

// classWORK_MAN::work_group_init at 0x16e8e0.

struct WORK_INIT_TBL {
    unsigned char m0;
    unsigned char mType;            // +0x1
    unsigned char _pad_2[10];
    float mPos[3];                  // +0xc
    short mDir;                     // +0x18
};

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[16];
    short mRot[4];                  // +0xb0
    unsigned char _pad_b8[0x384 - 0xb8];
    int m384;                       // +0x384
    unsigned char _pad_388[0x390 - 0x388];
    float mPos_b[4];                // +0x390
    short mRot_b[4];                // +0x3a0
    unsigned char _pad_3a8[0x3c0 - 0x3a8];
    float mPos_c[4];                // +0x3c0
    short mRot_c[4];                // +0x3d0
    unsigned char _pad_3d8[0x450 - 0x3d8];
    unsigned char m450;             // +0x450
    unsigned char m451;             // +0x451
    unsigned char _pad_452[0x690 - 0x452];
    int m690;                       // +0x690
};

class classWORK_MAN {
public:
    void work_group_init(classOBJ_MODEL *pObj, WORK_INIT_TBL *pTbl);
};

void classWORK_MAN::work_group_init(classOBJ_MODEL *pObj, WORK_INIT_TBL *pTbl)
{
    switch (pTbl->mType) {
    case 0:
        pObj->mPos_b[0] = pTbl->mPos[0];
        pObj->mPos_b[1] = pTbl->mPos[1];
        pObj->mPos_b[2] = pTbl->mPos[2];
        pObj->mPos_b[3] = 1.0f;
        pObj->mRot_b[0] = 0;
        pObj->mRot_b[1] = pTbl->mDir;
        pObj->mRot_b[2] = 0;
        break;
    case 2:
        pObj->mPos_b[0] = pTbl->mPos[0];
        pObj->mPos_b[1] = pTbl->mPos[1];
        pObj->mPos_b[2] = pTbl->mPos[2];
        pObj->mPos_b[3] = 1.0f;
        pObj->mRot_b[0] = 0;
        pObj->mRot_b[1] = pTbl->mDir;
        pObj->mRot_b[2] = 0;
        pObj->m450 = 1;
        pObj->m451 = 1;
        break;
    case 1:
        pObj->mPos_b[0] = pTbl->mPos[0];
        pObj->mPos_b[1] = pTbl->mPos[1];
        pObj->mPos_b[2] = pTbl->mPos[2];
        pObj->mPos_b[3] = 1.0f;
        pObj->mRot_b[0] = 0;
        pObj->mRot_b[1] = pTbl->mDir;
        pObj->mRot_b[2] = 0;
        break;
    case 3:
        break;
    case 4:
        pObj->mPos_c[0] = pTbl->mPos[0];
        pObj->mPos_c[1] = pTbl->mPos[1];
        pObj->mPos_c[2] = pTbl->mPos[2];
        pObj->mPos_c[3] = 1.0f;
        pObj->mRot_c[0] = 0;
        pObj->mRot_c[1] = pTbl->mDir;
        pObj->mRot_c[2] = 0;
        pObj->m384 = 0;
        break;
    case 8:
        pObj->mPos_b[0] = pTbl->mPos[0];
        pObj->mPos_b[1] = pTbl->mPos[1];
        pObj->mPos_b[2] = pTbl->mPos[2];
        pObj->mPos_b[3] = 1.0f;
        pObj->mRot_b[0] = 0;
        pObj->mRot_b[1] = pTbl->mDir;
        pObj->mRot_b[2] = 0;
        pObj->m690 = 0;
        break;
    case 12:
        pObj->mPos[0] = pTbl->mPos[0];
        pObj->mPos[1] = pTbl->mPos[1];
        pObj->mPos[2] = pTbl->mPos[2];
        pObj->mPos[3] = 1.0f;
        pObj->mRot[0] = 0;
        pObj->mRot[1] = pTbl->mDir;
        pObj->mRot[2] = 0;
        break;
    }
}

#endif
