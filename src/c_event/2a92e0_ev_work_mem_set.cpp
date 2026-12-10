// Recovered from c_event.cpp: ev_work_mem_set at 0x2a92e0, 2204 bytes.
// classEVENT::ev_work_mem_set; rodata 0x4a0530; scale=(float)data; scale/=1000.0f for f1; int temp for sh+cvt

// Recovered from c_event.cpp: ev_work_mem_set at 0x2a92e0, 2204 bytes.
// classEVENT::ev_work_mem_set: event script command that writes one member of the current work (scale, angles, hand parts, chain params)

#ifndef RECOVERED_EV_WORK_MEM_SET_CPP
#define RECOVERED_EV_WORK_MEM_SET_CPP

class classMODEL;
class classMODEL_BASE;
class classMOTION_SPLINE;

class EV_CHAIN_WORK {
public:
    unsigned char _pad_0[32];
    float m20;                      // +0x20
    float m24;                      // +0x24
    float m28;                      // +0x28
    float m2c;
    float m30;                      // +0x30
    float m34;                      // +0x34
    float m38;                      // +0x38
};

class EV_OBJ_WORK {
public:
    unsigned char mBe_flag;
    unsigned char mKind;                // +0x1
    unsigned char _pad_2[2];
    unsigned char m4;                   // +0x4
    unsigned char m5;                   // +0x5
    unsigned short mDisp_flag;          // +0x6
    unsigned char _pad_8[0x50 - 8];
    unsigned char mModel[0xb2 - 0x50];  // +0x50
    short mAng_y;                       // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;       // +0x21c
    unsigned char _pad_220[0x22c - 0x220];
    EV_CHAIN_WORK *mpChain;             // +0x22c
    unsigned char _pad_230[0x260 - 0x230];
    float mScale[3];                    // +0x260
    unsigned char _pad_26c[0x6a0 - 0x26c];
    short m6a0;                         // +0x6a0
    short m6a2;                         // +0x6a2
    unsigned char _pad_6a4[5];
    unsigned char m6a9;                 // +0x6a9
    short m6aa;                         // +0x6aa
    short m6ac;                         // +0x6ac
    short m6ae;                         // +0x6ae
    unsigned char _pad_6b0[4];
    float m6b4;                         // +0x6b4
    float m6b8;                         // +0x6b8
    float m6bc;                         // +0x6bc
};

class classEVENT {
public:
    unsigned char _pad_0[0x284];
    unsigned int mFlag;                 // +0x284
    unsigned char _pad_288[0x2b0 - 0x288];
    unsigned char *mpCode;              // +0x2b0
    unsigned char _pad_2b4[4];
    EV_OBJ_WORK *mpWork;                // +0x2b8
    int ev_work_mem_set(void);
};

extern int DAT_004650b0[];
extern int DAT_004650a0[];

extern "C" {
void model_scale(classMODEL_BASE *);
void parts_disp_right_hand(classMODEL *, int);
void parts_disp_left_hand(classMODEL *, int);
void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
}

#define EV_WORD (mpCode[0] | (mpCode[1] << 8))
#define EV_OK ((int)mpWork != -1 && !(mFlag & 0x802))
#define EV_OK2 (!(mFlag & 0x802))

inline void work_m4_set(EV_OBJ_WORK *pWork, unsigned char no)
{
    if ((int)pWork != -1) {
        pWork->m4 = no;
    }
}

