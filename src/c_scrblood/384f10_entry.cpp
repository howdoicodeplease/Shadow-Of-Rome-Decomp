// Recovered from c_scrblood.cpp: entry at 0x384f10, 1416 bytes.
// classSCR_BLOOD::entry(SCR_BLOOD_ENTRY*,Uc); tag writes through a pBuf local

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

union QWORD { __int128 UL128; unsigned long I64[2]; unsigned int I32[4]; };

class classHEAP;

struct SCR_BLOOD_ENTRY {
    float pos[4];                   // +0x00
    int m10;                        // +0x10
    unsigned short uv[4][2];        // +0x14
    unsigned int rgba;              // +0x24
    unsigned short size;            // +0x28
    short rx;                       // +0x2a
    short ry;                       // +0x2c
    short rz;                       // +0x2e
};

struct _SCRB_C_WK {
    _SCRB_C_WK *next;               // +0x000
    unsigned char _pad_4[0x1a0 - 4];
    QWORD data[2][7];               // +0x1a0
};

struct _SCRB_P_WK {
    _SCRB_P_WK *next;               // +0x00
    _SCRB_C_WK *pTop;               // +0x04
    _SCRB_C_WK *pLast[2];           // +0x08
    int m10;                        // +0x10
    unsigned char mId;              // +0x14
    unsigned char mType;            // +0x15
    short m16;                      // +0x16
    int mNum;                       // +0x18
    int m1c;                        // +0x1c
    float mPos[3];                  // +0x20
    float mSize;                    // +0x2c
    QWORD pkt[2][7];                // +0x30
};

class classSCR_BLOOD {
public:
    unsigned char _pad_0[0x30];
    _SCRB_P_WK *pParts_top;         // +0x30
    int mParts_num;                 // +0x34
    int m38;                        // +0x38
    int m3c;                        // +0x3c
    int m40;                        // +0x40
    unsigned char _pad_44[0x120 - 0x44];
    QWORD m120;                     // +0x120
    unsigned char _pad_130[0x210 - 0x130];
    QWORD m210;                     // +0x210
    unsigned char _pad_220[0x2b0 - 0x220];
    unsigned char mWb_id;           // +0x2b0
    unsigned char mFlag;            // +0x2b1
    _SCRB_P_WK *search_parts_no(SCR_BLOOD_ENTRY *pEntry, unsigned char type);
    void make_parts_tag(_SCRB_P_WK *pParts, unsigned char wb_id);
    void set_entry_data(_SCRB_C_WK *pChank, SCR_BLOOD_ENTRY *pEntry, int no);
    void make_chank_tag(_SCRB_C_WK *pChank, _SCRB_P_WK *pParts);
    unsigned char entry(SCR_BLOOD_ENTRY *pEntry, unsigned char type);
};

extern classHEAP DAT_004bd6c0;
extern "C" void *malloc__9classHEAPFUii(classHEAP *, unsigned int, int);

#define TAG_ADDR(p) (((unsigned long)(unsigned int)(p) & 0xfffffff) << 32)

