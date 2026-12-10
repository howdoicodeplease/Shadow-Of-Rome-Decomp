// Recovered from c_screfc.cpp: create at 0x2e6170, 424 bytes.
// group3 clean C

#ifndef RECOVERED_CREATE_CPP
#define RECOVERED_CREATE_CPP

// classSCREFC::create at 0x2e6170 (c_screfc.cpp).
#pragma enumsalwaysint off

enum SCREFC_ID {
    SCREFC_ID_NONE = 0,
    SCREFC_ID_MAX = 0x20
};

class SCREFC_MODULE {
public:
    void *mpWork[2];
};

class SCREFC_HDR {
public:
    unsigned char id;
    unsigned char displv;
    unsigned char pri;
    unsigned char active;
    unsigned short attr;
    unsigned short data_size;
    unsigned int hashcode;
    SCREFC_MODULE *pModule;
};

class classSCREFC {
public:
    union {
        SCREFC_HDR hdr;
        unsigned char raw[512];
    } mWork[16];
    unsigned char pad2000[0x7400 - 0x2000];
    void *mRing0[128];          // +0x7400
    void *mRing1[128];          // +0x7600
    int mRing0_num;             // +0x7800
    int mRing1_num;             // +0x7804
    unsigned char pad7808[0x7845 - 0x7808];
    unsigned char mBusy;        // +0x7845

    void init_work(SCREFC_HDR *pWk, unsigned char id);
    void remove(SCREFC_HDR *h);
    SCREFC_HDR *create(SCREFC_ID id, bool local);
};

extern char DAT_004a08b0[];
extern "C" void ext_00126f60(void *);   // printf

inline void classSCREFC::remove(SCREFC_HDR *h)
{
    void **pp = (void **)h->pModule;
    if (pp != 0) {
        void *x = pp[0];
        if (x != 0) {
            int n = *(int *)((char *)this + 0x7800);
            *(int *)((char *)this + 0x7800) = n + 1;
            ((void **)((char *)this + 0x7400))[n] = x;
        }
        void *y = pp[1];
        if (y != 0) {
            int n = *(int *)((char *)this + 0x7804);
            *(int *)((char *)this + 0x7804) = n + 1;
            ((void **)((char *)this + 0x7600))[n] = y;
        }
        pp[0] = 0;
        pp[1] = 0;
    }
    if ((h->attr & 0x8000) != 0) {
        *(unsigned char *)((char *)this + 0x7845) = 0;
    }
    h->pModule = 0;
    h->id = 0;
    h->attr = 0;
}

SCREFC_HDR *classSCREFC::create(SCREFC_ID id, bool local)
{
    SCREFC_HDR *pWk;

    pWk = 0;
    for (unsigned int i = 0; i < 16; i++) {
        if (mWork[i].hdr.id == id && (mWork[i].hdr.attr & 0x40)) {
            return 0;
        }
        if (mWork[i].hdr.id == 0) {
            pWk = &mWork[i].hdr;
            break;
        }
    }
    if (pWk == 0) {
        ext_00126f60(DAT_004a08b0);
        return 0;
    }
    init_work(pWk, id);
    if (local) {
        pWk->attr |= 0x2000;
    }
    if (pWk->attr & 0x8000) {
        unsigned int i;
        for (i = 0; i < 16; i++) {
            if (&mWork[i].hdr != pWk && (mWork[i].hdr.attr & 0x8000)) {
                remove(pWk);
                return 0;
            }
        }
    }
    return pWk;
}

#endif
