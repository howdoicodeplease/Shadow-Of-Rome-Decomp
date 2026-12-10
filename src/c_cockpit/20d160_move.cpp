// Recovered from c_cockpit.cpp: move at 0x20d160, 2584 bytes.
// move__12classCOCKPITFv

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// classCOCKPIT::move at 0x20d160 (c_cockpit.cpp)

#ifndef RECOVERED_COCKPIT_MOVE_CPP
#define RECOVERED_COCKPIT_MOVE_CPP

class classANM_SPR;

struct GAUGE_PARAM {
    unsigned char mType;
};

class classGAUGE {
public:
    GAUGE_PARAM * mpParam;          // +0x00
    unsigned char _pad_4[4];
    unsigned char mFlag;            // +0x08
    unsigned char _pad_9[0x7a - 9];
    unsigned char mKind;            // +0x7a
    unsigned char _pad_7b[0x88 - 0x7b];
    unsigned int move00_normal_gauge(int);
    unsigned int move01_inc_repeat_gauge(int);
    unsigned int move02_dec_repeat_gauge(int);
    void move_weapon_background(void);
};

class classEMNPC_CORE;

struct EMNPC_SUB {
    unsigned char _pad_0[0x1c];
    classEMNPC_CORE * mpBros;       // +0x1c
};

class classEMNPC_CORE {
public:
    unsigned char mFlag;            // +0x00
    unsigned char _pad_1;
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x11 - 3];
    unsigned char mSub_id;          // +0x11
    unsigned char _pad_12[0x380 - 0x12];
    short mHp;                      // +0x380
    short mHp_max;                  // +0x382
    unsigned char _pad_384[0x9a0 - 0x384];
    EMNPC_SUB mSub;                 // +0x9a0
};
typedef classEMNPC_CORE classPLAYER;

struct WORK_MAN_LIST {
    WORK_MAN_LIST * next;
    classEMNPC_CORE * pWork;
};

class classWORK_MAN {
public:
    unsigned char _pad_0[4];
    WORK_MAN_LIST * mpEm_list;      // +0x04
    WORK_MAN_LIST * mpNpc_list;     // +0x08
};

class classITEM_DISP {
public:
    unsigned char _pad_0[0x2c];
    unsigned char move(void);
};

