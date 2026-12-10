// Recovered from salvo_check_opt.cpp: Salvo_checkf3 at 0x3b1160, 1008 bytes.
// group3 clean C

#ifndef RECOVERED_SALVO_CHECKF3_CPP
#define RECOVERED_SALVO_CHECKF3_CPP

class classCHARACTER;

class classPLAYER {
public:
    unsigned char _pad_0[0x20];
    unsigned long m20;      // +0x20
    unsigned long m28;      // +0x28
    unsigned long m30;      // +0x30
    unsigned char _pad_38[0x58];
    float mPos[4];          // +0x90
};

class classSALVO_CHECK;

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x20];
    unsigned long m20;      // +0x20
    unsigned long m28;      // +0x28
    unsigned long m30;      // +0x30
    unsigned char _pad_38[0x58];
    float mPos[4];          // +0x90
    unsigned char _pad_a0[0x12];
    short mDir_y;           // +0xb2
};

class SALVO_CHECK_WORK {
public:
    char pad2[2];
    signed char m2;
    signed char m3;
    short m4;
    unsigned char _pad_6[2];
    classEMNPC_CORE *mpEm;  // +0x8
};

extern classPLAYER *DAT_004e6e60;
extern unsigned char DAT_0055fd00[];
extern float DAT_00484920[4];
extern float DAT_00484930[4];

extern "C" void Vu0_make_matrix_Y(float (*)[4], short);
extern "C" void sceVu0TransMatrix(float (*)[4], float (*)[4], float *);
extern "C" void sceVu0InversMatrix(float (*)[4], float (*)[4]);
extern "C" void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern "C" int Pr_atck_by_pl_check(classEMNPC_CORE *, unsigned long, int);
extern "C" int salvo_check_work_open(void *, int, classCHARACTER *);

static inline int area_check(classEMNPC_CORE *pM, float *pos, float *size)
{
    float v[4];
    float mat[4][4];
    float inv[4][4];
    float x;

    Vu0_make_matrix_Y(mat, pM->mDir_y);
    sceVu0TransMatrix(mat, mat, pM->mPos);
    sceVu0InversMatrix(inv, mat);
    sceVu0ApplyMatrix(v, inv, pos);
    x = v[0] < 0.0f ? -v[0] : v[0];
    if (x <= size[0] && v[2] <= size[2] && !(v[2] < 0.0f)) {
        return 1;
    }
    return 0;
}

int Salvo_checkf3(classSALVO_CHECK *pSalvo, SALVO_CHECK_WORK *pWork)
{
    classPLAYER *pPl = DAT_004e6e60;
    classEMNPC_CORE *pEm = pWork->mpEm;

    switch (pWork->m2) {
    case 0:
        if (!area_check(pEm, pPl->mPos, DAT_00484920)) {
            return 3;
        }
        pWork->m2++;
        pWork->m3 = 0;
        break;
    case 1:
        if (pPl->m20 & 0x2000) {
            pWork->m3 = 1;
        }
        if (pPl->m30 & 0x4fe) {
            return 3;
        }
        if (Pr_atck_by_pl_check(pEm, 1, 0) && !(pEm->m20 & 0x120000000UL) && pWork->m3 == 1) {
            if (!area_check(pEm, pPl->mPos, DAT_00484930)) {
                salvo_check_work_open(DAT_0055fd00, 7, 0);
                return 1;
            }
        }
        if (!(pEm->m30 & 0x4000000000000UL)) {
            if (area_check(pEm, pPl->mPos, DAT_00484930)) {
                return 3;
            }
            pWork->m2++;
            pWork->m4 = 120;
        }
        break;
    case 2:
        if (pPl->m30 & 0x4fe) {
            return 3;
        }
        if (Pr_atck_by_pl_check(pEm, 1, 0) && !(pEm->m20 & 0x120000000UL) && pWork->m3 == 1) {
            salvo_check_work_open(DAT_0055fd00, 7, 0);
            return 1;
        }
        if (--pWork->m4 < 0) {
            return 3;
        }
        break;
    }
    return 0;
}

#endif
