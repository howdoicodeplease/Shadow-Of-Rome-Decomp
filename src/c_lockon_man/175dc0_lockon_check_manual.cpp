// Recovered from c_lockon_man.cpp: lockon_check_manual at 0x175dc0, 2436 bytes.
// classLOCKON_MAN::lockon_check_manual, clean C

// Recovered from c_lockon_man.cpp: lockon_check_manual at 0x175dc0, 2436 bytes.
// small: clean C

#ifndef RECOVERED_LOCKON_CHECK_MANUAL_CPP
#define RECOVERED_LOCKON_CHECK_MANUAL_CPP

#include "include/vu0.h"

class classPAD;
class classPLAYER;
class classADJ_SCR_MAN;

class classOBJ_MODEL {
public:
    unsigned char mAttr;                // +0x0
    unsigned char mType;                // +0x1
    unsigned char _pad_2[0x30 - 2];
    unsigned long mCondition;           // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                      // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                       // +0xb2
    unsigned char _pad_b4[0x300 - 0xb4];
    float mHeight;                      // +0x300
    unsigned char _pad_304[0x450 - 0x304];
    unsigned char mLock_group;          // +0x450
    unsigned char _pad_451;
    unsigned char mLock_mask;           // +0x452
    unsigned char _pad_453[0x6c2 - 0x453];
    unsigned char mPad_no;              // +0x6c2
    unsigned char _pad_6c3[0x710 - 0x6c3];
    sceVu0FVECTOR mLock_pos;            // +0x710
    signed char mLock_work;             // +0x720
    unsigned char _pad_721;
    signed char mLock_work_sv;          // +0x722
    unsigned char mLock_keep;           // +0x723
    unsigned short mLock_timer;         // +0x724
    short mLock_ang;                    // +0x726
};

class LOCKON_WORK {
public:
    unsigned char _pad_0;
    signed char mWork_no;               // +0x1
    unsigned char mFlag;                // +0x2
    unsigned char mPrio;                // +0x3
    classOBJ_MODEL *mpModel;            // +0x4
    unsigned char _pad_8[0x10 - 0x8];
    sceVu0FVECTOR mPos;                 // +0x10
    unsigned char _pad_20[0x10];
    float mRange;                       // +0x30
};

class LOCKON_WORK_QUE {
public:
    void *pRel_lockon_class;
    LOCKON_WORK *pLockon_work;
};

class classLOCKON_MAN {
public:
    signed char mQue_entry_num[2];
    signed char mRead_que_no;
    signed char mSystem_cnt;
    signed char mSearch_parts_no;
    signed char reserved[3];
    LOCKON_WORK_QUE mLockon_work_que[2][64];
    classADJ_SCR_MAN *mpAdj;            // +0x408
    unsigned int mAdj_attr;             // +0x40c
    classOBJ_MODEL *lockon_check_manual(classOBJ_MODEL *pObj0, classOBJ_MODEL *pObj1);
};

extern classPAD DAT_004bc400;
extern short DAT_004c8b62;
extern short DAT_0052330a;

extern "C" void analog_cross_get(classPAD *, int, int, short *, short *, short);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" float Vu0_vector_length(float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);

#define flag_ck(f,m) ((f) & (m))

#define ABS(x) ((x) < 0 ? -(x) : (x))

