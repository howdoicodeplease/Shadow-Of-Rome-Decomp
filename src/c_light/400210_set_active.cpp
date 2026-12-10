#ifndef RECOVERED_C_LIGHT_SET_ACTIVE_CPP
#define RECOVERED_C_LIGHT_SET_ACTIVE_CPP

// Recovered from c_light.cpp: classLIGHT::set_active at 0x226660, 160 bytes.
//  is a bool (the retail symbol ends FUib, and if (f) tests a2 directly;
// an unsigned char parameter/ != 0 adds an andi 0xff).  With mpData
// (this+0xc84) non-null and no < mpData->list.count, the true arm clears bit 0
// of the selected entry's flag byte and, when bit 2 is set, uses the entry's
// index byte to reach mpData->pAnm->mData[idx] and zero the short at +8;
// the false arm sets bit 0.  No local caches mpData: retail reloads it after
// each entry-flag store.

struct LIGHT_ENTRY {
    char pad0[1];
    unsigned char m1;
    unsigned char m2;
};

struct LIGHT_ANM {
    unsigned short mCount;
    char pad[2];
    void *mData[64];
};

struct LIGHT_LIST {
    unsigned int mCount;
    LIGHT_ENTRY *mEntry[64];
};

struct LIGHT_DATA_HDR {
    unsigned int magic;
    unsigned short version;
    unsigned short reserved;
    void *pArea;
    LIGHT_ANM *pAnm;
    void *pShadow;
    LIGHT_LIST list;
};

class classLIGHT {
public:
    char pad0[0xc84];
    LIGHT_DATA_HDR *mpData;

    void set_active(unsigned int no, bool f);
};

void classLIGHT::set_active(unsigned int no, bool f)
{
    if (mpData == 0)
        return;
    if (no >= mpData->list.mCount)
        return;
    if (f) {
        mpData->list.mEntry[no]->m1 &= 0xfe;
        if (mpData->list.mEntry[no]->m1 & 4) {
            if (mpData->pAnm->mCount == 0)
                return;
            unsigned char idx = mpData->list.mEntry[no]->m2;
            *(unsigned short *)((char *)mpData->pAnm->mData[idx] + 8) = 0;
        }
    } else {
        mpData->list.mEntry[no]->m1 |= 1;
    }
}

#endif
