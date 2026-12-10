// Recovered from om80.cpp: om80_door_open_check at 0x299400, 1868 bytes.
// fable2 clean C

// Recovered from om80.cpp: om80_door_open_check at 0x299400, 1868 bytes.
// Decides whether the player's check on a door opens it: scenario flag
// doors, locked and barred doors (with their messages), one-way doors that
// only open from one side, and key doors that need the matching item.
// Returns 1 when the door may open.

#ifndef RECOVERED_OM80_DOOR_OPEN_CHECK_CPP
#define RECOVERED_OM80_DOOR_OPEN_CHECK_CPP

#include "include/vu0.h"

class classMESSAGE;
class classWORLD_ROUTE;

class classOBJ_MODEL {
public:
    unsigned char _pad_0[0x90];
    float mPos_x;                  // +0x90
    float mPos_y;
    float mPos_z;                  // +0x98
};

class classMODEL {
public:
    unsigned int mAttribute;
    unsigned char _pad_4[0x40 - 4];
    float mPos_x;                  // +0x40
    float mPos_y;
    float mPos_z;                  // +0x48
    float mPos_w;
    unsigned char _pad_50[0x62 - 0x50];
    short mDir_y;                  // +0x62
    unsigned char _pad_64[0x94 - 0x64];
};

struct OM80_FREE {
    void *mpHeap;
    void *mpAtr;
    unsigned char _pad_8[8];
    short mDir;
    short mTimer;
    unsigned int mFlag;            // +0x14
};

struct OM80_DATA {
    sceVu0FVECTOR v[8];
};

class classOM {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
    unsigned char _pad_3[0x19 - 3];
    unsigned char mFlag_no;        // +0x19
    unsigned char mArea_no;        // +0x1a
    unsigned char _pad_1b[0x50 - 0x1b];
    classMODEL mModel;             // +0x50
    unsigned char _pad_e4[0x5a0 - 0xe4];
    unsigned char mCheck_model_no; // +0x5a0
    unsigned char mCheck_kind_no;  // +0x5a1
    unsigned short mCheck_item_id; // +0x5a2
    classOBJ_MODEL *mpCheck_obj;   // +0x5a4
    unsigned short mCheck_need_item[4]; // +0x5a8
    unsigned char _pad_5b0[0x780 - 0x5b0];
    unsigned char mOm_free[32];    // +0x780
};

extern classMESSAGE DAT_004f0830;
extern classWORLD_ROUTE DAT_00526f50;
extern unsigned int DAT_00552230[];
extern unsigned int DAT_00552258[];
extern int DAT_00459e70[];
extern OM80_DATA DAT_0045a300[];
extern int DAT_0045a144[];
extern int DAT_0045a148[];
extern unsigned char DAT_0055140f;

extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" int area_rect_suspend_set(classWORLD_ROUTE *, int, int, void *, float *, float *);
extern "C" short Dir_get(float, float, float, float);
extern "C" int Dir_diff_get(int, int);
extern "C" void Call_Keyopen_SE(void);
extern "C" int Item_mess_queue(unsigned char, unsigned int, unsigned int);

inline unsigned int flag_ck(unsigned int *tbl, unsigned int no)
{
    unsigned int *p = &tbl[no >> 5];
    return *p & (1 << (no & 31));
}

inline void flag_on(unsigned int *tbl, unsigned int no)
{
    tbl[no >> 5] |= 1 << (no & 31);
}

inline void open_flag_on(unsigned int no)
{
    if (no != 0) {
        flag_on(DAT_00552258, (unsigned char)no * 2 + 1);
    }
}

#define DATA(p) (DAT_0045a300[DAT_00459e70[(p)->mId]].v)
#define MESS(no, type) queue(&DAT_004f0830, no, DAT_0055140f ? 3 : 0, type)
#define RECT_OPEN(p) area_rect_suspend_set(&DAT_00526f50, 0, -1, (char *)(p) + 0x60, DATA(p)[6], DATA(p)[7])

