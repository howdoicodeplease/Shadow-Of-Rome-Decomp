// Recovered from c_screfc.cpp: move at 0x2e5460, 1236 bytes.
// DeepSeek rewrite (cand42), from 7 words

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// Recovered from c_screfc.cpp: move at 0x2e5460, 1236 bytes.
// classSCREFC::move: builds this frame's screen effect packets. It drops
// the cached packet modules when the cache switch changed, sorts the active
// effects by display level and priority, builds one packet per level, adds
// the debug display, frees the module memory queued for this frame buffer
// and returns the packet size in quad words.

#ifndef RECOVERED_SCREFC_MOVE_CPP
#define RECOVERED_SCREFC_MOVE_CPP

typedef unsigned long u_long;
typedef unsigned int QWORD[4];

class classHEAP;

class SCREFC_MODULE {
public:
    void *pData[2];
    unsigned char *pBase;
    unsigned short size;
    unsigned short mark_pt;
    unsigned short mark[504];
};

struct SCREFC_EFFECT {
    unsigned char mUse;             // +0x00
    unsigned char mLevel;           // +0x01
    unsigned char mPri;             // +0x02
    unsigned char mOn;              // +0x03
    unsigned short mFlag;           // +0x04
    unsigned char _pad_6[6];
    SCREFC_MODULE *pModule;         // +0x0c
    unsigned char _pad_10[0x200 - 0x10];
};

struct SCREFC_PKT_STATE {
    u_long regs;                // +0x00
    unsigned int nreg;          // +0x08
    unsigned int flg;           // +0x0c
    u_long *pTag;               // +0x10
    unsigned char *pTop;        // +0x14
    void *pOt;                  // +0x18
    unsigned char *pCur;        // +0x1c
    SCREFC_MODULE *pModule;     // +0x20
    unsigned char za_cache;     // +0x24
    unsigned char mCache_sw;    // +0x25
    unsigned char mCache_old;   // +0x26
    unsigned char m27;          // +0x27
    unsigned int mBuff_no;      // +0x28
};

class classSYSTEM {
public:
    unsigned char _pad_0[0xa];
    unsigned char mDraw_no;         // +0x0a
};

class classSCREFC {
public:
    SCREFC_EFFECT mEffect[16];      // +0x0000
    SCREFC_MODULE mModule[21];      // +0x2000
    void *mFree_list[2][128];       // +0x7400
    unsigned int mFree_num[2];      // +0x7800
    unsigned char pad7808[0x7820 - 0x7808];
    SCREFC_PKT_STATE pkt;           // +0x7820
    SCREFC_PKT_STATE mStack[2];     // +0x7850
    unsigned int mStack_num;        // +0x78b0
    unsigned int pad78b4;
    unsigned int mDebug;            // +0x78b8

    int move(void);

    void cache_clear(void)
    {
        unsigned int i;
        SCREFC_EFFECT *pE;
        SCREFC_MODULE *pMod;

        for (i = 0; i < 16; i++) {
            pE = &mEffect[i];
            if (pE->mUse && (pE->mFlag & 0x20)) {
                pMod = pE->pModule;
                if (pMod) {
                    if (pMod->pData[0]) {
                        mFree_list[0][mFree_num[0]++] = pMod->pData[0];
                    }
                    if (pMod->pData[1]) {
                        mFree_list[1][mFree_num[1]++] = pMod->pData[1];
                    }
                    pMod->pData[0] = 0;
                    pMod->pData[1] = 0;
                }
                pE->pModule = 0;
            }
        }
    }

    void begin_packet(void)
    {
        unsigned char *p = pkt.pCur;

        pkt.pCur = p + 16;
        pkt.pTop = p;
        if (pkt.pOt == 0) {
            pkt.pOt = pkt.pTop;
        }
    }
};

