// Recovered from c_adj_obj.cpp: Obj_adjust at 0x171560, 1380 bytes.
// clean C; the six list walks are one ADJUST_LIST macro; the entry check must be written with !

// Obj_adjust at 0x171560 (c_adj_obj.cpp)
// Pushes pAdj_main out of every other adjustable object: clears the work
// hit flags, then walks the player, npc, enemy, object, weapon and control
// lists, records the first hit object of each kind, marks the other object
// with this object's hit group and remembers the parent by kind.  Returns
// the hit kinds as bits (also or-ed into mAdj_flag).

#ifndef RECOVERED_OBJ_ADJUST_CPP
#define RECOVERED_OBJ_ADJUST_CPP

class classOBJ_MODEL {
public:
    unsigned char mGroup;           // +0x0
    unsigned char mType;            // +0x1
};

struct ADJ_OBJ_WORK {
    unsigned char _pad_0[2];
    unsigned char mHit;             // +0x2
    unsigned char _pad_3[160 - 3];
};

class classADJ_OBJ {
public:
    signed char mWork_num;
    signed char mEntry_num;
    unsigned char _pad31_2[2];
    ADJ_OBJ_WORK *mpWork_adr;
    classOBJ_MODEL *mpParent;
    unsigned int mAttr;
    unsigned int mAttr_old;
    unsigned short mAdj_flag;
    unsigned short mAdj_flag_old;
    signed char mPushed_flag;
    signed char reserved[3];
    void *mpPlayer_adr;
    void *mpNpc_adr;
    void *mpEnemy_adr;
    void *mpOm_adr;
    void *mpWep_adr;
    void *mpCtrl_adr;
    void work_pos_set();
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;
    classOBJ_MODEL *mpWork;
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *mpList_tag[16];
};

extern classWORK_MAN Work_man;
extern unsigned int DAT_0042bcb0[];

classADJ_OBJ *enable_check(classADJ_OBJ *pAdj, classOBJ_MODEL *pObj);
int adjust_main(classADJ_OBJ *pAdj_main, classADJ_OBJ *pAdj_other, unsigned int opt_flag);

#define ADJUST_LIST(no, adr, bit)                                               \
    for (pList = Work_man.mpList_tag[no]; pList; pList = pList->mpNext) {      \
        pOther = pList->mpWork;                                                 \
        if ((pAdj_other = enable_check(pAdj_main, pOther)) != 0 &&             \
            adjust_main(pAdj_main, pAdj_other, opt_flag)) {                     \
            pAdj_main->adr = pOther;                                            \
            pAdj_other->mAdj_flag |= hit_group;                                 \
            hit_info |= bit;                                                    \
            switch (pParent->mType) {                                           \
            case 0:                                                             \
                pAdj_other->mpPlayer_adr = pParent;                             \
                break;                                                          \
            case 1:                                                             \
                pAdj_other->mpNpc_adr = pParent;                                \
                break;                                                          \
            case 2:                                                             \
                pAdj_other->mpEnemy_adr = pParent;                              \
                break;                                                          \
            case 8:                                                             \
                pAdj_other->mpOm_adr = pParent;                                 \
                break;                                                          \
            }                                                                   \
        }                                                                       \
    }

int Obj_adjust(classADJ_OBJ *pAdj_main, unsigned int opt_flag)
{
    WORK_MAN_LIST *pList;
    classOBJ_MODEL *pParent;
    classADJ_OBJ *pAdj_other;
    classOBJ_MODEL *pOther;
    unsigned int hit_info;
    unsigned int hit_group;
    int i;

    pParent = pAdj_main->mpParent;
    if (!pAdj_main->mEntry_num || !pAdj_main->mpWork_adr)
        return 0;
    for (i = 0; i < pAdj_main->mEntry_num; i++)
        pAdj_main->mpWork_adr[i].mHit = 0;
    if (pAdj_main->mAttr & 1)
        return 0;
    pAdj_main->work_pos_set();
    hit_group = DAT_0042bcb0[pParent->mType];
    hit_info = 0;
    if (!(pAdj_main->mAttr & 0x800)) {
        ADJUST_LIST(0, mpPlayer_adr, 1)
    }
    ADJUST_LIST(1, mpNpc_adr, 2)
    ADJUST_LIST(2, mpEnemy_adr, 4)
    ADJUST_LIST(8, mpOm_adr, 8)
    ADJUST_LIST(4, mpWep_adr, 0x40)
    ADJUST_LIST(12, mpCtrl_adr, 0x20)
    pAdj_main->mAdj_flag |= hit_info;
    return hit_info;
}

#endif
