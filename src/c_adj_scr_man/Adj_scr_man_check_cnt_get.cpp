#ifndef RECOVERED_C_ADJ_SCR_MAN_CHECK_CNT_GET_CPP
#define RECOVERED_C_ADJ_SCR_MAN_CHECK_CNT_GET_CPP

// Recovered from c_adj_scr_man.cpp: Adj_scr_man_check_cnt_get at 0x1447a0,
// 56 bytes.

class classADJ_SCR_MAN {
public:
    unsigned char _pad44[0x44];
    int mCheckCnt;
    int mField48;
    classADJ_SCR_MAN* mpChild;
};

int Adj_scr_man_check_cnt_get(classADJ_SCR_MAN* pMan)
{
    if (pMan->mField48 == 0)
        return pMan->mCheckCnt;
    if (pMan->mpChild == 0)
        return 0;
    return pMan->mpChild->mCheckCnt;
}

#endif
