// Recovered from c_light.cpp: move at 0x226400, 608 bytes.
// big10 clean C

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// classLIGHT::move  0x226400  (608 bytes)
// from c_light.cpp.  Steps every light color animation (key colors
// interpolated by frame) and copies the animated colors into the work
// lights and the data lights that use one.

struct LIGHT_HDR {
    unsigned char id : 3;
    unsigned char group : 5;
    unsigned char attr;
    unsigned char color_no;
    unsigned char shadow_no;
    unsigned int pri;
    unsigned int color;
    float intensity;
};

struct LIGHT_WORK : LIGHT_HDR {
    unsigned char work[80];
};

struct LIGHT_ANM_COLOR {
    unsigned int mColor;            // +0x0
    unsigned char _pad_4[3];
    unsigned char mNum;             // +0x7
    unsigned short mFrame;          // +0x8
    unsigned short mSpeed;          // +0xa
    unsigned int mKey[1];           // +0xc
};

struct LIGHT_ANM {
    unsigned short mCount;
    char pad[2];
    LIGHT_ANM_COLOR *mData[64];
};

struct LIGHT_LIST {
    unsigned int num;
    LIGHT_HDR *pLight[64];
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

struct LIGHT_WLIST {
    unsigned int num;
    LIGHT_HDR *pLight[32];
};

class classLIGHT {
public:
    LIGHT_WORK mWork[32];
    LIGHT_WLIST mList;               // +0xc00
    LIGHT_DATA_HDR *mpData;         // +0xc84
    unsigned int move(void);
};

extern unsigned int DAT_004ea170;

static inline void anm_move(LIGHT_ANM *pAnm)
{
    unsigned int i;

    for (i = 0; i < pAnm->mCount; i++) {
        LIGHT_ANM_COLOR *pAc = pAnm->mData[i];
        unsigned int f;
        unsigned int j;

        f = pAc->mFrame >> 8;
        if (!(DAT_004ea170 & 0x800000))
            pAc->mFrame += pAc->mSpeed;
        pAc->mColor = 0;
        for (j = 0; j < pAc->mNum; j++) {
            unsigned int ec = pAc->mKey[j];
            unsigned int ef = ec >> 24;

            if (ef == f) {
                pAc->mColor = (ec & 0xffffff) | 0x80000000;
                break;
            }
            if (f < ef) {
                if (j != 0) {
                    unsigned int sc = pAc->mKey[j - 1];
                    unsigned int sf = sc >> 24;
                    unsigned int a = ((f - sf) << 8) / (ef - sf);

                    pAc->mColor = (((sc >> 16 & 0xff) + (((ec >> 16 & 0xff) - (sc >> 16 & 0xff)) * a >> 8)) << 16 |
                                   ((sc >> 8 & 0xff) + (((ec >> 8 & 0xff) - (sc >> 8 & 0xff)) * a >> 8)) << 8 |
                                   ((sc & 0xff) + (((ec & 0xff) - (sc & 0xff)) * a >> 8))) | 0x80000000;
                } else {
                    pAc->mColor = (ec & 0xffffff) | 0x80000000;
                }
                break;
            }
        }
    }
}

unsigned int classLIGHT::move(void)
{
    if (mpData)
        anm_move(mpData->pAnm);
    if (mpData && mpData->pAnm->mCount) {
        LIGHT_ANM *pAnm = mpData->pAnm;
        unsigned int i;

        for (i = 0; i < mList.num; i++) {
            LIGHT_HDR *pwk = mList.pLight[i];
            if (pwk->attr & 4)
                pwk->color = pAnm->mData[pwk->color_no]->mColor;
        }
        {
            unsigned int i;
            for (i = 0; i < mpData->list.num; i++) {
                LIGHT_HDR *pwk = mpData->list.pLight[i];
                if (pwk->attr & 4)
                    pwk->color = pAnm->mData[pwk->color_no]->mColor;
            }
        }
    }
    return 0;
}

#endif