static inline void sort_pair42(SCREFC_EFFECT **pBase, unsigned int o, unsigned int k)
{
    if ((*(SCREFC_EFFECT **)((char *)pBase + o))->mPri < (*&pBase[k])->mPri) {
        SCREFC_EFFECT *pA = *&pBase[k];
        SCREFC_EFFECT *pB = *(SCREFC_EFFECT **)((char *)pBase + o);
        *(SCREFC_EFFECT **)((char *)pBase + o) = pA;
        *&pBase[k] = pB;
    }
}

inline void effect_sort(SCREFC_EFFECT **pL, unsigned int *pN)
{
    unsigned int i;
    unsigned int n;
    int j;
    unsigned int k;
    unsigned int *pNum;
    SCREFC_EFFECT **pList;
    unsigned int o;

    for (i = 0, pNum = pN, pList = pL; i < 18; i++, pNum++, pList += 16) {
        n = *pNum;
        if (n) {
            for (j = 0; j < n; j++) {
                o = j * 4;
                for (k = 0; k < n; k++) {
                    SCREFC_EFFECT **pBase = (SCREFC_EFFECT **)((char *)pList);
                    sort_pair42(pBase, o, k);
                }
            }
        }
    }
}

extern classSYSTEM DAT_004ea140;
extern unsigned char *DAT_004ecd3c;
extern int DAT_004bd6c0;

extern "C" int application_move(classSCREFC *);
extern "C" void *FUN_00125d58(void *, int, unsigned int);
extern "C" void begin_effect(classSCREFC *);
extern "C" void apply_effect(classSCREFC *, SCREFC_EFFECT *);
extern "C" void end_effect(classSCREFC *);
extern "C" QWORD *end_packet(classSCREFC *, int);
extern "C" void debug_disp(classSCREFC *, unsigned int);
extern "C" void free(classHEAP *, void *);

int classSCREFC::move(void)
{
    SCREFC_EFFECT *list[18][16];
    unsigned int num[18];
    unsigned char *pStart;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int n;
    SCREFC_EFFECT *pE;
    SCREFC_EFFECT **ppA;
    SCREFC_EFFECT **ppB;
    SCREFC_EFFECT *pA;
    SCREFC_EFFECT *pB;

    pkt.mBuff_no = DAT_004ea140.mDraw_no;
    if (!application_move(this)) {
        return 0;
    }
    pStart = (unsigned char *)(((unsigned int)DAT_004ecd3c + 15) & ~15);
    pkt.pCur = pStart;
    if (pkt.mCache_sw) {
        if (pkt.mCache_old) {
            pkt.mCache_old = 0;
            cache_clear();
        }
    } else {
        if (pkt.mCache_old != 1) {
            pkt.mCache_old = 1;
            cache_clear();
        }
    }
    FUN_00125d58(list, 0, sizeof(list));
    FUN_00125d58(num, 0, sizeof(num));
    for (i = 0; i < 16; i++) {
        pE = &mEffect[i];
        if (pE->mUse && pE->mOn) {
            list[0][pE->mLevel * 16 + num[pE->mLevel]] = pE;
            num[pE->mLevel]++;
        }
    }
    {
        unsigned int lv;
        unsigned int m;
        unsigned int *pNum = num;

        effect_sort(list[0], pNum);
        for (lv = 0; lv < 18; pNum++, lv++) {
            if (*pNum) {
                begin_packet();
                begin_effect(this);
                for (m = 0; m < *pNum; m++) {
                    apply_effect(this, list[0][lv * 16 + m]);
                }
                end_effect(this);
                end_packet(this, lv);
            }
        }
    }
    if (mDebug) {
        begin_packet();
        begin_effect(this);
        debug_disp(this, mDebug);
        end_effect(this);
        end_packet(this, 15);
    }
    {
        unsigned int n;

        unsigned int b = pkt.mBuff_no;
        unsigned int *pF = (unsigned int *)((char *)mFree_num + b * 4);

        for (n = 0; n < *pF; n++) {
            free((classHEAP *)&DAT_004bd6c0, mFree_list[b][n]);
        }
        *pF = 0;
    }
    DAT_004ecd3c = pkt.pCur + 16;
    pkt.za_cache = 0;
    return (pkt.pCur - pStart) / 16 + 1;
}

#endif

#endif