classOBJ_MODEL *classLOCKON_MAN::lockon_check_manual(classOBJ_MODEL *pObj0, classOBJ_MODEL *pObj1)
{
    LOCKON_WORK_QUE *pQue;
    LOCKON_WORK *pLock;
    classOBJ_MODEL *pObj2;
    sceVu0FVECTOR fpos0;
    sceVu0FVECTOR fpos1;
    sceVu0FVECTOR length;
    float dist;
    int cnt0;
    int cnt1;
    int mode;
    short analog_x;
    short analog_y;
    int flag;

    pObj2 = 0;
    if (mQue_entry_num[mRead_que_no] == 0) {
        pObj0->mLock_keep = 0;
        pObj0->mLock_timer = 0;
        return 0;
    }
    pQue = mLockon_work_que[mRead_que_no];
    analog_cross_get(&DAT_004bc400, pObj0->mPad_no, 1, &analog_x, &analog_y, 64);
    fpos0[0] = pObj0->mPos[0];
    fpos0[1] = pObj0->mPos[1] + 0.95f * pObj0->mHeight;
    fpos0[2] = pObj0->mPos[2];
    fpos0[3] = 1.0f;
    if (ABS(analog_x) < 31 && ABS(analog_y) < 31) {
        classOBJ_MODEL *pObj_sv[16];
        float pos_sv[16][4];
        int work_no[16];
        int prio_sv[16];
        short ang_sv[16];
        int prio;
        short ang;

        pObj0->mLock_keep = 0;
        pObj0->mLock_timer = 0;
        for (cnt0 = 0; cnt0 < 16; cnt0++) {
            pObj_sv[cnt0] = 0;
            prio_sv[cnt0] = 3;
            ang_sv[cnt0] = 2048;
        }
        for (cnt0 = 0; cnt0 < mQue_entry_num[mRead_que_no]; cnt0++, pQue++) {
            if (!pQue->pRel_lockon_class) continue;
            if (!(pLock = pQue->pLockon_work)) continue;
            if (!(pLock->mFlag & 1)) continue;
            if (pObj0 == pLock->mpModel) continue;
            switch (pLock->mpModel->mType) {
            case 0:
            case 2:
            case 1:
                if (!(pObj0->mLock_mask & (1 << pLock->mpModel->mLock_group))) continue;
            }
            if (pObj1 && pObj1 == pLock->mpModel && pObj0->mLock_work == pLock->mWork_no) {
                sceVu0CopyVector(fpos1, pLock->mPos);
                if (!flag_ck(pLock->mFlag, 0x10) ||
                    !Adj_scr_line_check(mpAdj, mAdj_attr | 9, fpos0, fpos1, 0, 0)) {
                    sceVu0CopyVector(pObj0->mLock_pos, fpos1);
                    return pObj1;
                }
            }
            sceVu0SubVector(length, fpos0, pLock->mPos);
            if (ABS(length[1]) > 200.0f) {
                length[1] *= 2.0f;
            } else {
                length[1] = 0.0f;
            }
            dist = Vu0_vector_length(length);
            mode = (int)(dist / 100.0f);
            if (mode > 15) mode = 15;
            ang = ABS(Dir_diff_get(pObj0->mDir_y, Dir_get(fpos0[0], fpos0[2], pLock->mPos[0], pLock->mPos[2])));
            prio = pLock->mPrio;
            if (pLock->mpModel->mCondition & 8) prio++;
            if (prio > prio_sv[mode]) continue;
            if (ang > ang_sv[mode]) continue;
            if (!(dist < pLock->mRange)) continue;
            flag = 0;
            for (cnt1 = 0; cnt1 < mode; cnt1++) {
                if (pObj_sv[cnt1]) {
                    flag = 1;
                    break;
                }
            }
            if (flag) continue;
            Vu0CopyVectorMoveI(fpos1, pLock->mPos);
            if (Adj_scr_line_check(mpAdj, mAdj_attr | 9, fpos0, fpos1, 0, 0)) continue;
            Vu0CopyVectorMoveI(pos_sv[mode], fpos1);
            prio_sv[mode] = prio;
            work_no[mode] = pLock->mWork_no;
            ang_sv[mode] = ang;
            pObj_sv[mode] = pLock->mpModel;
        }
        for (cnt0 = 0; cnt0 < 16; cnt0++) {
            if (pObj_sv[cnt0]) {
                pObj2 = pObj_sv[cnt0];
                pObj0->mLock_work_sv = work_no[cnt0];
                sceVu0CopyVector(pObj0->mLock_pos, pos_sv[cnt0]);
                break;
            }
        }
    } else {
        int ang0;
        int ang1;
        int ang2;
        int work_no;
        sceVu0FVECTOR pos_sv;

        ang2 = DAT_0052330a;
        ang0 = 2048;
        ang1 = DAT_004c8b62 + Dir_get(0.0f, 0.0f, (float)analog_x, (float)analog_y) - (short)ang2;
        if (pObj0->mLock_timer) {
            pObj0->mLock_timer--;
        } else {
            pObj0->mLock_keep = 0;
        }
        if (pObj0->mLock_keep && pObj1 && !(pObj1->mCondition & (20UL << 32))) {
            for (cnt0 = 0; cnt0 < mQue_entry_num[mRead_que_no]; cnt0++, pQue++) {
                if (!pQue->pRel_lockon_class) continue;
                if (!(pLock = pQue->pLockon_work)) continue;
                if (!(pLock->mFlag & 1)) continue;
                if (pObj1 != pLock->mpModel) continue;
                if (pObj0->mLock_work != pLock->mWork_no) continue;
                Vu0CopyVectorMoveI(fpos1, pLock->mPos);
                if (!flag_ck(pLock->mFlag, 0x10) ||
                    !Adj_scr_line_check(mpAdj, mAdj_attr | 9, fpos0, fpos1, 0, 0)) {
                    Vu0CopyVectorMoveI(pObj0->mLock_pos, fpos1);
                }
            }
            return pObj1;
        }
        pObj0->mLock_ang = ang1;
        for (cnt0 = 0; cnt0 < mQue_entry_num[mRead_que_no]; cnt0++, pQue++) {
            if (!pQue->pRel_lockon_class) continue;
            if (!(pLock = pQue->pLockon_work)) continue;
            if (!(pLock->mFlag & 1)) continue;
            if (pObj0 == pLock->mpModel) continue;
            switch (pLock->mpModel->mType) {
            case 0:
            case 2:
            case 1:
                if (!(pObj0->mLock_mask & (1 << pLock->mpModel->mLock_group))) continue;
            }
            sceVu0SubVector(length, fpos0, pLock->mPos);
            if (ABS(length[1]) > 200.0f) {
                length[1] *= 2.0f;
            } else {
                length[1] = 0.0f;
            }
            dist = Vu0_vector_length(length);
            ang2 = Dir_diff_get(ang1, Dir_get(fpos0[0], fpos0[2], pLock->mPos[0], pLock->mPos[2]));
            int prio = 0; if (pLock->mpModel->mCondition & 8) prio++;
            if (ABS(ang0) > ABS(ang2) && dist < pLock->mRange) {
                Vu0CopyVectorMoveI(fpos1, pLock->mPos);
                if (!Adj_scr_line_check(mpAdj, mAdj_attr | 9, fpos0, fpos1, 0, 0)) {
                    ang0 = ang2;
                    Vu0CopyVectorMoveI(pos_sv, fpos1);
                    work_no = pLock->mWork_no;
                    pObj2 = pLock->mpModel;
                }
            }
        }
        if (pObj2) {
            sceVu0CopyVector(pObj0->mLock_pos, pos_sv);
            pObj0->mLock_work_sv = work_no;
            pObj0->mLock_keep = 1;
            pObj0->mLock_timer = 60;
        } else {
            pObj2 = pObj1;
        }
    }
    return pObj2;
}

#endif
