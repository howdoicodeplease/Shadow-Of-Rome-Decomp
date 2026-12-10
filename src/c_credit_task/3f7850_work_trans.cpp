// Recovered from c_credit_task.cpp: work_trans at 0x3f7850, 560 bytes.

#ifndef RECOVERED_WORK_TRANS_CPP
#define RECOVERED_WORK_TRANS_CPP

class classMESSAGE {
public:
    short mess_print(unsigned short, unsigned char, short, short, unsigned int, unsigned int, unsigned char);
};

class classANM_SPR {
public:
    void spr_gp_disp(unsigned int, unsigned int, int, int, int, int, unsigned int, int, int, unsigned short);
};

struct CREDIT_DATA {
    unsigned char _pad_0[2];
    short mId;                        // +0x2
    signed char mType;                // +0x4
};

struct CREDIT_WORK {
    signed char mFlag;                // +0x0
    unsigned char _pad_1[2];
    unsigned char mAlpha;             // +0x3
    short mX;                         // +0x4
    short mY;                         // +0x6
    unsigned char _pad_8[8];
    CREDIT_DATA *mpData;              // +0x10
};

class classCREDIT_TASK {
public:
    unsigned char _pad_0[8];
    CREDIT_WORK mWork[32];            // +0x8
    unsigned char _pad_288[4];
    classANM_SPR *mpAnm_spr;          // +0x28c
    void work_trans();
};

extern classMESSAGE DAT_004f0830;
extern unsigned char DAT_0055140f;
extern unsigned char DAT_00551404;

static inline void credit_mess(CREDIT_WORK *p, int type)
{
    unsigned char flag;
    if (type == 1)
        flag = DAT_0055140f ? 7 : 6;
    else
        flag = DAT_0055140f ? 4 : 1;
    DAT_004f0830.mess_print(p->mpData->mId, flag, p->mX >> 3, p->mY >> 3, (DAT_00551404 != 1 ? 0x99 : 0x88) | 0x2000e00, 0xfffffc, p->mAlpha);
}

void classCREDIT_TASK::work_trans()
{
    CREDIT_WORK *p = mWork;
    for (int i = 0; i < 32; i++, p++) {
        if (p->mFlag) {
            int type = p->mpData->mType & 0xf;
            switch (type) {
            case 0:
                credit_mess(p, type);
                break;
            case 1:
                credit_mess(p, type);
                break;
            case 2:
                unsigned int col = *(volatile unsigned char *)&p->mAlpha << 24 | 0x808080;
                mpAnm_spr->spr_gp_disp(p->mpData->mId, 20, p->mX << 1, p->mY << 1, 0xfffffc, 3, col, 256, 256, 0);
                break;
            case 3:
                break;
            }
        }
    }
}

#endif
