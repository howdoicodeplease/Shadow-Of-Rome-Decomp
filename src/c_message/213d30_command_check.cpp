// Recovered from c_message.cpp: command_check at 0x213d30, 5104 bytes.
// classMESSAGE::command_check, group2 (shuffle-finished)

#ifndef RECOVERED_COMMAND_CHECK_CPP
#define RECOVERED_COMMAND_CHECK_CPP

// classMESSAGE::command_check at 0x213d30 (c_message.cpp)

class classSCENARIO;

struct tagMOJIDATAINFO {
    signed char mCode;              // +0x0
    signed char mSub;               // +0x1
    unsigned short mParam;          // +0x2
    unsigned char mAttr;            // +0x4
    unsigned char mFlag;            // +0x5
};

struct FONT_PRIM_INFO {
    unsigned int mAttr;             // +0x00
    unsigned char _pad_4[0x14];
};

struct tagMESS_TEX_INFO {
    void * mpTex[4];                // +0x00
    short mPitch;                   // +0x10
    short mHeight;                  // +0x12
};

struct classMESSDATA {
    tagMOJIDATAINFO * mpMes_data;   // +0x00
    tagMOJIDATAINFO ** mppMess_list; // +0x04
    unsigned int mMess_num;         // +0x08
    unsigned int mData_size;        // +0x0c
    tagMESS_TEX_INFO mTex;          // +0x10
    char _pad_24[0x34 - 0x24];
};

struct MESS_QUEUE {
    short mMess_id;                 // +0x0
    unsigned char mList_no;         // +0x2
    unsigned char mFlag;            // +0x3
    tagMOJIDATAINFO * mpData;       // +0x4
};

struct SEL_INFO {
    unsigned char mType;            // +0x0
    unsigned char mNum;             // +0x1
    unsigned char _pad_2[2];
    short mX;                       // +0x4
    short mY;                       // +0x6
    unsigned char _pad_8[4];
    unsigned short mParam;          // +0xc
    unsigned char _pad_e[2];
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x3fd8];
    MESS_QUEUE mQueue[16];          // +0x3fd8
    unsigned char _pad_4058[0x4c58 - 0x4058];
    MESS_QUEUE mNow;                // +0x4c58
    FONT_PRIM_INFO * mpFont;        // +0x4c60
    classMESSDATA mData[10];        // +0x4c64
    MESS_QUEUE * mpQueue_out;       // +0x4e6c
    unsigned int _pad_4e70;
    FONT_PRIM_INFO * mpCenter;      // +0x4e74
    tagMOJIDATAINFO * mpNow_data;   // +0x4e78
    SEL_INFO mSel[8];               // +0x4e7c
    unsigned char mList_no;         // +0x4efc
    unsigned char m4efd;            // +0x4efd
    unsigned char m4efe;            // +0x4efe
    unsigned char _pad_4eff[3];
    unsigned char mFlag;            // +0x4f02
    unsigned char m4f03;            // +0x4f03
    unsigned char mSel_num;         // +0x4f04
    unsigned char mSel_no;          // +0x4f05
    unsigned char m4f06;            // +0x4f06
    unsigned char m4f07;            // +0x4f07
    unsigned char _pad_4f08[6];
    short m4f0e;                    // +0x4f0e
    short _pad_4f10;
    short mQueue_num;               // +0x4f12
    short mFont_num;                // +0x4f14
    short m4f16;                    // +0x4f16
    unsigned char _pad_4f18[8];
    short m4f20;                    // +0x4f20
    short m4f22;                    // +0x4f22
    short m4f24;                    // +0x4f24
    short m4f26;                    // +0x4f26
    short m4f28;                    // +0x4f28
    short m4f2a;                    // +0x4f2a
    short m4f2c;                    // +0x4f2c
    short m4f2e;                    // +0x4f2e
    short _pad_4f30;
    short m4f32;                    // +0x4f32
    short _pad_4f34[2];
    short m4f38;                    // +0x4f38
    short m4f3a;                    // +0x4f3a
    short _pad_4f3c[4];
    short m4f44;                    // +0x4f44
    short _pad_4f46[5];
    short m4f50;                    // +0x4f50
    short _pad_4f52;
    unsigned short mDisp_flag;      // +0x4f54
    short _pad_4f56[3];
    unsigned int m4f5c;             // +0x4f5c
    int m4f60;                      // +0x4f60
    int _pad_4f64;
    int m4f68;                      // +0x4f68
    int m4f6c;                      // +0x4f6c
    short _pad_4f70[3];
    short m4f76;                    // +0x4f76
    short m4f78;                    // +0x4f78
    short m4f7a;                    // +0x4f7a
    short m4f7c;                    // +0x4f7c
    short m4f7e;                    // +0x4f7e
    short _pad_4f80;
    short m4f82;                    // +0x4f82
    short _pad_4f84;
    short m4f86;                    // +0x4f86
    short m4f88;                    // +0x4f88
    short m4f8a;                    // +0x4f8a
    short m4f8c;                    // +0x4f8c
    tagMOJIDATAINFO * command_check(tagMOJIDATAINFO * pData, unsigned char list_no);
};

