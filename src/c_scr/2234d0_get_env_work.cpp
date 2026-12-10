// Recovered from c_scr.cpp: get_env_work at 0x2234d0, 688 bytes.
// group3 clean C

#ifndef RECOVERED_GET_ENV_WORK_CPP
#define RECOVERED_GET_ENV_WORK_CPP

class QWORD { public: unsigned long I64[2]; };
class MD_SCR_GROUP_ENV;

struct MD_SCR_ENV_INFO {
    unsigned char m0, m1, mFog, mClamp;
    unsigned int m4;
};

struct MD_SCR_GROUP {
    float mPos[4];
    unsigned char m10[0xc];
    unsigned int mFlag;
    unsigned char m20[4];
    unsigned char mEnv_num;
    unsigned char m25[0x15];
    unsigned char mCtx;
    unsigned char m3b[0x15];
};

struct MD_SCR_WORK {
    unsigned char mDisp;
    unsigned char mEnv_num;
    unsigned char m2[2];
    unsigned int mFlag;
    void *mpTag;
    unsigned char **mpEnv;
    unsigned int m10;
    struct { MD_SCR_ENV_INFO *mpInfo; unsigned int m4; } *mpGenv;
    unsigned char m18[8];
    unsigned int m20;
    unsigned char m24[0x4c];
    float mPos[4];
    float *mpPos;
    unsigned char m84[2];
    unsigned char mCtx;
    unsigned char m87[9];
    unsigned long mTag[8];
    unsigned int mGif[12];
    unsigned char m100[0x80];
};

class classMODEL_SCR {
public:
    unsigned char m0[0x68];
    unsigned short mGroup_num;
    unsigned char m6a[0xe];
    unsigned char *mpData;
    MD_SCR_WORK *mpWork;
    unsigned char *get_env_work(unsigned char *pBuf);
    void set_group_env_def(MD_SCR_GROUP_ENV *pBuf, unsigned int fog, unsigned int clamp);
};

unsigned char *classMODEL_SCR::get_env_work(unsigned char *pBuf)
{
    MD_SCR_WORK *pWork = mpWork;
    MD_SCR_GROUP *pGroup = (MD_SCR_GROUP *)(mpData + 0x10);
    MD_SCR_GROUP *pEnd = pGroup + mGroup_num;

    do {
        unsigned int i; unsigned int num; unsigned char **pSlot;
        pWork->mDisp = 1;
        pWork->mFlag = 0;
        pWork->m10 = 0;
        num = pGroup->mEnv_num;
        pWork->mEnv_num = num;
        pWork->mpEnv = (unsigned char **)pBuf;
        pSlot = (unsigned char **)pBuf;
        pWork->mpPos = pWork->mPos;
        pWork->m20 = 0;
        pWork->mPos[0] = pGroup->mPos[0];
        pWork->mPos[1] = pGroup->mPos[1];
        pWork->mPos[2] = pGroup->mPos[2];
        pWork->mPos[3] = pGroup->mPos[3];
        if (pGroup->mFlag & 8) pWork->mFlag |= 4;
        if (pGroup->mFlag & 4) pWork->mFlag |= 8;
        if (pGroup->mFlag & 2) pWork->mFlag |= 2;
        pBuf += num * 4;
        pBuf += ((unsigned int)pBuf & 0xf) ? 16 - ((unsigned int)pBuf & 0xf) : 0;
        pWork->mpTag = pWork->mTag;
        pWork->mTag[0] = 0x1000000000008003UL;
        pWork->mTag[1] = 0xe;
        pWork->mTag[2] = 0x5020b;
        pWork->mTag[3] = 0x47;
        pWork->mTag[4] = 0x44;
        pWork->mTag[5] = 0x42;
        pWork->mTag[6] = 0x3c;
        pWork->mTag[7] = 0;
        pWork->mGif[0] = 0x1000404;
        pWork->mGif[1] = 0x20000000;
        pWork->mGif[2] = 0xffffffcf;
        pWork->mGif[3] = 0x700103ee;
        pWork->mCtx = ((((unsigned int)pWork >> 12) ^ ((unsigned int)pWork >> 4)) % 59 + 1) | 0x80;
        unsigned int ctx = pGroup->mCtx;
        if (ctx) pWork->mGif[4] = (ctx + 0xf7) | 0x80;
        else pWork->mGif[4] = pWork->mCtx;
        pWork->mGif[5] = 0x20000000;
        pWork->mGif[6] = 0;
        pWork->mGif[7] = 0x6c0103ef;
        pWork->mGif[8] = 0x43000000;
        pWork->mGif[9] = 0x43000000;
        pWork->mGif[10] = 0x43000000;
        pWork->mGif[11] = 0xff0;
        i = 0;
        do {
            MD_SCR_ENV_INFO *pInfo = pWork->mpGenv[i].mpInfo;
            *pSlot++ = pBuf;
            set_group_env_def((MD_SCR_GROUP_ENV *)pBuf, pInfo->mFog, pInfo->mClamp);
            pBuf += 0x40;
        } while (++i < num);
        pGroup++;
        pWork++;
    } while (pGroup < pEnd);
    return pBuf;
}

#endif
