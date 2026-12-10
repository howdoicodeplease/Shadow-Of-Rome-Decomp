// Recovered from ctrl39.cpp: ctrl39_move at 0x4000b0, 284 bytes.
// exact; inner single-case switch

#ifndef RECOVERED_CTRL39_MOVE_CPP
#define RECOVERED_CTRL39_MOVE_CPP

struct WORK {
    unsigned char mBe_flag;
    unsigned char m1;
    unsigned char mId;
    char pad3[0x18 - 3];
    unsigned char m18;
    char pad19[0x397 - 0x19];
    signed char m397;
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *next;
    WORK *pWork;
};

class classCTRL {
public:
    char pad0[0x15];
    unsigned char mRno1;
    unsigned char mRno2;
    unsigned char mRno3;
    void ctrl_free();
};

extern WORK_MAN_LIST *DAT_004e69f0;
extern WORK_MAN_LIST *DAT_004e6a00;

void ctrl39_move(classCTRL *pCtrl)
{
    WORK *pWork;
    WORK_MAN_LIST *pList;
    int flag;

    switch (pCtrl->mRno1) {
    case 0:
        pCtrl->mRno1 = 1;
        pCtrl->mRno2 = 0;
        pCtrl->mRno3 = 0;
    case 1:
        switch (pCtrl->mRno2) {
        case 0:
        flag = 0;
        for (pList = DAT_004e69f0; pList; pList = pList->next) {
            pWork = pList->pWork;
            if (pWork->mBe_flag && pWork->mId == 183 && pWork->m397 == 2) {
                flag = 1;
                break;
            }
        }
        if (flag == 1) {
            pCtrl->mRno2 = 1;
            for (pList = DAT_004e6a00; pList; pList = pList->next) {
                if (pList->pWork->mBe_flag && pList->pWork->mId == 193)
                    pList->pWork->m18 = 1;
            }
        }
        break;
        }
        break;
    case 2:
        pCtrl->ctrl_free();
        break;
    }
}

#endif
