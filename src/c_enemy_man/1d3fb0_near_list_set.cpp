// Recovered from c_enemy_man.cpp: near_list_set at 0x1d3fb0, 232 bytes.
// near_list_set matched (group2)

#ifndef RECOVERED_NEAR_LIST_SET_CPP
#define RECOVERED_NEAR_LIST_SET_CPP

// classENEMY_MAN::near_list_set at 0x1d3fb0 (c_enemy_man.cpp).

class classEMNPC_CORE;

struct ENEMY_NEAR_LIST {
    classEMNPC_CORE * pEm;         // +0x0
    float Dis;                     // +0x4
    unsigned char Flag;            // +0x8
    unsigned char _pad_9[3];
    ENEMY_NEAR_LIST * pPrev;       // +0xc
    ENEMY_NEAR_LIST * pNext;       // +0x10
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x6c];
    ENEMY_NEAR_LIST mNear_list[16]; // +0x6c
    ENEMY_NEAR_LIST * mpNear_top;  // +0x1ac
    short mNear_num;               // +0x1b0
    ENEMY_NEAR_LIST * near_list_set(classEMNPC_CORE * pEm, float dis);
};

ENEMY_NEAR_LIST * classENEMY_MAN::near_list_set(classEMNPC_CORE * pEm, float dis)
{
    ENEMY_NEAR_LIST * pList;
    ENEMY_NEAR_LIST * pList2;
    ENEMY_NEAR_LIST * pList3;
    int flag;

    if (mNear_num >= 16) {
        return 0;
    }
    pList = &mNear_list[mNear_num];
    pList->pEm = pEm;
    pList->Dis = dis;
    pList->Flag = 0;
    if (mNear_num != 0) {
        flag = 0;
        for (pList2 = mpNear_top; pList2; pList2 = pList2->pNext) {
            if (pList2->Dis > dis) {
                pList3 = pList2->pPrev;
                pList->pPrev = pList3;
                pList->pNext = pList2;
                if (pList3) {
                    pList3->pNext = pList;
                } else {
                    mpNear_top = pList;
                }
                pList2->pPrev = pList;
                flag = 1;
                break;
            }
            pList3 = pList2;
        }
        if (!flag) {
            pList3->pNext = pList;
            pList->pPrev = pList3;
        }
    } else {
        mpNear_top = pList;
    }
    mNear_num++;
    return pList;
}

#endif
