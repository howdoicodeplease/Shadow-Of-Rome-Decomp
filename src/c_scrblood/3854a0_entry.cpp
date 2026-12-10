// Recovered from c_scrblood.cpp: entry at 0x3854a0, 224 bytes.
// fills the member entry from the effect, tail-calls the entry overload

#ifndef RECOVERED_ENTRY_CPP
#define RECOVERED_ENTRY_CPP

struct EFC_PAT {
    unsigned short m0;
    unsigned short m2;
    unsigned short u; // +0x4
    unsigned short v; // +0x6
    short w; // +0x8
    short h; // +0xa
};

struct EFC_EFD {
    int m0;
    int pat_ofs; // +0x4
};

class classEFFECT {
public:
    unsigned char _pad_0[20];
    int m14; // +0x14
    EFC_EFD * mpEfd; // +0x18
    unsigned short * mpSeq; // +0x1c
    int mR; // +0x20
    unsigned short mRadius; // +0x24
    unsigned short mAngle; // +0x26
    unsigned char _pad_28[32];
    short mDir_x; // +0x48
    short mDir_y; // +0x4a
    unsigned char _pad_4c[4];
    float mPos[4]; // +0x50
};

struct SCR_BLOOD_ENTRY {
    float pos[4]; // +0x0
    int m10; // +0x10
    unsigned short uv[8]; // +0x14
    int m24; // +0x24
    short radius; // +0x28
    short dir_x; // +0x2a
    short dir_y; // +0x2c
    short angle; // +0x2e
};

class classSCR_BLOOD {
public:
    SCR_BLOOD_ENTRY mEntry;
    unsigned char entry(SCR_BLOOD_ENTRY * pEntry, unsigned char type);
    unsigned char entry(classEFFECT * pEfc, unsigned char type);
};

unsigned char classSCR_BLOOD::entry(classEFFECT * pEfc, unsigned char type)
{
    EFC_PAT * pPat;

    pPat = (EFC_PAT *)((int *)pEfc->mpEfd + pEfc->mpEfd->pat_ofs) + *pEfc->mpSeq;
    mEntry.radius = pEfc->mRadius;
    mEntry.dir_x = pEfc->mDir_x;
    mEntry.dir_y = pEfc->mDir_y;
    mEntry.angle = pEfc->mAngle;
    mEntry.pos[0] = pEfc->mPos[0];
    mEntry.pos[1] = pEfc->mPos[1];
    mEntry.pos[2] = pEfc->mPos[2];
    mEntry.pos[3] = pEfc->mPos[3];
    mEntry.m10 = pEfc->m14;
    mEntry.uv[0] = pPat->u;
    mEntry.uv[1] = pPat->v;
    mEntry.uv[2] = pPat->u + pPat->w;
    mEntry.uv[3] = pPat->v;
    mEntry.uv[4] = pPat->u;
    mEntry.uv[5] = pPat->v + pPat->h;
    mEntry.uv[6] = pPat->u + pPat->w;
    mEntry.uv[7] = pPat->v + pPat->h;
    mEntry.m24 = pEfc->mR;
    return entry(&mEntry, type);
}

#endif
