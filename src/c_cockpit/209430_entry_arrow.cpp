// Recovered from c_cockpit.cpp: entry_arrow at 0x209430, 1104 bytes.
// entry_arrow

#ifndef RECOVERED_ENTRY_ARROW_CPP
#define RECOVERED_ENTRY_ARROW_CPP

#include "include/vu0.h"

class classWORK_MAN;

class classOBJ {
public:
    unsigned char _pad_0[8];
    unsigned char mRes_group;      // +0x8
    unsigned char mRes_id;         // +0x9
    unsigned char _pad_a[0x20 - 0xa];
    unsigned long mCondition;      // +0x20
    unsigned char _pad_28[0x30 - 0x28];
    sceVu0FVECTOR mOfs;            // +0x30
    unsigned char _pad_40[0x90 - 0x40];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0xe0 - 0xa0];
    sceVu0FMATRIX *mpWmat;         // +0xe0
    unsigned char _pad_e4[0x544 - 0xe4];
    classOBJ *mpWeapon;            // +0x544
    unsigned char _pad_548[0x6d0 - 0x548];
    short m6d0;                    // +0x6d0
};
typedef classOBJ classPLAYER;
typedef classOBJ classEMNPC_CORE;

struct ARROW_ENTRY {
    unsigned short mType;
    unsigned short _pad_2;
    int mParam;
    classOBJ *pObj;
    int _pad_c;
};

class classCOCKPIT {
public:
    unsigned char _pad_0[0x26c];
    ARROW_ENTRY mEntry[(0x4e0 - 0x26c) / 16];   // +0x26c
    unsigned char _pad_4dc[0x4e0 - 0x26c - (0x4e0 - 0x26c) / 16 * 16];
    sceVu0FVECTOR mPos;            // +0x4e0
    unsigned char _pad_4f0[0x4410 - 0x4f0];
    float mAlpha_rate;             // +0x4410
    void entry_arrow(int num, unsigned int icon_id, int number, unsigned char disp_flg);
};

struct PL_TBL {
    classPLAYER *pPl;
    int _pad[3];
};

extern int DAT_004e69e0;
extern unsigned int DAT_004ea170;
extern unsigned int DAT_004ea16c;
extern unsigned char **DAT_00432c40[];
extern signed char DAT_004ff879;
extern PL_TBL DAT_004ff884[];

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" void entry_arrow_icon(classCOCKPIT *, unsigned int, float *, unsigned char, int, float);

void classCOCKPIT::entry_arrow(int num, unsigned int icon_id, int number, unsigned char disp_flg)
{
    unsigned int alpha;
    sceVu0FVECTOR pos;
    classPLAYER *pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    unsigned char reduce_flg;
    classEMNPC_CORE *pEm;
    int jnt_no;

    if (DAT_004ea170 & 0x8000) return;
    if (DAT_004ea16c & 0x80000) return;
    if (!pPl) return;
    if ((pPl->mCondition & 0x80) && pPl->m6d0) return;
    if (!(pPl->mCondition & 0x8000000000000)) return;
    alpha = 0x7f000000;
    if (num == -1) {
        sceVu0CopyVector(pos, mPos);
        icon_id = 0xffff;
        pos[1] += 20.0f;
    } else {
        switch (mEntry[num].mType) {
        case 0:
            break;
        case 1:
            sceVu0CopyVector(pos, mEntry[num].pObj->mpWmat[0][3]);
            break;
        case 2:
            sceVu0CopyVector(pos, mEntry[num].pObj->mPos);
            break;
        case 4: {
            pEm = mEntry[num].pObj;
            jnt_no = DAT_00432c40[pEm->mRes_group][pEm->mRes_id][10];
            sceVu0CopyVector(pos, pEm->mpWmat[jnt_no][3]);
            pos[1] += 20.0f;
            break;
        }
        case 3:
            switch (mEntry[num].mParam >> 8) {
            case 11: {
                pEm = mEntry[num].pObj;
                jnt_no = DAT_00432c40[pEm->mRes_group][pEm->mRes_id][13];
                sceVu0CopyVector(pos, pEm->mpWmat[jnt_no][3]);
                break;
            }
            case 1:
                if ((mEntry[num].mParam & 0xff) == 5) {
                    sceVu0CopyVector(pos, mEntry[num].pObj->mPos);
                    break;
                }
            case 8:
            default:
                sceVu0CopyVector(pos, mEntry[num].pObj->mOfs);
                break;
            }
            break;
        case 6: {
            pEm = mEntry[num].pObj;
            sceVu0CopyVector(pos, pEm->mPos);
            break;
        }
        case 5: {
            pEm = mEntry[num].pObj;
            jnt_no = DAT_00432c40[pEm->mRes_group][pEm->mRes_id][11];
            sceVu0CopyVector(pos, pEm->mpWmat[jnt_no][3]);
            break;
        }
        case 7:
            sceVu0CopyVector(pos, DAT_004ff884[DAT_004ff879].pPl->mpWeapon->mpWmat[0][3]);
            break;
        }
    }
    pos[3] = 1.0f;
    if (disp_flg & 0x80) {
        reduce_flg = 128;
    } else {
        reduce_flg = 0;
    }
    if (disp_flg & 1) reduce_flg |= 0x20;
    entry_arrow_icon(this, icon_id, pos, reduce_flg, number, (float)alpha * mAlpha_rate);
}

#endif
