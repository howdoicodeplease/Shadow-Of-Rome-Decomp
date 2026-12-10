// Recovered from c_efc17.cpp: efc_em58_pckt_move at 0x2f08e0, 416 bytes.
// group2: efc_em58_pckt_move (fade in/wait/out switch)

// efc_em58_pckt_move at 0x2f08e0, 416 bytes.

#ifndef RECOVERED_EFC_EM58_PCKT_MOVE_CPP
#define RECOVERED_EFC_EM58_PCKT_MOVE_CPP

struct EFC_PCKT_HEAD {
    unsigned char _pad_0[6];
    unsigned char mAlpha;               // +0x06
};

struct EFC17_PCKT_FREE {
    unsigned char mNo;                  // +0x00
    unsigned char mRno;                 // +0x01
    short mTimer;                       // +0x02
    short mSpd;                         // +0x04
    short mRot_spd;                     // +0x06
};

struct EFC_PCKT_POLYGON {
    EFC_PCKT_HEAD mHead;                // +0x00
    unsigned char _pad_7;
    EFC17_PCKT_FREE mFree;              // +0x08
    unsigned char _pad_10[0x1b - 0x10];
    unsigned char mA;                   // +0x1b
    unsigned short mSize;               // +0x1c
    unsigned short mRot;                // +0x1e
};

struct EFC17_PCKT_PARAM {
    unsigned char _pad_0[0xc];
    unsigned short mIn_time;            // +0x0c
    unsigned short mWait_time;          // +0x0e
    unsigned short mOut_time;           // +0x10
    unsigned char _pad_12[0x20 - 0x12];
};

extern EFC17_PCKT_PARAM DAT_004660f0[];

unsigned int efc_em58_pckt_move(EFC_PCKT_HEAD *pHead)
{
    EFC_PCKT_POLYGON *pPckt;
    EFC17_PCKT_FREE *pFree;
    EFC17_PCKT_PARAM *pParam;
    int temp;

    pPckt = (EFC_PCKT_POLYGON *)pHead;
    pFree = &pPckt->mFree;
    pParam = &DAT_004660f0[pFree->mNo];
    switch (pFree->mRno) {
    case 0:
        if (++pFree->mTimer >= pParam->mIn_time) {
            pPckt->mA = pHead->mAlpha;
            pFree->mTimer = pParam->mWait_time;
            pFree->mRno = 1;
            break;
        }
        temp = pHead->mAlpha * pFree->mTimer / pParam->mIn_time;
        if (temp < pHead->mAlpha) {
            pPckt->mA = temp;
            break;
        }
        pPckt->mA = pHead->mAlpha;
        pFree->mTimer = pParam->mWait_time;
        pFree->mRno = 1;
        break;
    case 1:
        if (--pFree->mTimer <= 0) {
            pFree->mTimer = pParam->mOut_time;
            pFree->mRno = 2;
        }
        break;
    case 2:
        if (--pFree->mTimer <= 0)
            return 0;
        temp = pHead->mAlpha * pFree->mTimer / pParam->mOut_time;
        if (temp == 0)
            return 0;
        pPckt->mA = temp;
        break;
    }
    temp = pPckt->mSize + pFree->mSpd;
    if (temp <= 0)
        return 0;
    pPckt->mSize = temp;
    pPckt->mRot = (unsigned short)(pPckt->mRot + pFree->mRot_spd) & 0xfff;
    return 1;
}

#endif
