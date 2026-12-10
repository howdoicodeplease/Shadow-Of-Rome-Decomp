// Recovered from c_cockpit.cpp: area_init at 0x20db90, 2000 bytes.
// area_init

#ifndef RECOVERED_AREA_INIT_CPP
#define RECOVERED_AREA_INIT_CPP

// classCOCKPIT::area_init at 0x20db90 (c_cockpit.cpp)

#ifndef RECOVERED_COCKPIT_AREA_INIT_CPP
#define RECOVERED_COCKPIT_AREA_INIT_CPP

class classTEX_HANDLE;
class classVRAM;

struct GAUGE_PARAM {
    int _pad[2];
};

class classGAUGE {
public:
    unsigned char _pad_0[0x7a];
    unsigned char mKind;            // +0x7a
    unsigned char _pad_7b[0x88 - 0x7b];
    void init(GAUGE_PARAM *, int, int);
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

struct SEARCH_INFO {
    int type;                       // +0x0
    int id;                         // +0x4
    void * pObj;                    // +0x8
    float dist;                     // +0xc
};

class classITEM_DISP {
public:
    int mItem_id[2][2];             // +0x00
    short mTimer[2][2];             // +0x10
    unsigned int mWork_id[2][2];    // +0x18
    unsigned char mFlag[2][2];      // +0x28
};

class classCOCKPIT {
public:
    classITEM_DISP mItem_disp;      // +0x00
    unsigned char _pad_2c[0x34 - 0x2c];
    float mScale;                   // +0x34
    unsigned char _pad_38[0x2bc - 0x38];
    classGAUGE mGauge[4];           // +0x2bc
    unsigned char _pad_4dc[0x43ac - 0x4dc];
    unsigned char m43ac;            // +0x43ac
    unsigned char _pad_43ad;
    short m43ae;                    // +0x43ae
    unsigned char _pad_43b0[0x43d2 - 0x43b0];
    short m43d2;                    // +0x43d2
    unsigned char m43d4;            // +0x43d4
    unsigned char mHp_req[3];       // +0x43d5
    unsigned char _pad_43d8[0x43e0 - 0x43d8];
    short m43e0;                    // +0x43e0
    unsigned char m43e2;            // +0x43e2
    unsigned char m43e3[30];        // +0x43e3
    unsigned char _pad_4401[0x4408 - 0x4401];
    classTEX_HANDLE * mpTex;        // +0x4408
    short m440c;                    // +0x440c
    unsigned short m440e;           // +0x440e
    float m4410;                    // +0x4410
    void area_init(void);
};

extern classWORK_MAN DAT_004e69e0;
extern GAUGE_PARAM DAT_004411d0[];
extern int DAT_004ecd50;
extern SEARCH_INFO DAT_004ff87c[];
extern unsigned char DAT_004ff878;
extern signed char DAT_004ff879;
extern unsigned char DAT_005039e0;
extern signed char DAT_005039e1;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);
extern "C" classTEX_HANDLE * get_tex_handle(classVRAM *, unsigned char, unsigned int);
extern "C" void Clear_mem(unsigned int *, unsigned int *);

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

void classCOCKPIT::area_init(void)
{
    classPLAYER * pPl;
    classEMNPC_CORE * pNpc;
    unsigned char i;
    unsigned char tbl_no;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl) {
        return;
    }
    mpTex = get_tex_handle((classVRAM *)&DAT_004ecd50, 1, 18);
    m440c = 0;
    m4410 = 1.0f;
    if (m440e) {
        m440e--;
    } else if (m4410 <= 0.01f) {
        m4410 = 0.0f;
    } else {
        m4410 -= 0.01f;
    }
    m43ac = 0;
    m43d4 = 0;
    Clear_mem((unsigned int *)&mGauge[0], (unsigned int *)&mGauge[4]);
    mGauge[0].init(&DAT_004411d0[0], pPl->mHp_max, pPl->mHp);
    for (i = 0; i < 3; i++) {
        if (!mHp_req[i]) {
            continue;
        }
        pNpc = 0;
        switch (mHp_req[i]) {
            case 1:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 245);
                tbl_no = 1;
                break;
            case 2:
                pNpc = npc_search(DAT_004e69e0.mpEm_list, 17);
                tbl_no = 1;
                break;
            case 3:
                pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 0);
                tbl_no = 1;
                break;
            case 4:
                pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 1);
                tbl_no = 1;
                break;
            case 5:
                pNpc = npc_search_sub(DAT_004e69e0.mpEm_list, 18, 2);
                tbl_no = 1;
                break;
            case 7:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 32);
                tbl_no = 2;
                break;
            case 8:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 35);
                tbl_no = 2;
                break;
            case 18:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 250);
                tbl_no = 2;
                break;
            case 9:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 34);
                tbl_no = 2;
                break;
            case 10:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 242);
                tbl_no = 2;
                break;
            case 11:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 49);
                tbl_no = 2;
                break;
            case 12:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 50);
                tbl_no = 2;
                break;
            case 13:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 46);
                tbl_no = 2;
                break;
            case 14:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 47);
                tbl_no = 2;
                break;
            case 15:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 48);
                tbl_no = 2;
                break;
            case 16:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 53);
                tbl_no = 2;
                break;
            case 17:
                pNpc = npc_search(DAT_004e69e0.mpNpc_list, 66);
                tbl_no = 2;
                break;
            }
        if (pNpc && pNpc->mHp != 0) {
            mGauge[i + 1].init(&DAT_004411d0[tbl_no], pNpc->mHp_max, pNpc->mHp);
            mGauge[i + 1].mKind = mHp_req[i];
            mHp_req[i] = 0;
        }
    }
    m43d2 = -1;
    DAT_004ff87c[0].pObj = 0;
    DAT_004ff87c[0].type = 0;
    DAT_004ff87c[0].id = 0;
    DAT_004ff87c[0].dist = 0.0f;
    DAT_004ff878 = 0;
    DAT_004ff879 = 0;
    DAT_005039e0 = 0;
    DAT_005039e1 = -1;
    m43ae = 128;
    mItem_disp.mItem_id[0][0] = -1;
    mItem_disp.mTimer[0][0] = 0;
    mItem_disp.mWork_id[0][0] = 0;
    mItem_disp.mFlag[0][0] = 0;
    mItem_disp.mItem_id[0][1] = -1;
    mItem_disp.mTimer[0][1] = 0;
    mItem_disp.mWork_id[0][1] = 0;
    mItem_disp.mFlag[0][1] = 0;
    mItem_disp.mItem_id[1][0] = -1;
    mItem_disp.mTimer[1][0] = 0;
    mItem_disp.mWork_id[1][0] = 0;
    mItem_disp.mFlag[1][0] = 0;
    mItem_disp.mItem_id[1][1] = -1;
    mItem_disp.mTimer[1][1] = 0;
    mItem_disp.mWork_id[1][1] = 0;
    mItem_disp.mFlag[1][1] = 0;
    mScale = 1.0f;
    m43e0 = 1800;
    m43e2 = 0;
    for (i = 0; i < 30; i++) {
        m43e3[i] = 0;
    }
}

#endif

#endif
