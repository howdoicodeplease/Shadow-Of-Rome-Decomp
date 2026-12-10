// Recovered from c_screfc.cpp: application_move at 0x2e6460, 896 bytes.
// c_screen_effect; inlined get_effect(id, pStart) with start = (pStart - (SCREFC_HDR *)this) + 1 keeps the i<16 loop guard; module loop uses its own unsigned j and a loop-local SCREFC_MODULE *pM

#ifndef RECOVERED_APPLICATION_MOVE_CPP
#define RECOVERED_APPLICATION_MOVE_CPP

// classSCREFC::application_move at 0x2e6460 (c_screfc.cpp).
// Toggles the effect switch from the debug pad, frees every effect module
// when the screen width mode changes, and keeps the base effect alive.
#pragma enumsalwaysint off

enum SCREFC_ID {
    SCREFC_ID_NONE = 0,
    SCREFC_ID_MAX = 0x20
};

class SCREFC_MODULE {
public:
    void *p0;
    void *p1;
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

class SCREFC_WORK {
public:
    SCREFC_HDR hdr;
    unsigned char data[512 - 16];
};

class classSCREFC {
public:
    SCREFC_WORK mWork[16];
    unsigned char _pad2000[0x7400 - 0x2000];
    void *mFree0[128];
    void *mFree1[128];
    int mFree0_num;
    int mFree1_num;
    SCREFC_MODULE *mpModule[5];
    unsigned char _pad781c[0x78c8 - 0x781c];
    unsigned int mScr_w;            // +0x78c8

    SCREFC_HDR *create(SCREFC_ID id, bool local);
    unsigned char application_move();
    SCREFC_HDR *search(SCREFC_ID id, SCREFC_HDR *pStart);
};

static SCREFC_HDR *search_work(classSCREFC *pScr, SCREFC_ID id);
inline SCREFC_HDR *classSCREFC::search(SCREFC_ID id, SCREFC_HDR *pStart)
{
    unsigned int start = 0;
    if (pStart)
        start = (pStart - (SCREFC_HDR *)this) + 1;
    unsigned int i;
    for (i = start; i < 16; i++) {
        SCREFC_HDR *p = (SCREFC_HDR *)((char *)this + i * 512);
        if ((unsigned char)id == p->id)
            return (SCREFC_HDR *)((char *)this + i * 512);
    }
    return 0;
}

extern unsigned int DAT_004ea198;
extern unsigned int DAT_004bd330;
extern unsigned int DAT_004ea168;
extern unsigned int DAT_004ea1a0;
extern unsigned int DAT_004ea170;

unsigned char classSCREFC::application_move()
{
    unsigned int i;
    SCREFC_MODULE *pMod;
    SCREFC_HDR *pWk;

    if (!(DAT_004ea198 & 0x4000) && (DAT_004bd330 & 8)) {
        DAT_004ea168 ^= 0x2000;
    }
    if (DAT_004ea168 & 0x2000) {
        return 0;
    }
    if (((DAT_004ea1a0 & 0x200) && mScr_w != 0x100) || (!(DAT_004ea1a0 & 0x200) && mScr_w != 0x200)) {
        for (i = 0; i < 16; i++) {
            if (mWork[i].hdr.id) {
                pMod = mWork[i].hdr.pModule;
                if (pMod) {
                    if (pMod->p0)
                        mFree0[mFree0_num++] = pMod->p0;
                    if (pMod->p1)
                        mFree1[mFree1_num++] = pMod->p1;
                    pMod->p0 = 0;
                    pMod->p1 = 0;
                }
                mWork[i].hdr.pModule = 0;
            }
        }
        for (unsigned int j = 0; j < 5; j++) {
            SCREFC_MODULE *pM = mpModule[j];
            if (pM) {
                if (pM->p0)
                    mFree0[mFree0_num++] = pM->p0;
                if (pM->p1)
                    mFree1[mFree1_num++] = pM->p1;
                pM->p0 = 0;
                pM->p1 = 0;
            }
            mpModule[j] = 0;
        }
        if (DAT_004ea1a0 & 0x200) {
            mScr_w = 0x100;
        } else {
            mScr_w = 0x200;
        }
    }
    pWk = search((SCREFC_ID)2, 0);
    if (!pWk) {
        pWk = create((SCREFC_ID)2, 1);
    }
    if (DAT_004ea1a0 & 0x1000000) {
        pWk->active = 0;
    } else {
        pWk->active = 1;
    }
    if (DAT_004ea170 & 0x10000) {
        for (i = 0; i < 16; i++) {
            mWork[i].hdr.attr |= 0x10;
        }
    } else {
        for (i = 0; i < 16; i++) {
            mWork[i].hdr.attr &= ~0x10;
        }
    }
    return 1;
}

#endif
