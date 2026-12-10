#ifndef RECOVERED_C_ADJ_SCR_MAN_CHECK_CNT_ADD_CPP
#define RECOVERED_C_ADJ_SCR_MAN_CHECK_CNT_ADD_CPP

// Recovered from c_adj_scr_man.cpp: Adj_scr_man_check_cnt_add at 0x144760,
// 56 bytes. Adds to the check counter on this manager and on its child.

class classADJ_SCR_MAN {
public:
    unsigned char _pad44[0x44];
    int mCheckCnt;              /* 0x44 */
    int mField48;               /* 0x48 */
    classADJ_SCR_MAN* mpChild;  /* 0x4c */
};

void Adj_scr_man_check_cnt_add(classADJ_SCR_MAN* pMan, int add)
{
    if (pMan->mField48 == 0)
        pMan->mCheckCnt += add;
    classADJ_SCR_MAN* p = pMan->mpChild;
    if (p != 0)
        p->mCheckCnt += add;
}

#endif