int classEVENT::ev_work_mem_set(void)
{
    float scale;
    int data;

    mpCode++;
    switch (*mpCode++) {
    case 0:
        if (EV_OK) {
            if (mpCode[0] != 0) {
                mpWork->mDisp_flag |= 2;
            } else {
                mpWork->mDisp_flag &= ~2;
            }
        }
        mpCode += 2;
        break;
    case 1:
        if (EV_OK2) {
            data = EV_WORD;
            scale = (float)data;
            scale /= 1000.0f;
            if (mpWork->mKind == 3) {
                mpWork->m6b4 = scale;
            } else {
                mpWork->mScale[0] = scale;
                mpWork->mScale[1] = scale;
                mpWork->mScale[2] = scale;
                model_scale((classMODEL_BASE *)mpWork->mModel);
            }
        }
        mpCode += 2;
        break;
    case 2:
        if (EV_OK) {
            mpWork->m6aa = EV_WORD;
            mpWork->m6a9 = 1;
        }
        mpCode += 2;
        break;
    case 3:
        if (EV_OK) {
            mpWork->m6ac = EV_WORD;
            mpWork->m6a9 = 1;
        }
        mpCode += 2;
        break;
    case 4:
        if (EV_OK) {
            mpWork->m6ae = EV_WORD;
            mpWork->m6a9 = 1;
        }
        mpCode += 2;
        break;
    case 5:
        if (EV_OK) {
            data = (short)EV_WORD * 4096 / 360;
            mpWork->mAng_y = data;
            mpWork->m6bc = data;
        }
        mpCode += 2;
        break;
    case 6:
        if (EV_OK2) {
            mpWork->m6a0 = EV_WORD;
        }
        mpCode += 2;
        break;
    case 7:
        if (EV_OK2) {
            mpWork->m6b8 = 4096.0f * (short)EV_WORD / 21600.0f;
        }
        mpCode += 2;
        break;
    case 8:
        if (EV_OK) {
            mpWork->m5 = EV_WORD;
        }
        mpCode += 2;
        break;
    case 9:
        if (EV_OK) {
            work_m4_set(mpWork, EV_WORD);
        }
        mpCode += 2;
        break;
    case 10:
        if (EV_OK) {
            parts_disp_right_hand((classMODEL *)mpWork->mModel, DAT_004650b0[(unsigned char)EV_WORD]);
        }
        mpCode += 2;
        break;
    case 11:
        if (EV_OK) {
            parts_disp_left_hand((classMODEL *)mpWork->mModel, DAT_004650a0[(unsigned char)EV_WORD]);
        }
        mpCode += 2;
        break;
    case 14:
        if (EV_OK2) {
            mpWork->m6a2 = EV_WORD;
        }
        mpCode += 2;
        break;
    case 15:
        if (EV_OK2) {
            frame_add_set(mpWork->mpMotion, (EV_WORD << 8) / 100, 0);
        }
        mpCode += 2;
        break;
    case 16:
        if (EV_OK) {
            EV_CHAIN_WORK *pChain = mpWork->mpChain;
            short param = EV_WORD;

            if (pChain != 0) {
                pChain->m20 = 6.2831855f * (param / 360.0f);
            }
        }
        mpCode += 2;
        break;
    case 17:
        if (EV_OK) {
            EV_CHAIN_WORK *pChain = mpWork->mpChain;
            short param = EV_WORD;

            if (pChain != 0) {
                pChain->m24 = 6.2831855f * (param / 360.0f);
            }
        }
        mpCode += 2;
        break;
    case 18:
        if (EV_OK) {
            EV_CHAIN_WORK *pChain = mpWork->mpChain;
            short param = EV_WORD;

            if (pChain != 0) {
                pChain->m28 = param / 100.0f;
            }
        }
        mpCode += 2;
        break;
    case 19:
        if (EV_OK) {
            EV_CHAIN_WORK *pChain = mpWork->mpChain;
            short param = EV_WORD;

            if (pChain != 0) {
                pChain->m30 = param / 100.0f;
            }
        }
        mpCode += 2;
        break;
    case 20:
        if (EV_OK) {
            EV_CHAIN_WORK *pChain = mpWork->mpChain;
            short param = EV_WORD;

            if (pChain != 0) {
                pChain->m34 = param / 100.0f;
            }
        }
        mpCode += 2;
        break;
    case 21:
        if (EV_OK) {
            EV_CHAIN_WORK *pChain = mpWork->mpChain;
            short param = EV_WORD;

            if (pChain != 0) {
                pChain->m38 = param / 100.0f;
            }
        }
        mpCode += 2;
        break;
    default:
        mpCode += 2;
        break;
    }
    return 1;
}

#endif
