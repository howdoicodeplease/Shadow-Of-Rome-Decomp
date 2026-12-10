// Recovered from om1a.cpp: om1a_box_wait at 0x311f20, 332 bytes.
// small thread: om1a_box_wait

#ifndef RECOVERED_OM1A_BOX_WAIT_CPP
#define RECOVERED_OM1A_BOX_WAIT_CPP

// om1a_box_wait  0x311f20  (332 bytes)  from om1a.cpp
// Breakable box, waiting: take damage; on a killing blow set its break
// flag, switch to the explode state, play the break sound and drop its
// action attribute, otherwise play the hit sound.

struct ACT_ATR_PARAM;

class classACT_ATR {
public:
    int hit_delete(ACT_ATR_PARAM *pAp);
};

struct OM1A_FREE {
    float *pWork;                   // +0x0
    void *pHandle;                  // +0x4
    unsigned char mEntry;           // +0x8
    unsigned char _pad_9[3];
    ACT_ATR_PARAM *pAp;             // +0xc
};

class classOM {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x14 - 3];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x382 - 0xa0];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4cd - 0x384];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x6b0 - 0x4ce];
    unsigned short mBreak_flag;     // +0x6b0
    unsigned char _pad_6b2[0x780 - 0x6b2];
    unsigned int mFree[8];          // +0x780
    int damage_check(unsigned int a, unsigned int b);
};

extern unsigned int DAT_00552264[];
extern classACT_ATR DAT_004e8080;

void se_call_setid_com(unsigned int G_I_T_R, unsigned int set_id, unsigned char group, unsigned char id,
                       float *Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void om1a_box_wait(classOM *pOm)
{
    OM1A_FREE *pOf;
    int damage;

    pOf = (OM1A_FREE *)pOm->mFree;
    switch (pOm->mRno3) {
    case 0:
        damage = pOm->damage_check(0, 1);
        if (damage) {
            if (pOm->mLife <= damage) {
                pOm->mLife = 0;
                pOm->mMuteki_flag = 10;
                if (pOm->mBreak_flag)
                    DAT_00552264[(unsigned int)pOm->mBreak_flag >> 5] |= 1 << (pOm->mBreak_flag & 31);
                pOm->mRno0 = 1;
                pOm->mRno1 = 1;
                pOm->mRno2 = 2;
                pOm->mRno3 = 0;
                se_call_setid_com(0x1a0b00, (unsigned int)pOm, pOm->mGroup, pOm->mId, pOm->mPos, 0, 0, 0);
                if (pOf->pAp) {
                    DAT_004e8080.hit_delete(pOf->pAp);
                    pOf->pAp = 0;
                }
            } else {
                pOm->mLife -= (short)damage;
                se_call_setid_com(0x11a0b00, (unsigned int)pOm, pOm->mGroup, pOm->mId, pOm->mPos, 0, 0, 0);
            }
        }
        break;
    case 1:
        break;
    }
}

#endif
