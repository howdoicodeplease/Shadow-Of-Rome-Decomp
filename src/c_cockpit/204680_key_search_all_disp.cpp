// Recovered from c_cockpit.cpp: key_search_all_disp at 0x204680, 1184 bytes.
// key_search_all_disp

#ifndef RECOVERED_KEY_SEARCH_ALL_DISP_CPP
#define RECOVERED_KEY_SEARCH_ALL_DISP_CPP

#include "include/vu0.h"

class classADJ_SCR_MAN;
class classANM_SPR;
class classPRIM_OT;
class classSYSTEM;
class classWORK_MAN;

class classOM {
public:
    unsigned char mFlag;           // +0x0
    unsigned char _pad_1;
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;            // +0x90
    unsigned char _pad_a0[0x696 - 0xa0];
    unsigned char mItem_no;        // +0x696
    unsigned char mKey_flag;       // +0x697
};
typedef classOM classPLAYER;

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    classOM *pChar;
};

struct LINE_F2 {
    unsigned int mTag0;
    unsigned int mTag1;
    unsigned int mRgba;
    unsigned int _pad_c;
    unsigned int mXy0;
    unsigned int mZ0;
    unsigned int mXy1;
    unsigned int mZ1;
};

struct ITEM_TBL {
    unsigned int mFlag;
    unsigned int _pad_4;
};

extern int DAT_004e69e0;
extern WORK_MAN_LIST *DAT_004e6a00;
extern ITEM_TBL DAT_004bda04[];
extern classOM *DAT_004ff884;
extern classADJ_SCR_MAN *DAT_004bd8c0;
extern float DAT_004c8b40[4];
extern classANM_SPR DAT_00500aac;
extern classSYSTEM DAT_004ea140;
extern classPRIM_OT DAT_004f07f0;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int Vu0_rot_trans_pers_NClip(int *, float *, float *);
extern "C" int Adj_scr_line_check(classADJ_SCR_MAN *, unsigned int, float *, float *, void *, void *);
extern "C" int get_spr_gp_size(classANM_SPR *, int *, unsigned int, unsigned int, int);
extern "C" void * packet_malloc(classSYSTEM *, unsigned int);
extern "C" void entry(classPRIM_OT *, void *);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

unsigned char key_search_all_disp(void)
{
    WORK_MAN_LIST *pList;
    classOM *pOm;
    classPLAYER *pPl;
    int cnt;
    unsigned char i;
    sceVu0IVECTOR tmp;
    float div;
    unsigned int rgba;
    sceVu0IVECTOR size;
    unsigned int lx;
    unsigned int ly;
    unsigned int dlx;
    unsigned int dly;
    unsigned int total;
    sceVu0FVECTOR is_pos;
    sceVu0FVECTOR is_normal;
    sceVu0FVECTOR key_pos;
    LINE_F2 *pLine;

    pPl = get_pl_work_adr((classWORK_MAN *)&DAT_004e69e0, 0, 0);
    cnt = 0;
    if (!pPl) return 0;
    pList = DAT_004e6a00;
    while (pList) {
        pOm = pList->pChar;
        if ((pOm->mFlag & 4) && pOm->mKey_flag) {
            switch (pPl->mId & 0x10) {
            case 0:
                i = DAT_004bda04[pOm->mItem_no].mFlag & 1;
                break;
            case 16:
                i = (DAT_004bda04[pOm->mItem_no].mFlag >> 1) & 1;
                break;
            }
            if (i == 0) { pList = pList->next; continue; }
            if (pOm == DAT_004ff884) { pList = pList->next; continue; }
            switch (pOm->mItem_no) {
            case 17:
            case 18:
            case 21:
            case 22:
            case 23:
            case 26:
            case 24:
            case 28:
            case 133:
            case 134:
            case 135:
            case 136:
            case 137:
            case 138:
                break;
            default:
                { pList = pList->next; continue; }
            }
            if (!Vu0_rot_trans_pers_NClip(tmp, pOm->mPos, &div)) { pList = pList->next; continue; }
            Vu0CopyVector(key_pos, pOm->mPos);
            key_pos[1] += 13.0f;
            if (Adj_scr_line_check(DAT_004bd8c0, 15, key_pos, DAT_004c8b40, is_pos, is_normal)) { pList = pList->next; continue; }
            lx = tmp[0];
            ly = tmp[1] - 384;
            get_spr_gp_size(&DAT_00500aac, size, pOm->mItem_no, 0, -1);
            total = size[2];
            if (ly > 0x85c0) ly = 0x85c0;
            if (lx >= 0x8000) {
                if (lx < 0x8800) {
                    lx += (lx - 0x8000) * 32 / 2048 * 16;
                } else {
                    lx += 512;
                }
                lx -= total / 2 * 16;
                if (lx > (2304 - total) * 16) lx = (2304 - total) * 16;
                dly = ly + 96;
                dlx = lx + total / 2 * 16;
            } else {
                if (lx > 30720) {
                    lx -= (0x8000 - lx) * 32 / 2048 * 16;
                } else {
                    lx -= 512;
                }
                lx -= total / 2 * 16;
                if (lx < 28672) lx = 28672;
                dly = ly + 96;
                dlx = lx + total * 16 - total / 2 * 16;
            }
            pLine = (LINE_F2 *)packet_malloc(&DAT_004ea140, 32);
            if (!pLine) { pList = pList->next; continue; }
            pLine->mTag0 = 0x80000000;
            pLine->mTag1 = 0x2c180001;
            pLine->mXy0 = (tmp[0] & 0xffff) | (tmp[1] << 16);
            pLine->mZ0 = 0xfffffa;
            pLine->mXy1 = (dlx & 0xffff) | (dly << 16);
            pLine->mZ1 = 0xfffffa;
            pLine->mRgba = 0x807f7f7f;
            entry(&DAT_004f07f0, pLine);
            rgba = 0x7f7f7f;
            spr_gp_disp(&DAT_00500aac, pOm->mItem_no, 20, lx - 28672, (ly - 30976) * 2, 0xfffff9, 2, rgba | 0x7f000000, 256, 256, 0);
            cnt++;
        }
        pList = pList->next;
    }
    return cnt;
}

#endif
