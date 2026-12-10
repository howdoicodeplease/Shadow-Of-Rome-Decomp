// Recovered from c_eff_anim.cpp: load at 0x3e5340, 608 bytes.
// group2: effanim slot load + clut upload

// classEFFANIM::load at 0x3e5340, 608 bytes.

#ifndef RECOVERED_LOAD_CPP
#define RECOVERED_LOAD_CPP

class classTEX_HANDLE;
class classVRAM {
public:
    classTEX_HANDLE *alloc(void *, unsigned char, unsigned int, unsigned int);
};

struct sceGsLoadImage {
    unsigned long data[14];
};

struct EFFANIM_DATA {
    unsigned int mMagic;            // +0x0
    unsigned int mSeq_num;          // +0x4
    unsigned char _pad_8[4];
    unsigned int mFrame_num;        // +0xc
    unsigned int mFrame_ofs;        // +0x10
    unsigned char _pad_14[0x40 - 0x14];
    unsigned int mClut_ofs;         // +0x40
};

struct EFFANIM_WORK {
    int mUse;                       // +0x0
    unsigned long *mpTex;           // +0x4
    unsigned int mTex_no;           // +0x8
    unsigned int mFrame_num;        // +0xc
    unsigned int *mpFrame;          // +0x10
    unsigned int mSeq_num;          // +0x14
    unsigned int m18;               // +0x18
    unsigned int m1c;               // +0x1c
    unsigned int m20;               // +0x20
    unsigned int m24;               // +0x24
    unsigned int mSeq_max;          // +0x28
};

class classEFFANIM {
public:
    EFFANIM_WORK mWk[3];
    unsigned int load(void * pData, unsigned int kind, unsigned char frame, unsigned char tex_no, unsigned char seq_max);
};

extern classVRAM DAT_004ecd50;
extern unsigned int DAT_004af228;
extern sceGsLoadImage DAT_005688d0;

extern "C" int FUN_001014e0(void *, short, short, short, short, short, short, short);
extern "C" int FlushCache(int);
extern "C" int FUN_001016c8(void *, void *);
extern "C" int FUN_001011c8(int, int);

unsigned int classEFFANIM::load(void * pData, unsigned int kind, unsigned char frame, unsigned char tex_no, unsigned char seq_max)
{
    unsigned int i;
    unsigned int j;
    unsigned int dbp;
    unsigned int dpsm;
    unsigned int w;
    unsigned int h;
    void * pClut;
    EFFANIM_DATA *pHead = (EFFANIM_DATA *)pData;
    unsigned long tex0;

    if (pHead->mMagic != DAT_004af228)
        return 0;
    for (i = 0; i < 3; i++) {
        if (!mWk[i].mUse)
            break;
    }
    if (i >= 3)
        return 0;
    if (!seq_max)
        seq_max = 4;
    mWk[i].mUse = 1;
    mWk[i].mpTex = (unsigned long *)DAT_004ecd50.alloc((char *)pData + 32, frame, kind, 2);
    mWk[i].mFrame_num = pHead->mFrame_num;
    mWk[i].mpFrame = (unsigned int *)((char *)pData + pHead->mFrame_ofs);
    for (j = 0; j < mWk[i].mFrame_num; j++)
        mWk[i].mpFrame[j] += (unsigned int)pData;
    mWk[i].m18 = 0;
    mWk[i].mSeq_num = pHead->mSeq_num;
    mWk[i].m24 = 0;
    mWk[i].m20 = 0;
    mWk[i].m1c = 0;
    mWk[i].mSeq_max = seq_max;
    mWk[i].mTex_no = tex_no;
    tex0 = mWk[i].mpTex[mWk[i].mTex_no * 3];
    pClut = (char *)pData + pHead->mClut_ofs + 32;
    dbp = (tex0 >> 37) & 0x3fff;
    dpsm = (tex0 >> 51) & 0x3f;
    if (((tex0 >> 20) & 0x3f) == 19) {
        w = 16;
        h = 16;
    } else {
        w = 8;
        h = 2;
    }
    FUN_001014e0(&DAT_005688d0, dbp, 1, dpsm, 0, 0, w, h);
    FlushCache(0);
    FUN_001016c8(&DAT_005688d0, pClut);
    FUN_001011c8(0, 0);
    return 1;
}

#endif
