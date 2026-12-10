// Recovered from c_weapon_supply.cpp: search_weapon_count at 0x37bdf0, 544 bytes.
// group3 clean C

#ifndef RECOVERED_SEARCH_WEAPON_COUNT_CPP
#define RECOVERED_SEARCH_WEAPON_COUNT_CPP

// classWEAPON_SUPPLY::search_weapon_count at 0x37bdf0.

struct CHR_PARAM {
    unsigned char m0;
    unsigned char m1;               // +0x1
};

class classOBJ {
public:
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1;
    unsigned char mType;            // +0x2
    unsigned char _pad_3[0x16 - 3];
    unsigned char m16;              // +0x16
    unsigned char _pad_17;
    unsigned char m18;              // +0x18
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[0x384 - 0x1a];
    CHR_PARAM *m384;                // +0x384
    unsigned char _pad_388[0x397 - 0x388];
    signed char m397;               // +0x397
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long m4e8;             // +0x4e8
};

struct WORK_LINK {
    WORK_LINK *mpNext;              // +0x0
    classOBJ *mpObj;                // +0x4
};

class classWEAPON_SUPPLY {
public:
    unsigned char _pad_0[0x38];
    short m38;                      // +0x38
    unsigned char _pad_3a[0x60 - 0x3a];
    short m60;                      // +0x60
    int search_weapon_count(void);
};

extern WORK_LINK *DAT_004e69f0;
extern WORK_LINK *DAT_004e6a00;

int classWEAPON_SUPPLY::search_weapon_count(void)
{
    WORK_LINK *pLink;
    classOBJ *pObj;
    classOBJ *pObj2;
    int cnt = 0;

    m38 = 0;
    m60 = 0;
    for (pLink = DAT_004e69f0; pLink; pLink = pLink->mpNext) {
        pObj = pLink->mpObj;
        if (pObj->mFlag & 8) {
            continue;
        }
        if (pObj->mType == 5) {
            m38++;
        }
        switch (pObj->mType) {
        case 48:
        case 49:
        case 146:
        case 149:
        case 161:
            if (pObj->m397 == 2 || pObj->m397 == 3) {
                if (pObj->m384->m1 == 0) {
                    m60++;
                }
            }
            if (pObj->m397 == 0 || pObj->m397 == 1) {
                m60++;
            }
            break;
        }
        if (pObj->m4e8 & (512UL << 32)) {
            cnt++;
        }
    }
    for (pLink = DAT_004e6a00; pLink; pLink = pLink->mpNext) {
        pObj2 = pLink->mpObj;
        if (pObj2->mFlag & 8) {
            continue;
        }
        if (pObj2->mType != 14 || pObj2->m18 != 1 || pObj2->m16 == 2) {
            continue;
        }
        if (pObj2->m19 == 5) {
            m38++;
        }
        switch (pObj2->m19) {
        case 48:
        case 49:
        case 146:
        case 149:
        case 161:
            m60++;
            break;
        }
        cnt++;
    }
    return cnt;
}

#endif
