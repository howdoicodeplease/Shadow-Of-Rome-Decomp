// Recovered from c_efc03.cpp: efc_set_pckt_gen_polygon_move_common at 0x1793a0, 968 bytes.
// Fable clean C

#ifndef RECOVERED_EFC_SET_PCKT_GEN_POLYGON_MOVE_COMMON_CPP
#define RECOVERED_EFC_SET_PCKT_GEN_POLYGON_MOVE_COMMON_CPP

// efc_set_pckt_gen_polygon_move_common at 0x1793a0: alpha fade in, keep and
// out, the life count, the frame list step and the colour animation of a
// generated polygon packet.

struct EFC_FRAME {
    unsigned char m0;
    unsigned char m1;
    unsigned char mNum;             // +0x2
    unsigned char mFlag;            // +0x3
};

class classEFC_COL_ANM {
public:
    unsigned char mAttr;            // +0x0
    unsigned char mSpd;             // +0x1
    signed char mStep;              // +0x2
    unsigned char mNo;              // +0x3
    unsigned int *mpCol;            // +0x4
};

struct EFC_PCKT_GEN_POLYGON {
    unsigned char _pad_0[6];
    unsigned char mAlpha_max;       // +0x6
    unsigned char mAlpha_add;       // +0x7
    classEFC_COL_ANM mAnm;          // +0x8
    unsigned char _pad_10;
    unsigned char mFrame_cnt;       // +0x11
    unsigned char _pad_12[2];
    EFC_FRAME *mpFrame;             // +0x14
    union {
        unsigned int mCol;          // +0x18
        unsigned char mRgba[4];
    };
    unsigned char _pad_1c[0x50 - 0x1c];
    unsigned char mMode;            // +0x50
    unsigned char mFlag;            // +0x51
    unsigned short mTimer;          // +0x52
    unsigned short mLife;           // +0x54
    unsigned short mIn_time;        // +0x56
    unsigned short mKeep_time;      // +0x58
    unsigned short mOut_time;       // +0x5a
};

#define ALPHA pPckt->mRgba[3]

static inline int frame_step(EFC_PCKT_GEN_POLYGON *p)
{
    EFC_FRAME *pF;
    unsigned char *pCnt = &p->mFrame_cnt;
    EFC_FRAME **ppFrame;
    if (--*pCnt == 0) {
        p->mpFrame++;
        pF = p->mpFrame;
        ppFrame = &p->mpFrame;
        if (pF->mNum == 0) return 0;
        if (pF->mFlag & 0x10) {
            *ppFrame = pF - pF->mNum;
            *pCnt = (*ppFrame)->mNum;
        } else {
            *pCnt = pF->mNum;
        }
    }
    return 1;
}

unsigned int efc_set_pckt_gen_polygon_move_common(EFC_PCKT_GEN_POLYGON *pPckt)
{
    classEFC_COL_ANM *pAnm;
    int temp;
    int disp;

    pAnm = &pPckt->mAnm;
    switch (pPckt->mMode) {
    case 0:
        if ((temp = ALPHA + pPckt->mAlpha_add) < pPckt->mAlpha_max) {
            ALPHA = temp;
        } else {
            ALPHA = pPckt->mAlpha_max;
            pPckt->mTimer = pPckt->mKeep_time;
            pPckt->mMode = 2;
        }
        break;
    case 1:
        if (++pPckt->mTimer == pPckt->mIn_time) {
            ALPHA = pPckt->mAlpha_max;
            pPckt->mTimer = pPckt->mKeep_time;
            pPckt->mMode = 2;
        } else {
            temp = pPckt->mAlpha_max * pPckt->mTimer / pPckt->mIn_time;
            if (temp < pPckt->mAlpha_max) {
                ALPHA = temp;
            } else {
                ALPHA = pPckt->mAlpha_max;
                pPckt->mTimer = pPckt->mKeep_time;
                pPckt->mMode = 2;
            }
        }
        break;
    case 2:
        if (pPckt->mTimer) {
            pPckt->mTimer--;
            break;
        }
        if ((pPckt->mTimer = pPckt->mOut_time) == 0) {
            pPckt->mMode = 5;
            break;
        }
        pPckt->mAlpha_max = ALPHA;
        pPckt->mAlpha_add = 1;
        if (ALPHA < pPckt->mOut_time) {
            pPckt->mMode = 4;
            break;
        }
        if (ALPHA % pPckt->mOut_time == 0)
            pPckt->mMode = 3;
        else
            pPckt->mMode = 4;
        pPckt->mAlpha_add = ALPHA / pPckt->mOut_time;
        break;
    case 3:
        if (ALPHA <= pPckt->mAlpha_add) return 0;
        ALPHA -= pPckt->mAlpha_add;
        break;
    case 4:
        if (--pPckt->mTimer == 0) return 0;
        temp = pPckt->mAlpha_max * pPckt->mTimer / pPckt->mOut_time;
        if (temp == 0) return 0;
        ALPHA = temp;
        break;
    case 5:
        break;
    }
    if (--pPckt->mLife == 0) return 0;
    if (pPckt->mFlag & 3) {
        if (pPckt->mFlag & 2) {
            pPckt->mFlag &= ~2;
        } else if (!frame_step(pPckt)) {
            return 0;
        }
    }
    disp = (pAnm->mAttr & 0x40) != 0;
    if (disp) {
        if (--pAnm->mStep <= 0) {
            unsigned int no = pAnm->mNo + pAnm->mSpd;
            unsigned int mask = 255 >> ((pAnm->mAttr & 0x30) >> 4);
            if (mask < no) {
                if (pAnm->mAttr & 0x80) {
                    no = no - mask - 1;
                } else {
                    no = mask;
                    pAnm->mAttr &= ~0x40;
                }
            }
            pAnm->mNo = no;
            pAnm->mStep = pAnm->mAttr & 0xf;
        }
        pPckt->mCol = (pPckt->mCol & 0xff000000) | (pAnm->mpCol[pAnm->mNo] & 0xffffff);
    }
    return 1;
}

#endif