struct SCENARIO_WORK {
    unsigned int mGold[3];          // +0x000
    unsigned char _pad_c[2312 - 12];
    unsigned char mCnt[32];         // +0x908
    unsigned char _pad_928[0xcc4 - 0x928];
    unsigned short mBtl_flag;       // +0xcc4
    unsigned char _pad_cc6[0xf30 - 0xcc6];
    unsigned short mSce_no;         // +0xf30
};

struct WEP_TBL {
    short mId;
    short _pad[3];
};

struct DAT_4BE200 {
    unsigned char _pad_0[340];
    WEP_TBL mWep[13];               // +0x154
};

extern SCENARIO_WORK DAT_00551c00;
extern DAT_4BE200 DAT_004be200;
extern unsigned short DAT_004be338;
extern unsigned char DAT_00551402;
extern unsigned char DAT_00551404;
extern unsigned char DAT_00551412;
extern unsigned int DAT_004ea16c;

extern "C" void mess_stream_stop(void);
extern "C" void FUN_00125ba0(void *, void *, unsigned int);
extern "C" FONT_PRIM_INFO * centering(classMESSAGE *, FONT_PRIM_INFO *, FONT_PRIM_INFO *);
extern "C" unsigned char item_add(classSCENARIO *, int, unsigned int, unsigned char);
extern "C" unsigned char item_sub(classSCENARIO *, int, unsigned int, unsigned char);
extern "C" unsigned char item_check(classSCENARIO *, int, unsigned int);
extern "C" int Item_mess_queue(unsigned char, int, unsigned int);
extern "C" int tutorial_only_check(classMESSAGE *, short, unsigned char);
extern "C" int set(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" int queue(classMESSAGE *, short, unsigned char, unsigned int);
extern "C" int mess_voice_call(unsigned short);
extern "C" int mess_se_call(unsigned short);
extern "C" int mess_stream_call(unsigned short);
extern "C" tagMOJIDATAINFO * font_prim_move_sub(classMESSAGE *, tagMOJIDATAINFO *, unsigned char);
extern "C" unsigned char spbg_letter_num_get(classMESSAGE *, tagMOJIDATAINFO *);

#define SCE_TYPE ((DAT_004be338 >> 4) & 0xf)
#define SCE_NO ((SCE_TYPE == 0 || SCE_TYPE == 3) ? 0 : (SCE_TYPE == 1 ? 1 : 2))
#define IS_CTRL(p, c) (((p)->mFlag & 4) && (p)->mCode == (c))
static inline tagMOJIDATAINFO * skip_to(tagMOJIDATAINFO * p, int c) { for (;; p++) { if (IS_CTRL(p, 1)) break; if (IS_CTRL(p, c)) break; } return p; }
#define SKIP_TO(c) pData = skip_to(pData, c)
#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline void item_sub_abs(unsigned int item_no, int num)
{
    item_sub((classSCENARIO *)&DAT_00551c00, SCE_NO, item_no, num < 0 ? -num : num);
}

static inline void gold_add(unsigned char no, short gold)
{
    if (DAT_00551c00.mGold[no] < 99999 - gold) {
        DAT_00551c00.mGold[no] = DAT_00551c00.mGold[no] + gold;
    } else {
        DAT_00551c00.mGold[no] = 99999;
    }
}

static inline void gold_sub(unsigned char no, short gold)
{
    if (DAT_00551c00.mGold[no] >= ABS(gold)) {
        DAT_00551c00.mGold[no] -= ABS(gold);
    } else {
        DAT_00551c00.mGold[no] = 0;
    }
}

tagMOJIDATAINFO * classMESSAGE::command_check(tagMOJIDATAINFO * pData, unsigned char list_no)
{
    tagMESS_TEX_INFO * pTi = &mData[list_no].mTex;
    int ret = 0;

    do {
        switch (pData->mCode) {
        case 0:
        case 1:
        case 2:
            if (mpQueue_out->mFlag & 2) {
                if (!(mpQueue_out->mFlag & 0x10)) {
                    mess_stream_stop();
                }
                FUN_00125ba0(&mNow, mpQueue_out, 8);
                if (mQueue_num > 0) {
                    mQueue_num--;
                    mpQueue_out->mFlag = 0;
                    mpQueue_out++;
                    if (mpQueue_out >= &mQueue[16]) {
                        mpQueue_out -= 16;
                    }
                }
                if (mQueue_num > 0) {
                    pData = mpQueue_out->mpData;
                    mpNow_data = pData;
                    goto next;
                }
                m4f60 = 0;
                return 0;
            }
            m4f60 = 0;
            return 0;
        case 3:
            if (mDisp_flag & 1) {
                mpCenter = centering(this, mpCenter, &mpFont[mFont_num] - 1);
            }
            m4f2c = m4f28;
            m4f2e += (short)(m4f20 + (pTi->mHeight * m4f3a >> 3));
            m4f22++;
            if (!(mDisp_flag & 0x1000) && m4f22 >= 3) {
                m4f50 -= (short)(m4f20 + (pTi->mHeight * m4f3a >> 3));
            }
            break;
        case 4:
            m4efd = 8;
            ret = 1;
            m4efe = 0;
            m4f60 = 0;
            break;
        case 5:
            m4efd = 5;
            m4efe = 0;
            m4f60 = 0;
            m4f68 = 0x200001;
            ret = 1;
            break;
        case 6:
            m4efd = 5;
            pData++;
            m4efe = 0;
            m4f60 = 0;
            switch (pData->mParam) {
            case 0:
                m4f68 = 0;
                break;
            case 1:
                m4f68 = 2;
                break;
            case 2:
                m4f68 = 64;
                break;
            default:
                m4f68 = 0x200001;
                break;
            }
            m4f6c = 0;
            ret = 1;
            break;
        case 9:
            pData++;
            ret = 1;
            m4f60 = pData->mParam;
            mDisp_flag |= 0x400;
            m4efd = 4;
            m4efe = 0;
            break;
        case 8:
            pData++;
            ret = 1;
            m4f60 = pData->mParam;
            m4efd = 4;
            m4efe = 0;
            break;
        case 7:
            pData++;
            m4f32 = pData->mParam;
            break;
        case 10:
            pData++;
            m4f03 = pData->mParam;
            mSel_num = 0;
            mSel_no = 0;
            m4f06 = 0;
            m4f0e = -1;
            mDisp_flag |= 8;
            mDisp_flag &= ~0x10;
            break;
        case 11:
            pData++;
            m4f03 = pData->mParam;
            pData++;
            mSel_num = 0;
            mSel_no = 0;
            m4f06 = 0;
            m4f0e = -1;
            mDisp_flag |= 8;
            mDisp_flag |= 0x10;
            m4f44 = pData->mParam;
            break;
        case 26:
            if ((mDisp_flag & 8) && mSel_num < 8) {
                mSel_no = mSel_num;
            }
        case 12:
            pData++;
            if ((mDisp_flag & 8) && mSel_num < 8) {
                mSel[mSel_num].mType = 12;
                mSel[mSel_num].mNum = 0;
                mSel[mSel_num].mParam = pData->mParam;
                mSel[mSel_num].mX = m4f2c;
                mSel[mSel_num].mY = m4f2e;
                mSel_num++;
            }
            break;
        case 13:
            mDisp_flag &= ~8;
            ret = 1;
            m4efd = 9;
            m4efe = 0;
            m4f60 = 0;
            break;
        case 14:
            pData++;
            m4f28 = m4f2c = pData->mParam;
            pData++;
            m4f2a = m4f2e = pData->mParam;
            mDisp_flag |= 0x1000;
            break;
        case 15:
            m4efd = 7;
            pData++;
            m4efe = 0;
            ret = 1;
            m4f60 = 0;
            break;
        case 16:
            m4f2a = m4f2e = DAT_00551404 != 1 ? 372 : 388;
            mDisp_flag |= 2;
            mDisp_flag |= 4;
            mDisp_flag |= 0x200;
            mDisp_flag &= ~0x60;
            m4f5c &= ~0xf00;
            m4f38 = 8;
            m4f3a = 8;
            mFlag &= ~4;
            break;
        case 17:
            m4f5c &= ~0xf00;
            pData++;
            m4f5c |= (pData->mParam & 0xf) << 8;
            break;
        case 18:
            pData++;
            m4f38 = pData->mParam & 0x1f;
            pData++;
            m4f3a = pData->mParam & 0x1f;
            break;
        case 19:
            mDisp_flag |= 1;
            mpCenter = &mpFont[mFont_num];
            break;
        case 20:
            m4f5c |= 0x8000;
            break;
        case 21:
            m4f5c |= 0x4000;
            break;
        case 22:
            m4f5c &= ~0xc000;
            break;
        case 23:
            pData++;
            m4f24 = pData->mParam;
            m4f26 = pData->mParam;
            break;
        case 24:
            pData++;
            m4f20 = pData->mParam;
            break;
        case 25:
            pData++;
            if (pData->mParam) {
                mFlag |= 4;
            } else {
                mFlag &= ~4;
            }
            break;
        case 27:
            pData++;
            if (pData->mParam) {
                mDisp_flag |= 0x60;
            } else {
                mDisp_flag &= ~0x60;
            }
            break;
        case 28:
            ret = 1;
            mDisp_flag |= 0x80;
            m4f76 = m4f2c;
            m4f78 = m4f2e;
            m4f7a = m4f38;
            m4f7c = m4f3a;
            m4f38 >>= 1;
            m4f3a >>= 1;
            pData++;
            m4f2c = m4f76 - pData->mParam * (pTi->mPitch * m4f7a >> 3);
            m4f2c -= (short)(m4f24 * pData->mParam >> 1);
            pData++;
            m4f2e = m4f78 - (pTi->mHeight * m4f7c >> 4);
            m4f7e = pData->mParam;
            m4f2c -= (short)(m4f7e * (pTi->mPitch * m4f38 >> 3));
            m4f2c -= (short)(m4f24 * m4f7e >> 1);
            m4f60 = 0;
            break;
        case 29: {
            unsigned char item_no;
            signed char item_num;
            pData++;
            item_no = pData->mParam;
            pData++;
            item_num = pData->mParam;
            if (item_num > 0) {
                item_add((classSCENARIO *)&DAT_00551c00, SCE_NO, item_no, item_num);
                Item_mess_queue(item_no, item_num, 0);
            } else if (item_num < 0) {
                item_sub_abs(item_no, item_num);
            }
            break;
        }
        case 30: {
            pData++;
            if ((short)pData->mParam > 0) {
                gold_add(SCE_NO, (short)pData->mParam);
            } else if ((short)pData->mParam < 0) {
                gold_sub(SCE_NO, pData->mParam);
            }
            break;
        }
        case 31: {
            unsigned char cnt_no;
            unsigned char cnt_num;
            pData++;
            cnt_no = pData->mParam;
            pData++;
            cnt_num = pData->mParam;
            if (cnt_no < 32 && cnt_no < 32U) {
                DAT_00551c00.mCnt[cnt_no] = cnt_num;
            }
            break;
        }
        case 32: {
            unsigned char cnt_no;
            unsigned char cnt_num;
            pData++;
            cnt_no = pData->mParam;
            pData++;
            cnt_num = pData->mParam;
            if (cnt_no < 32 && cnt_no < 32U) {
                if (DAT_00551c00.mCnt[cnt_no] < 255 - cnt_num) {
                    DAT_00551c00.mCnt[cnt_no] += cnt_num;
                }
            }
            break;
        }
        case 33: {
            unsigned char cnt_no;
            unsigned char cnt_num;
            pData++;
            cnt_no = pData->mParam;
            pData++;
            cnt_num = pData->mParam;
            if (cnt_no < 32 && cnt_no < 32U) {
                if (DAT_00551c00.mCnt[cnt_no] >= cnt_num) {
                    DAT_00551c00.mCnt[cnt_no] -= cnt_num;
                }
            }
            break;
        }
        case 34: {
            unsigned char cnt_no;
            unsigned char cnt_num;
            pData++;
            cnt_no = pData->mParam;
            pData++;
            cnt_num = pData->mParam;
            if (cnt_num == DAT_00551c00.mCnt[cnt_no]) {
                break;
            }
            SKIP_TO(35);
            goto next;
        }
        case 36: {
            unsigned short sce_min;
            unsigned short sce_max;
            pData++;
            sce_min = pData->mParam;
            pData++;
            sce_max = pData->mParam;
            if (DAT_00551c00.mSce_no >= sce_min && sce_max >= DAT_00551c00.mSce_no) {
                break;
            }
            SKIP_TO(37);
            goto next;
        }
        case 38:
            if (DAT_004be338 == (unsigned char)pData[1].mParam) {
                pData += 2;
                if (!tutorial_only_check(this, pData->mParam, mList_no)) {
                    set(this, pData->mParam, mList_no, 0);
                    pData = mpQueue_out->mpData;
                    mpNow_data = pData;
                    goto next;
                }
            } else {
                pData += 2;
            }
            break;
        case 39:
            if (DAT_004be338 == (unsigned char)pData[1].mParam) {
                pData += 2;
                if (!tutorial_only_check(this, pData->mParam, mList_no)) {
                    set(this, pData->mParam, mList_no, 0);
                    pData = mpQueue_out->mpData;
                    mpNow_data = pData;
                    goto next;
                }
            } else {
                pData += 2;
            }
            break;
        case 40:
            pData++;
            if (!pData->mParam) {
                mDisp_flag &= ~0x100;
                m4f82 = 0;
                m4f07 = 0;
            } else {
                mDisp_flag |= 0x100;
                m4f07 = 2;
                if (DAT_00551402 == 1) {
                    m4f82 = pData->mParam * 6;
                } else {
                    m4f82 = pData->mParam * 5;
                }
            }
            break;
        case 41:
            pData++;
            if (pData->mParam) {
                mDisp_flag |= 0x40;
            } else {
                mDisp_flag &= ~0x40;
            }
            break;
        case 42:
            if (pData[1].mParam) {
                DAT_004ea16c |= 0x20000;
            } else {
                DAT_004ea16c &= ~0x20000;
            }
            pData += 2;
            if (pData->mParam) {
                DAT_004ea16c |= 0x10000;
            } else {
                DAT_004ea16c &= ~0x10000;
            }
            break;
        case 43:
            pData++;
            if ((short)pData->mParam == -1) {
                m4f16 = 256;
            } else {
                m4f16 = pData->mParam;
            }
            break;
        case 44:
            pData++;
            mess_voice_call(pData->mParam);
            break;
        case 45:
            pData++;
            if (!tutorial_only_check(this, pData->mParam, mList_no)) {
                set(this, pData->mParam, mList_no, 0);
                pData = mpQueue_out->mpData;
                mpNow_data = pData;
                goto next;
            }
            break;
        case 46: {
            int ii;
            short wep;
            wep = (unsigned char)pData[1].mParam;
            pData += 2;
            for (ii = 0; ii < 13; ii++) {
                if (DAT_004be200.mWep[ii].mId == wep && !tutorial_only_check(this, pData->mParam, mList_no)) {
                    set(this, pData->mParam, mList_no, 0);
                    pData = mpQueue_out->mpData;
                    mpNow_data = pData;
                    goto next;
                }
            }
            break;
        }
        case 47:
            pData++;
            if (pData->mParam) {
                mDisp_flag |= 0x200;
            } else {
                mDisp_flag &= ~0x200;
            }
            break;
        case 48:
            pData++;
            queue(this, pData->mParam, 255, 0);
            break;
        case 49:
            pData++;
            mFlag |= 0x10;
            break;
        case 50:
        case 51:
            pData++;
            font_prim_move_sub(this, pData, mpQueue_out->mList_no);
            break;
        case 52:
            pData++;
            if (pData->mParam) {
                mDisp_flag |= 1;
                mpCenter = &mpFont[mFont_num];
            } else {
                mDisp_flag &= ~1;
            }
            break;
        case 53:
            pData++;
            mess_se_call(pData->mParam);
            break;
        case 54:
            if (DAT_00551412) {
                break;
            }
            SKIP_TO(55);
            goto next;
        case 56:
            if (item_check((classSCENARIO *)&DAT_00551c00, SCE_NO, (unsigned char)pData[1].mParam)) {
                pData += 2;
                if (!tutorial_only_check(this, pData->mParam, mList_no)) {
                    set(this, pData->mParam, mList_no, 0);
                    pData = mpQueue_out->mpData;
                    mpNow_data = pData;
                    goto next;
                }
            } else {
                pData += 2;
            }
            break;
        case 57:
            pData++;
            if (pData->mParam) {
                m4f5c |= 0x2000;
            } else {
                m4f5c &= ~0x2000;
            }
            break;
        case 58:
            if (pData->mParam) {
                mDisp_flag |= 0x800;
            } else {
                mDisp_flag &= ~0x800;
            }
            break;
        case 60:
            if ((mDisp_flag & 8) && mSel_num < 8) {
                mSel_no = mSel_num;
            }
        case 59:
            if ((mDisp_flag & 8) && mSel_num < 8) {
                mSel[mSel_num].mType = 59;
                mSel[mSel_num].mNum = spbg_letter_num_get(this, pData + 3);
                if (!mSel[mSel_num].mNum) {
                    mSel[mSel_num].mNum = pData[2].mParam;
                }
                mSel[mSel_num].mParam = pData[1].mParam;
                mSel[mSel_num].mX = m4f2c;
                mSel[mSel_num].mY = m4f2e - 2;
                m4f06 = mSel[mSel_num].mNum;
                mSel_num++;
            }
            pData += 2;
            break;
        case 61:
            pData++;
            break;
        case 62:
            if ((short)pData[1].mParam < m4f86) {
                m4f86 = pData[1].mParam;
            }
            if (m4f8a < (short)pData[1].mParam) {
                m4f8a = pData[1].mParam;
            }
            if ((short)pData[2].mParam < m4f88) {
                m4f88 = pData[2].mParam;
            }
            if (m4f8c < (short)pData[2].mParam) {
                m4f8c = pData[2].mParam;
            }
            pData += 2;
            break;
        case 63:
            pData++;
            mess_stream_call(pData->mParam);
            break;
        case 35:
        case 37:
        case 55:
        case 64:
        case 66:
            break;
        case 65: {
            unsigned short btl_min;
            unsigned short btl_max;
            unsigned short bits;
            unsigned short num = 0;
            for (bits = DAT_00551c00.mBtl_flag; bits != 0; bits >>= 1) {
                if (bits & 1) {
                    num++;
                }
            }
            pData++;
            btl_min = pData->mParam;
            pData++;
            btl_max = pData->mParam;
            if (num >= btl_min && btl_max >= num) {
                break;
            }
            SKIP_TO(66);
            goto next;
        }
        }
        pData++;
    next:;
    } while ((pData->mFlag & 4) && ret == 0);
    if (!ret && m4f60 < 0) {
        m4f60 = 0;
    }
    return pData;
}

#endif
