// emfa_counter_ck at 0x408fe0 (emfa.cpp). Same-file build with emfa_wep_type_ck.

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mFlag;                // +0x20
};

struct WEP {
    char pad[0x4e8];
    unsigned long m4e8;
};

struct EMFA_FREE {
    unsigned char _pad_0[8];
    float mDist;                        // +0x8
    unsigned char _pad_c[0x14 - 0xc];
    short m14;                          // +0x14
    unsigned char m16;                  // +0x16
    unsigned char m17;                  // +0x17
    unsigned char _pad_18[0x1d - 0x18];
    unsigned char mCounter;             // +0x1d
};

class classEMNPC_CORE {
public:
    int around_wall_check(int jnt_no, float r, int flag);
};

class classEMNPC_EX : public classEMNPC_CORE {
public:
    unsigned char _pad_0[0x514];
    classCHARACTER *mpTarget;           // +0x514
    unsigned char _pad_518[4];
    WEP *m51c;
    WEP *m520;
    unsigned char _pad_524[0x738 - 0x524];
    unsigned char mEmnpc_rno0;          // +0x738
    unsigned char mEmnpc_rno1;          // +0x739
    unsigned char mEmnpc_rno2;          // +0x73a
    unsigned char mEmnpc_rno3;          // +0x73b
    unsigned char _pad_73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;                    // +0x9a0
};

static unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm);

static unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm)
{
    WEP *pWep_rh = pEm->m51c;
    WEP *pWep_lh = pEm->m520;
    unsigned char result;
    if (pWep_rh != 0) {
        if ((pWep_rh->m4e8 & (4UL << 48)) != 0)
            result = 3;
        else if ((pWep_rh->m4e8 & (8UL << 48)) != 0)
            result = 4;
        else
            result = 2;
    }
    else if (pWep_lh != 0)
        result = 1;
    else
        result = 0;
    return result;
}

unsigned char emfa_counter_ck(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree;
    bool hit;

    pFree = &pEm->mFree;
    if (!pEm->mpTarget) {
        return 0;
    }
    if (pEm->mpTarget->mFlag & 0x80000000) {
        pFree->mCounter = 10;
    }
    if (pFree->mCounter) {
        pFree->mCounter--;
        hit = (pFree->m17 & 4) && pFree->mDist < 450.0f;
        if (hit) {
            pFree->mCounter = 0;
            pFree->m17 &= ~4;
            switch (emfa_wep_type_ck(pEm)) {
            case 0:
                pEm->mFree.m16 = 0;
                pEm->mEmnpc_rno0 = 23;
                pEm->mEmnpc_rno1 = 0;
                pEm->mEmnpc_rno2 = 0;
                pEm->mEmnpc_rno3 = 0;
                return 1;
            case 2:
                pEm->mFree.m16 = 0;
                pEm->mEmnpc_rno0 = 16;
                pEm->mEmnpc_rno1 = 0;
                pEm->mEmnpc_rno2 = 0;
                pEm->mEmnpc_rno3 = 0;
                return 1;
            case 3:
                pEm->mFree.m16 = 0;
                pEm->mEmnpc_rno0 = 1;
                pEm->mEmnpc_rno1 = 1;
                pEm->mEmnpc_rno2 = 0;
                pEm->mEmnpc_rno3 = 0;
                pFree->m14 = 0;
                return 1;
            case 4:
                if (pEm->around_wall_check(-1, 380.0f, 16)) {
                    pEm->mFree.m16 = 0;
                    pEm->mEmnpc_rno0 = 30;
                    pEm->mEmnpc_rno1 = 0;
                    pEm->mEmnpc_rno2 = 0;
                    pEm->mEmnpc_rno3 = 0;
                    return 1;
                }
                break;
            default:
                pEm->mFree.m16 = 0;
                pEm->mEmnpc_rno0 = 1;
                pEm->mEmnpc_rno1 = 1;
                pEm->mEmnpc_rno2 = 0;
                pEm->mEmnpc_rno3 = 0;
                pFree->m14 = 0;
                return 1;
            }
        }
    }
    return 0;
}
