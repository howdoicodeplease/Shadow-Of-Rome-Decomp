// Recovered from c_cockpit.cpp: stun_search2 at 0x202640, 996 bytes.
// stun_search2

// stun_search2 at 0x202640 (c_cockpit.cpp)

#ifndef RECOVERED_STUN_SEARCH2_CPP
#define RECOVERED_STUN_SEARCH2_CPP

struct ITEM_CARRY_INFO;
class classWORK_MAN;

class classOM {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1;
    unsigned char mId;             // +0x02
};

class classCHARACTER {
public:
    unsigned char mFlag;           // +0x00
    unsigned char _pad_1;
    unsigned char mId;             // +0x02
    unsigned char _pad_3[0x4ce - 3];
    unsigned char mCloth_id;       // +0x4ce
    unsigned char mHead_id;        // +0x4cf
    unsigned char _pad_4d0[0x544 - 0x4d0];
    classOM * mpHead;              // +0x544
    int item_info_get_all(ITEM_CARRY_INFO *);
};
typedef classCHARACTER classPLAYER;

struct SEARCH_INFO {
    int type;                      // +0x0
    int id;                        // +0x4
    void * pObj;                   // +0x8
    float dist;                    // +0xc
};

struct SEARCH_ITEM {
    unsigned char mItem_no;
    unsigned char _pad[7];
};

struct CKP_WORK {
    unsigned char _pad_0[0x26c];
    SEARCH_INFO mSearch[16];       // +0x26c
    unsigned char _pad_36c[0x43b2 - 0x36c];
    SEARCH_ITEM mItem[16];         // +0x43b2
};

extern classWORK_MAN DAT_004e69e0;
extern CKP_WORK DAT_004ff610;
extern SEARCH_INFO DAT_004ff87c[];
extern ITEM_CARRY_INFO DAT_005039c0;
extern unsigned short DAT_004be2e8;
extern unsigned short DAT_00441120[13];
class classSCENARIO {
public:
    unsigned char _pad_0[0x8c4];
    unsigned int mFlag[64];        // +0x8c4
};
extern classSCENARIO DAT_00551c00;

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);

static inline int flag_check(unsigned int no)
{
    return DAT_00551c00.mFlag[no >> 5] & (1 << (no & 0x1f));
}

unsigned char stun_search2(void)
{
    classCHARACTER * pChr;
    unsigned char j;
    unsigned char i;
    unsigned char num;
    unsigned char k;
    classPLAYER * pPl;
    unsigned char cloth_check_id;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl) {
        return 0;
    }
    pChr = (classCHARACTER *)DAT_004ff87c[0].pObj;
    j = 0;
    num = pChr->item_info_get_all(&DAT_005039c0);
    for (i = 0; i < num; i++) {
        if (DAT_004ff610.mItem[i].mItem_no == 4) {
            for (k = 0; k < 13; k++) {
                if (DAT_004be2e8 == DAT_00441120[k]) {
                    break;
                }
            }
            if (flag_check(k + 176)) {
                continue;
            }
        }
        DAT_004ff610.mSearch[j].pObj = pChr;
        DAT_004ff610.mSearch[j].type = 8;
        DAT_004ff610.mSearch[j].id = DAT_004ff610.mItem[i].mItem_no;
        DAT_004ff610.mSearch[j].dist = 0.0f;
        j++;
    }
    if (pChr->mHead_id) {
        if (pPl->mpHead) {
            if ((pPl->mpHead->mId != 196 && pChr->mHead_id == 74) ||
                (pPl->mpHead->mId != 207 && pChr->mHead_id == 15) ||
                (pPl->mpHead->mId != 194 && pChr->mHead_id == 14)) {
                DAT_004ff87c[j].pObj = pChr;
                DAT_004ff87c[j].type = 8;
                DAT_004ff87c[j].id = pChr->mHead_id | 0x300;
                DAT_004ff87c[j].dist = 0.0f;
                j++;
            }
        } else {
            DAT_004ff87c[j].pObj = pChr;
            DAT_004ff87c[j].type = 8;
            DAT_004ff87c[j].id = pChr->mHead_id | 0x300;
            DAT_004ff87c[j].dist = 0.0f;
            j++;
        }
    }
    if (pChr->mCloth_id) {
        switch (pPl->mId) {
        case 16:
            cloth_check_id = 0;
            break;
        case 17:
            cloth_check_id = 10;
            break;
        case 19:
            cloth_check_id = 9;
            break;
        case 20:
            cloth_check_id = 8;
            break;
        case 21:
            cloth_check_id = 12;
            break;
        }
        if (pChr->mCloth_id != cloth_check_id) {
            DAT_004ff87c[j].pObj = pChr;
            DAT_004ff87c[j].type = 8;
            DAT_004ff87c[j].id = pChr->mCloth_id | 0x400;
            DAT_004ff87c[j].dist = 0.0f;
            j++;
        }
    }
    DAT_004ff87c[j].pObj = pChr;
    DAT_004ff87c[j].type = 8;
    DAT_004ff87c[j].id = 0x100;
    DAT_004ff87c[j].dist = 0.0f;
    j++;
    DAT_004ff87c[j].pObj = pChr;
    DAT_004ff87c[j].type = 8;
    DAT_004ff87c[j].id = 0x200;
    DAT_004ff87c[j].dist = 0.0f;
    j++;
    return j;
}

#endif
