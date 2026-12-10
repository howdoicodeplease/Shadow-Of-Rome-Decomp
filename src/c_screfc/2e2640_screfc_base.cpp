// Recovered from c_screfc.cpp: screfc_base at 0x2e2640, 880 bytes.
// c_screen_effect; hash loop with its own counter n and a word temp w; locals declared i, p, sum; free loops with fresh counters (k, j) and loop-local module pointers

#ifndef RECOVERED_SCREFC_BASE_CPP
#define RECOVERED_SCREFC_BASE_CPP

// classSCREFC::screfc_base (0x2e2640): copies the base parameters, then on a
// hash change frees every effect module so the effects rebuild.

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

class SCREFC_BASE : public SCREFC_HDR {
public:
    float clip_near;
    unsigned int max_z;
    unsigned int min_z;
    unsigned int za_level;
    unsigned int ambient;
    unsigned int fog_color;
    float fog_level;
    unsigned int light1;
    unsigned int light2;
    unsigned int light3;
    unsigned int debug_disp;
    unsigned int debug_mode;
    unsigned int cinesco;
    unsigned int animation;
    unsigned int anim_frame;
    int ___DATA_END___;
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
    unsigned char _pad781c[0x78b8 - 0x781c];
    unsigned int mDebug_disp;
    unsigned int mDebug_mode;
    unsigned int mCinesco_top;
    unsigned int mCinesco_bottom;

    void screfc_base(SCREFC_BASE *pWk);
};

extern float DAT_004e4820;
extern unsigned int DAT_004e4810;
extern float DAT_004e4818;
extern unsigned int DAT_004ea16c;

void classSCREFC::screfc_base(SCREFC_BASE *pWk)
{
    unsigned int i;
    unsigned int *p;
    unsigned int sum;
    SCREFC_MODULE *pMod;

    DAT_004e4820 = pWk->clip_near;
    DAT_004e4810 = pWk->fog_color;
    DAT_004e4818 = pWk->fog_level;
    mDebug_disp = pWk->debug_disp;
    mDebug_mode = pWk->debug_mode;
    if (((DAT_004ea16c & 0x20000) && !(DAT_004ea16c & 0x10000))) {
        pWk->cinesco = 1;
    } else {
        pWk->cinesco = 0;
    }

    p = (unsigned int *)(pWk) + 4;
    sum = 0;
    for (unsigned int n = 0; n < ((SCREFC_HDR *)pWk)->data_size; n++) {
        unsigned int w = p[n];
        sum += (w >> (n & 31)) | (w << (32 - (n & 31)));
    }
    if (pWk->hashcode == sum)
        return;

    if (pWk->cinesco) {
        mCinesco_top = 32;
        mCinesco_bottom = 192;
    } else {
        mCinesco_top = 0;
        mCinesco_bottom = 224;
    }
    for (unsigned int k = 0; k < 16; k++) {
        if (mWork[k].hdr.id) {
            SCREFC_MODULE *pMod = mWork[k].hdr.pModule;
            if (pMod) {
                if (pMod->p0)
                    mFree0[mFree0_num++] = pMod->p0;
                if (pMod->p1)
                    mFree1[mFree1_num++] = pMod->p1;
                pMod->p0 = 0;
                pMod->p1 = 0;
            }
            mWork[k].hdr.pModule = 0;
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
}

#endif
