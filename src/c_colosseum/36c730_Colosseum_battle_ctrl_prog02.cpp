// Recovered from c_colosseum.cpp: Colosseum_battle_ctrl_prog02 at 0x36c730, 512 bytes.
// big10 clean C

// Recovered from c_colosseum.cpp: Colosseum_battle_ctrl_prog02 at 0x36c730, 512 bytes.

#ifndef RECOVERED_COLOSSEUM_BATTLE_CTRL_PROG02_CPP
#define RECOVERED_COLOSSEUM_BATTLE_CTRL_PROG02_CPP

class classCHARACTER {
public:
    unsigned char mBe_flag;                 // +0x000
    unsigned char _pad_1[0x30 - 1];
    unsigned long mCondition2;              // +0x030
    unsigned char _pad_38[0x382 - 0x38];
    short mLife;                            // +0x382
    unsigned char _pad_384[0x448 - 0x384];
    unsigned long mTeam_attr;               // +0x448
    unsigned char mTeam_flag;               // +0x450
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;
    classCHARACTER *mpWork;
};

struct EM_BATTLE_CTRL_TEAM_BATTLE_FREE {
    classCHARACTER *mpTarget[2];            // +0x00
    classCHARACTER *mpNext[2];              // +0x08
    int m10[2];                             // +0x10
    int m18[2];                             // +0x18 (unused here)
    signed char m20;                        // +0x20
    unsigned char _pad_21[3];
    classCHARACTER *mpStone;                // +0x24
};

class classCOLOSSEUM {
public:
    unsigned char _pad_0[0x2c];
    unsigned char mFree[0x14];              // +0x2c
    int m40;                                // +0x40
    unsigned char _pad_44[4];
    int m48;                                // +0x48
};

extern WORK_MAN_LIST *DAT_004e69e8;

static inline classCHARACTER *pick(classCHARACTER *a, classCHARACTER *b, classCHARACTER *c)
{
    if (a) return a;
    if (b) return b;
    return c;
}

int Colosseum_battle_ctrl_prog02(classCOLOSSEUM *pColo)
{
    EM_BATTLE_CTRL_TEAM_BATTLE_FREE *pFree;
    int i;
    classCHARACTER *pSadr;
    classCHARACTER *pMadr;
    classCHARACTER *pLadr;
    WORK_MAN_LIST *pList;
    classCHARACTER *pChar;

    pFree = (EM_BATTLE_CTRL_TEAM_BATTLE_FREE *)pColo->mFree;
    for (i = 0; i < 2; i++) {
        if (pFree->mpTarget[i] && ((pFree->mpTarget[i]->mBe_flag & 8) || pFree->mpTarget[i]->mLife < 0)) {
            pFree->mpTarget[i] = 0;
        }
        if (pFree->mpNext[i] && ((pFree->mpNext[i]->mBe_flag & 8) || pFree->mpNext[i]->mLife < 0)) {
            pFree->mpNext[i] = 0;
            ((int *)pFree)[i + 6] = 0;
        }
    }
    if (!pFree->mpTarget[1]) {
        if (pFree->mpNext[1]) {
            pFree->mpTarget[1] = pFree->mpNext[1];
            pFree->mpNext[1] = 0;
            pColo->m48 = 0;
        } else {
            pSadr = 0;
            pMadr = 0;
            pLadr = 0;
            for (pList = DAT_004e69e8; pList; pList = pList->mpNext) {
                pChar = pList->mpWork;
                if (pChar->mBe_flag & 8) continue;
                if (pChar->mTeam_flag != 1) continue;
                if (pChar->mLife < 0) continue;
                switch (pChar->mTeam_attr & 7) {
                case 0:
                    if (!pSadr) pSadr = pChar;
                    break;
                case 1:
                    if (!pMadr) pMadr = pChar;
                    break;
                case 2:
                    if (!pLadr) pLadr = pChar;
                    break;
                case 3:
                    break;
                }
            }
            pFree->mpTarget[1] = pick(pMadr, pSadr, pLadr);
        }
    }
    if (pFree->mpStone && ((pFree->mpStone->mBe_flag & 8) || (pFree->mpStone->mCondition2 & 0x400000000))) {
        pColo->m40 = 0;
        pFree->mpStone = 0;
        pFree->m20++;
    }
    return 0;
}

#endif
