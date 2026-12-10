// Recovered from em43.cpp: em43_round_point at 0x365090, 1724 bytes.
// em43_round_point

#ifndef RECOVERED_EM43_ROUND_POINT_CPP
#define RECOVERED_EM43_ROUND_POINT_CPP

// em43_round_point at 0x365090, 1724 bytes.

#include "include/vu0.h"
#pragma inline_depth(8)

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x02
    unsigned char _pad_3[0x1a - 3];
    unsigned char mFree2;          // +0x1a
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *pNext;
    classEMNPC_CORE *pWork;
};

struct EM43_FREE {
    sceVu0FVECTOR target;          // +0x00
    classEMNPC_CORE *pParent;      // +0x10
    unsigned char pad1[0x18 - 0x14];
    float dist;                    // +0x18
    unsigned char pad2[0x24 - 0x1c];
    float base_height;             // +0x24
    unsigned char pad3[0x38 - 0x28];
    short atk_ban_timer;           // +0x38
    unsigned char pad4[0x40 - 0x3a];
    unsigned char m40;             // +0x40
    unsigned char pad5[0x60 - 0x41];
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x11];
    unsigned char mSub_type;       // +0x11
    unsigned char _pad_12[0x90 - 0x12];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char pad0d[0xb2 - 0xa0];
    short mDir_y;                  // +0xb2
    unsigned char pad1[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char pad220[0x270 - 0x220];
    short mTimer0;                 // +0x270
    short mTimer1;                 // +0x272
    unsigned char pad274[0x730 - 0x274];
    signed char mAdj_off_flag;     // +0x730
    unsigned char pad731[0x738 - 0x731];
    unsigned char mEmnpc_rno0;     // +0x738
    unsigned char mEmnpc_rno1;     // +0x739
    unsigned char mEmnpc_rno2;     // +0x73a
    unsigned char mEmnpc_rno3;     // +0x73b
    unsigned char pad73c[0x9a0 - 0x73c];
    signed char mEmnpc_free[96];   // +0x9a0
};

extern float DAT_004d3ab0[4][4];
extern sceVu0FVECTOR DAT_00472f50[];
extern WORK_MAN_LIST *DAT_004e69f0;
extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = \
    ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" unsigned int attr_get(classMOTION_SPLINE *, unsigned int);
extern "C" void weapon_equip(classEMNPC_EX *, int, int, int, int, int, int);
extern "C" float FUN_0011f840(float, float);
extern "C" void Dir_move_slowdown(short *, short, short, short);
extern "C" float sqrtf(float);

inline unsigned char bow_num_get(void)
{
    WORK_MAN_LIST *pList = DAT_004e69f0;
    unsigned char num = 0;
    while (pList) {
        if (pList->pWork->mId == 9) num++;
        pList = pList->pNext;
    }
    return num;
}

inline signed char point_search(classEMNPC_EX *pEm)
{
    sceVu0FVECTOR pos;
    signed char i;
    signed char no;

    for (i = 1; i < 5; i++) {
        no = i + pEm->mEmnpc_rno2;
        if (no > 4) no -= 5;
        Vu0CopyVectorMove(pos, DAT_00472f50[no]);
        pos[3] = 800.0f;
        if (Vu0ViewClipFlag(DAT_004d3ab0, pos) & 0xf0) return no;
    }
    return -1;
}

unsigned char em43_round_point(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR check_pos;
    EM43_FREE * pFree;
    classEMNPC_CORE * pParent;
    unsigned int attr;
    short tgt_dir;

    pParent = ((EM43_FREE *)pEm->mEmnpc_free)->pParent;
    pFree = (EM43_FREE *)pEm->mEmnpc_free;
    attr = attr_get(pEm->mpMotion_spline, 0);
    pEm->mAdj_off_flag |= 4;
    pFree->m40 = 7;
    switch (pEm->mEmnpc_rno1) {
    case 0:
        pEm->mpMotion_spline->set(2560, 80);
        pEm->mEmnpc_rno2 = RAND_STEP() % 5;
        pEm->mEmnpc_rno1++;
        pEm->mTimer0 = 0;
        pEm->mTimer1 = 0;
        break;
    default:
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mpMotion_spline->set(2560, 80);
            break;
        }
        if (pEm->mTimer1 == 0) {
            if (pFree->atk_ban_timer == 0 && pEm->mPos[1] < pFree->base_height + 290.0f) {
                sceVu0CopyVector(check_pos, pEm->mPos);
                check_pos[3] = 800.0f;
                if (Vu0ViewClipFlag(DAT_004d3ab0, check_pos) & 0xf0) {
                    pEm->mpMotion_spline->set(2576, 80);
                    if (pParent) {
                        if ((pParent->mFree2 & 2) && pEm->mSub_type == 2) {
                            weapon_equip(pEm, 218, 0, 0, 1, 0, -1);
                            pParent->mFree2 &= ~2;
                        } else if (RAND_STEP() % 3) {
                            if (bow_num_get() > 6)
                                weapon_equip(pEm, 7, 0, 0, 0, 0, -1);
                            else
                                weapon_equip(pEm, 9, 0, 0, 0, 0, -1);
                        } else {
                            weapon_equip(pEm, 7, 0, 0, 0, 0, -1);
                        }
                        return 1;
                    }
                    if (bow_num_get() > 6) {
                        weapon_equip(pEm, 9, 0, 0, 0, 0, -1);
                        return 1;
                    }
                }
            }
            pEm->mTimer1 = 10;
        }
        if (pEm->mTimer0 == 0) {
            sceVu0CopyVector(pFree->target, DAT_00472f50[(unsigned char)pEm->mEmnpc_rno2]);
            if (!pFree->atk_ban_timer)
                pFree->target[1] = pFree->base_height + 280.0f;
            pFree->dist = sqrtf((pFree->target[2] - pEm->mPos[2]) * (pFree->target[2] - pEm->mPos[2]) +
                                (pFree->target[0] - pEm->mPos[0]) * (pFree->target[0] - pEm->mPos[0]));
            if (pFree->dist < 200.0f) {
                int flag = 0;
                if (pParent && (pParent->mFree2 & 2) && pEm->mSub_type == 2) flag = 1;
                if (flag) {
                    flag = point_search(pEm);
                    if (flag >= 0) {
                        pEm->mEmnpc_rno2 = flag;
                        flag = 0;
                    } else {
                        flag = 1;
                    }
                } else {
                    flag = 1;
                }
                if (flag) {
                    pEm->mEmnpc_rno2 += (unsigned char)(RAND_STEP() % 4 + 1);
                    if (pEm->mEmnpc_rno2 > 4) pEm->mEmnpc_rno2 -= 4;
                }
            }
            pEm->mTimer0 = RAND_STEP() % 5 + 3;
            pEm->mTimer1 = pEm->mTimer0 - 3;
        } else {
            pEm->mTimer0--;
        }
        tgt_dir = (short)(FUN_0011f840(pFree->target[0] - pEm->mPos[0], pFree->target[2] - pEm->mPos[2]) * 651.8986f);
        tgt_dir &= 0xfff;
        Dir_move_slowdown(&pEm->mDir_y, tgt_dir, 3, 20);
        break;
    }
    return 0;
}

#endif