int om80_door_open_check(classOM *pOm)
{
    OM80_FREE *pOf;
    classOBJ_MODEL *pObj2;
    classMODEL *pMod;
    int dir;
    int result;
    int key;

    pOf = (OM80_FREE *)pOm->mOm_free;
    pMod = &pOm->mModel;
    key = DAT_0045a148[(pOm->mArea_no & 0x7f) * 4];
    if (key != 0 && !(pOf->mFlag & 0x2000) && !(pOf->mFlag & 0x8000)) {
        if (flag_ck(DAT_00552230, key)) {
            pOf->mFlag |= 4;
            return 1;
        }
    } else if (pOm->mCheck_kind_no & 3) {
        if (!(pOf->mFlag & 4)) {
            if (pOf->mFlag & 2) {
                if (pOm->mCheck_model_no & 3) {
                    if (pOf->mFlag & 1) {
                        MESS(721, 0);
                    } else {
                        MESS(720, 0);
                    }
                }
            } else if ((pOf->mFlag & 0x4000) && (pOm->mCheck_model_no & 1)) {
                MESS(720, 0);
            } else if (pOf->mFlag & 0x2000) {
                if (flag_ck(DAT_00552230, key)) {
                    RECT_OPEN(pOm);
                    return 1;
                }
                if (pOm->mCheck_model_no & 3) {
                    MESS(729, 0);
                }
            } else {
                result = 0;
                if (pOf->mFlag & 0x80) {
                    if (flag_ck(DAT_00552258, pOm->mFlag_no * 2 + 1)) {
                        return 1;
                    }
                    pObj2 = pOm->mpCheck_obj;
                    if (pObj2 == 0) {
                        return 0;
                    }
                    dir = Dir_get(pMod->mPos_x, pMod->mPos_z, pObj2->mPos_x, pObj2->mPos_z);
                    dir = Dir_diff_get(pMod->mDir_y + 1024, (short)dir);
                    if (dir < 0) {
                        if (!(pOf->mFlag & 0x100)) {
                            if (pOm->mCheck_model_no & 3) {
                                MESS(732, 0);
                            }
                            result = 1;
                        }
                    } else {
                        if (pOf->mFlag & 0x100) {
                            if (pOm->mCheck_model_no & 3) {
                                MESS(732, 0);
                            }
                            result = 1;
                        }
                    }
                    if (DAT_0045a144[(pOm->mArea_no & 0x7f) * 4] == 0 && result != 0) {
                        open_flag_on(pOm->mFlag_no);
                        RECT_OPEN(pOm);
                        if (pOm->mCheck_model_no & 3) {
                            MESS(732, 0);
                        }
                        Call_Keyopen_SE();
                        return 1;
                    }
                    if (result == 0) {
                        if (pOm->mCheck_model_no & 3) {
                            MESS(725, 0);
                        }
                        return 0;
                    }
                    open_flag_on(pOm->mFlag_no);
                }
                key = DAT_0045a144[(pOm->mArea_no & 0x7f) * 4];
                if (key != 0 && !flag_ck(DAT_00552258, pOm->mFlag_no * 2 + 1)) {
                    if (pOm->mCheck_item_id != key) {
                        if (pOm->mCheck_model_no & 3) {
                            MESS(726, 2);
                            MESS(DAT_0045a144[(pOm->mArea_no & 0x7f) * 4], 2);
                            if (pOf->mFlag & 1) {
                                MESS(728, 0);
                            } else {
                                MESS(727, 0);
                            }
                        }
                    } else {
                        if (pOm->mCheck_model_no & 3) {
                            Item_mess_queue(key, 1, 1);
                            Call_Keyopen_SE();
                            open_flag_on(pOm->mFlag_no);
                        }
                        pOm->mCheck_need_item[0] = 0;
                        RECT_OPEN(pOm);
                        return 1;
                    }
                } else {
                    return 1;
                }
            }
        }
    }
    return 0;
}

#endif