unsigned char classSCR_BLOOD::entry(SCR_BLOOD_ENTRY *pEntry, unsigned char type)
{
    QWORD *pBuf;
    _SCRB_P_WK *pParts;
    _SCRB_C_WK *pChank;
    int i;
    int n;
    _SCRB_P_WK *pParts_bak;
    _SCRB_C_WK *pChank_new;

    pParts = search_parts_no(pEntry, type);
    if (mFlag & 4) {
        mFlag &= ~4;
        m38++;
        m40++;
        return 0;
    }
    if (mParts_num == 0) {
        pParts = (_SCRB_P_WK *)malloc__9classHEAPFUii(&DAT_004bd6c0, sizeof(_SCRB_P_WK), 16);
        if (!pParts) return 0;
        pChank = (_SCRB_C_WK *)malloc__9classHEAPFUii(&DAT_004bd6c0, sizeof(_SCRB_C_WK), 16);
        if (!pChank) return 0;
        pParts_top = pParts;
        mParts_num = 1;
        m38 = 1;
        m3c = 1;
        m120.I64[0] = TAG_ADDR(&pParts->pkt[0][0]) | 0x20000001;
        m210.I64[0] = TAG_ADDR(&pParts->pkt[1][0]) | 0x20000001;
        pParts->next = 0;
        pParts->pLast[1] = pChank;
        pParts->pLast[0] = pChank;
        pParts->pTop = pChank;
        pParts->mId = 0;
        pParts->mType = type;
        pParts->m16 = 0;
        pParts->mNum = 1;
        pParts->m1c = 80;
        pParts->m10 = pEntry->m10;
        pParts->mPos[0] = pEntry->pos[0];
        pParts->mPos[1] = pEntry->pos[1];
        pParts->mPos[2] = pEntry->pos[2];
        pParts->mSize = 0.0883874968f * (float)(unsigned int)pEntry->size;
        make_parts_tag(pParts, 0);
        make_parts_tag(pParts, 1);
        set_entry_data(pChank, pEntry, 0);
        make_chank_tag(pChank, pParts);
    } else if (!pParts) {
        pParts = (_SCRB_P_WK *)malloc__9classHEAPFUii(&DAT_004bd6c0, sizeof(_SCRB_P_WK), 16);
        if (!pParts) return 0;
        pChank = (_SCRB_C_WK *)malloc__9classHEAPFUii(&DAT_004bd6c0, sizeof(_SCRB_C_WK), 16);
        if (!pChank) return 0;
        pParts->next = 0;
        pParts->pLast[1] = pChank;
        pParts->pLast[0] = pChank;
        pParts->pTop = pChank;
        pParts->mId = mParts_num;
        pParts->mType = type;
        pParts->m16 = 0;
        pParts->mNum = 1;
        pParts->m1c = 80;
        pParts->m10 = pEntry->m10;
        pParts->mPos[0] = pEntry->pos[0];
        pParts->mPos[1] = pEntry->pos[1];
        pParts->mPos[2] = pEntry->pos[2];
        pParts->mSize = 0.0883874968f * (float)(unsigned int)pEntry->size;
        make_parts_tag(pParts, 0);
        make_parts_tag(pParts, 1);
        pParts_bak = pParts_top;
        for (i = 0; i < mParts_num - 1; i++)
            pParts_bak = pParts_bak->next;
        pParts_bak->next = pParts;
        pBuf = pParts_bak->pkt[mWb_id];
        pBuf[6].I64[0] = TAG_ADDR(&pParts->pkt[mWb_id][0]) | 0x20000000;
        set_entry_data(pChank, pEntry, 0);
        make_chank_tag(pChank, pParts);
        mParts_num++;
        m38++;
        m3c++;
        mFlag |= 2;
    } else {
        n = pParts->mNum % 5;
        if (n == 0) {
            pChank_new = (_SCRB_C_WK *)malloc__9classHEAPFUii(&DAT_004bd6c0, sizeof(_SCRB_C_WK), 16);
            if (!pChank_new) return 0;
            pChank = pParts->pLast[mWb_id];
            pChank->next = pChank_new;
            pBuf = pChank->data[mWb_id];
            pBuf[6].I64[0] = TAG_ADDR(&pChank_new->data[mWb_id][0]) | 0x20000000;
            pParts->pLast[mWb_id] = pChank_new;
            set_entry_data(pChank_new, pEntry, 0);
            make_chank_tag(pChank_new, pParts);
        } else {
            pChank = pParts->pLast[mWb_id];
            set_entry_data(pChank, pEntry, n * 4);
            pBuf = pChank->data[mWb_id];
            pBuf[2].I64[0] = ((n + 1) * 4) | 0x3000000000008000;
        }
        pParts->mNum++;
        m38++;
        m3c++;
    }
    mFlag |= 1;
    return 1;
}

#endif