class classCOCKPIT {
public:
    classITEM_DISP mItem_disp;      // +0x00
    unsigned char _pad_2c[0x2bc - 0x2c];
    classGAUGE mGauge[4];           // +0x2bc
    unsigned char _pad_4dc[0x440c - 0x4dc];
    unsigned short m440c;           // +0x440c
    void move(void);
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004ea16c;
extern unsigned int DAT_004ea170;
extern classANM_SPR DAT_004ffb00;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" int spr_gp_disp(classANM_SPR *, unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);

void Suspicion_vibrate(void);

static inline classEMNPC_CORE * npc_search(WORK_MAN_LIST * pList, unsigned char id)
{
    for (; pList; pList = pList->next) {
        if (pList->pWork->mId == id) {
            return pList->pWork;
        }
    }
    return 0;
}

static inline classEMNPC_CORE * npc_search_sub(WORK_MAN_LIST * pList, unsigned char id, unsigned char sub)
{
    for (; pList; pList = pList->next) {
        if (pList->pWork->mId == id && pList->pWork->mSub_id == sub) {
            return pList->pWork;
        }
    }
    return 0;
}

static inline void gauge_move(int val, classGAUGE * pGauge)
{
    switch (pGauge->mpParam->mType) {
    case 0:
        pGauge->move00_normal_gauge(val);
        break;
    case 1:
        pGauge->move01_inc_repeat_gauge(val);
        break;
    case 2:
        pGauge->move02_dec_repeat_gauge(val);
        break;
    }
}

void classCOCKPIT::move(void)
{
    classPLAYER * pPl;
    classEMNPC_CORE * pNpc;
    unsigned char i;
    classEMNPC_CORE * pBros;
    int hp;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (DAT_004ea170 & 0x8000) {
        return;
    }
    if (!pPl) {
        return;
    }
    if ((pPl->mId & 0xf0) == 16) {
        Suspicion_vibrate();
    }
    hp = pPl->mHp_max;
    if (!(DAT_004ea170 & 0x8000)) {
        switch (mGauge[0].mpParam->mType) {
        case 0:
            mGauge[0].move00_normal_gauge(hp);
            break;
        case 1:
            mGauge[0].move01_inc_repeat_gauge(hp);
            break;
        case 2:
            mGauge[0].move02_dec_repeat_gauge(hp);
            break;
        }
    }
    mGauge[0].move_weapon_background();
    for (i = 1; i < 4; i++) {
        if (!mGauge[i].mFlag) {
            continue;
        }
        pNpc = 0;
        switch (mGauge[i].mKind & 0x1f) {
        case 1:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 245);
            break;
        case 2:
            pNpc = npc_search(DAT_004e69e0.mpEm_list, 17);
            if (!pNpc) {
                mGauge[i].mFlag = 0;
            }
            break;
        case 3:
            pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 0);
            if (!pNpc) {
                mGauge[i].mFlag = 0;
            }
            break;
        case 4:
            pBros = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 0);
            if (pBros) {
                mGauge[i].mKind |= 0x80;
            } else {
                mGauge[i].mKind &= 0x7f;
            }
            pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 1);
            if (!pNpc) {
                mGauge[i].mFlag = 0;
            }
            break;
        case 5:
            pBros = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 0);
            if (pBros) {
                mGauge[i].mKind |= 0x80;
            } else {
                mGauge[i].mKind &= 0x7f;
            }
            pBros = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 1);
            if (pBros) {
                mGauge[i].mKind |= 0x40;
            } else {
                mGauge[i].mKind &= 0xbf;
            }
            pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 2);
            if (!pNpc) {
                mGauge[i].mFlag = 0;
            }
            break;
        case 7:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 32);
            break;
        case 8:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 35);
            break;
        case 18:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 250);
            break;
        case 9:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 34);
            break;
        case 10:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 242);
            break;
        case 12:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 50);
            if (!pNpc) {
                mGauge[i].mFlag = 0;
                break;
            }
            if (pNpc->mHp_max < 0 && &pNpc->mSub && (pBros = pNpc->mSub.mpBros) && pBros->mHp_max >= 0) {
                mGauge[i].mFlag = 0;
            }
            break;
        case 11:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 49);
            if (!pNpc) {
                mGauge[i].mFlag = 0;
                break;
            }
            if (pNpc->mHp_max < 0) {
                if (!&pNpc->mSub) {
                    break;
                }
                pBros = pNpc->mSub.mpBros;
                if (!pBros) {
                    break;
                }
                if (pBros->mHp_max >= 0) {
                    mGauge[i].mFlag = 0;
                }
            }
            if (!&pNpc->mSub) {
                break;
            }
            pBros = pNpc->mSub.mpBros;
            if (!pBros) {
                break;
            }
            if (pBros->mHp_max >= 0) {
                mGauge[i].mKind |= 0x80;
            } else {
                mGauge[i].mKind &= 0x7f;
            }
            break;
        case 13:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 46);
            break;
        case 14:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 47);
            break;
        case 15:
            pBros = npc_search(DAT_004e69e0.mpNpc_list, 66);
            if (pBros && pBros->mHp_max >= 0) {
                mGauge[i].mKind |= 0x40;
            } else {
                mGauge[i].mKind = 15;
            }
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 48);
            break;
        case 16:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 53);
            break;
        case 17:
            pNpc = npc_search(DAT_004e69e0.mpNpc_list, 66);
            if (!pNpc || pNpc->mHp_max < 0) {
                mGauge[i].mFlag = 0;
            }
            break;
        }
        if (pNpc) {
            hp = pNpc->mHp_max;
            if (!(DAT_004ea170 & 0x8000)) {
                gauge_move(hp, &mGauge[i]);
            }
        }
    }
    mItem_disp.move();
    if (DAT_004ea16c & 0x100000) {
        spr_gp_disp(&DAT_004ffb00, 23, 20, 7520, 512, 0xfffff9, 2, 0x7f7f7f7f, 256, 256, 0);
    }
    m440c++;
}

#endif

#endif
