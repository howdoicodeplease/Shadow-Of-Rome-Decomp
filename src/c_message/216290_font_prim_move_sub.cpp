// Recovered from c_message.cpp: font_prim_move_sub at 0x216290, 1864 bytes.
// classMESSAGE::font_prim_move_sub; mangled centering defsym; inline zoom getters; f/g step flag; h reused as y end

// Recovered from c_message.cpp: font_prim_move_sub at 0x216290, 1864 bytes.
// classMESSAGE::font_prim_move_sub: queue one glyph (or button code) as a
// font primitive, advance the pen and update the message extents.

#ifndef RECOVERED_FONT_PRIM_MOVE_SUB_CPP
#define RECOVERED_FONT_PRIM_MOVE_SUB_CPP

class classANM_SPR;
class classTEX_HANDLE;
class QWORD;

class tagMOJIDATAINFO {
public:
    char mCharCode[2];
    unsigned short mVramCode;
    unsigned char mSpacing;
    unsigned char mFlag;
};

class FONT_PRIM_INFO {
public:
    unsigned int flag;
    unsigned char alpha;
    unsigned char byte_num;
    unsigned char list_no;
    unsigned char code;
    unsigned short u0;
    unsigned short v0;
    unsigned short x0;
    unsigned short y0;
    unsigned int z0;
    unsigned short ofs_x;
    unsigned short ofs_y;
};

class MESS_INFO {
public:
    short mess_id;
    unsigned char list_no;
    unsigned char flag;
    tagMOJIDATAINFO *pMess;
};

class PRINT_INFO {
public:
    unsigned char list_no;
    unsigned char print_alpha;
    unsigned char pad[2];
    short print_pos_x;
    short print_pos_y;
    unsigned int print_pos_z;
    unsigned int print_flag;
    tagMOJIDATAINFO *pMess;
    tagMOJIDATAINFO *pMess_link;
};

class tagMESS_TEX_INFO {
public:
    classTEX_HANDLE *(mpMess_tex_handle[4]);
    short mFont_width;
    short mFont_height;
    unsigned int mChar_num_per_width;
    unsigned int mChar_num_per_height;
    unsigned int mChar_num_per_page;
    unsigned int mOverlay_num;
};

class classMESSDATA {
public:
    tagMOJIDATAINFO *mpMes_data;
    tagMOJIDATAINFO *mppMess_list;
    unsigned int mMess_num;
    unsigned int mData_size;
    tagMESS_TEX_INFO mTex_info;
};

class MESS_SEL_INFO {
public:
    unsigned char kind;
    unsigned char length;
    unsigned short bgcolor;
    short pos_x;
    short pos_y;
    short end_x;
    short end_y;
    short mess_no;
    unsigned short pad;
};

class classMESSAGE {
public:
    classANM_SPR *mpAnm_spr;
    QWORD *mpPacket;
    classTEX_HANDLE *(mpMess_tex_handle[4]);
    FONT_PRIM_INFO mFont_prim_info[680];
    MESS_INFO mQueue_ring_buff[16];
    PRINT_INFO mPrint_buff[128];
    MESS_INFO mMess_info_old;
    FONT_PRIM_INFO *mpFont_prim_info;
    classMESSDATA mData[10];
    MESS_INFO *mpQueue_top;
    MESS_INFO *mpQueue_end;
    FONT_PRIM_INFO *mpCenter_stt_prim;
    tagMOJIDATAINFO *mpNow_mess_data;
    MESS_SEL_INFO mSel_info[8];
    unsigned char mCurrent_list_no;
    unsigned char mMess_rno_0;
    unsigned char mMess_rno_1;
    unsigned char mDef_disp_alpha;
    unsigned char mDisp_alpha;
    unsigned char mDef_status;
    unsigned char mStatus;
    unsigned char mSelect_kind;
    unsigned char mSelect_num;
    unsigned char mNow_select_no;
    unsigned char mSelect_bg_cnt;
    unsigned char mFade_in_out_flag;
    unsigned char mWin_disp_flag;
    unsigned char _pad1_1[1];
    unsigned short mSelect_bg_color;
    unsigned short mDef_select_bg_color;
    short mSelResult;
    short mSelResult_keep;
    short mQueue_num;
    short mFont_prim_info_num;
    short mDef_line_center;
    short mDef_line_span;
    short mDef_letter_span[2];
    short mLine_center;
    short mLine_span;
    short mLine_num;
    short mLetter_span[2];
    short mDef_font_pos_x;
    short mDef_font_pos_y;
    short mFont_pos_x;
    short mFont_pos_y;
    short mDef_disp_speed;
    short mDisp_speed;
    short mDef_font_zoom_x;
    short mDef_font_zoom_y;
    short mFont_zoom_x;
    short mFont_zoom_y;
    short mMess_pos_x_min;
    short mMess_pos_x_max;
    short mMess_pos_y_min;
    short mMess_pos_y_max;
    short mSel_cancel_mess_no;
    short mCenter_ofs_x;
    short mCenter_ofs_y;
    short mMess_center_x;
    short mMess_center_y;
    short mMess_ofs_x;
    short mMess_ofs_y;
    unsigned short mDef_command_flag;
    unsigned short mCommand_flag;
    unsigned char _pad2_2[2];
    int mDef_font_style;
    int mFont_style;
    int mMess_timer;
    int mPushkey_timer;
    unsigned int mWait_key;
    unsigned int mWait_key_com;
    short mPrint_pos_x;
    short mPrint_pos_y;
    unsigned short mPrint_data_num;
    short mRuby_back_pos_x;
    short mRuby_back_pos_y;
    short mRuby_back_font_zoom_x;
    short mRuby_back_font_zoom_y;
    short mRuby_count;
    short mFade_timer;
    short mDef_fade_timer;
    short mWindow_rno;
    short mWindow_x_min;
    short mWindow_y_min;
    short mWindow_x_max;
    short mWindow_y_max;
    short mPrint_connect_x;
    short mPrint_connect_y;
    short mPrint_sub_pos_x_min;
    short mPrint_sub_pos_x_max;
    short mPrint_sub_pos_y_min;
    short mPrint_sub_pos_y_max;
    unsigned char _pad3_2[2];


    tagMOJIDATAINFO * font_prim_move_sub(tagMOJIDATAINFO * pData, unsigned char list_no);
    FONT_PRIM_INFO * centering(FONT_PRIM_INFO * pStt, FONT_PRIM_INFO * pEnd);
    unsigned char byte_get(tagMOJIDATAINFO * p) { if (p->mFlag & 2) { return 1; } return 2; }
    int zoom_x_get(unsigned char moji_byte) { return moji_byte == 1 ? mFont_zoom_x + 1 : mFont_zoom_x; }
    int zoom_y_get(unsigned char moji_byte) { return moji_byte == 1 ? mFont_zoom_y + 1 : mFont_zoom_y; }
};

tagMOJIDATAINFO * classMESSAGE::font_prim_move_sub(tagMOJIDATAINFO * pData, unsigned char list_no)
{
    FONT_PRIM_INFO * pFpi;
    unsigned short U0;
    unsigned short V0;
    unsigned char moji_byte;
    unsigned short tex_page;
    unsigned int fontId;
    short moji_width;
    tagMESS_TEX_INFO * pTi;
    unsigned short ov;
    short w;
    short h;
    short x1;
    short y0;
    int zx;
    int zy;
    unsigned int f;
    unsigned int g;

    moji_byte = 0;
    pTi = &mData[list_no].mTex_info;
    if (mCommand_flag & 0x100) {
        mDisp_alpha = mDef_disp_alpha * mFade_timer / mDef_fade_timer;
    } else {
        mDisp_alpha = mDef_disp_alpha;
    }
    if (pData) {
        pFpi = &mpFont_prim_info[mFont_prim_info_num];
        if (!(pData->mFlag & 4)) {
            if (pData->mFlag & 2) {
                moji_byte = 1;
            } else {
                moji_byte = 2;
            }
            tex_page = pData->mVramCode / pTi->mChar_num_per_page;
            fontId = pData->mVramCode % pTi->mChar_num_per_page;
            U0 = pTi->mFont_width * (fontId % pTi->mChar_num_per_width);
            V0 = pTi->mFont_height * (fontId / pTi->mChar_num_per_width);
            ov = fontId / (pTi->mChar_num_per_page / pTi->mOverlay_num);
            V0 -= (unsigned short)(ov * (pTi->mChar_num_per_height * pTi->mFont_height));
            if (mFont_prim_info_num < 680) {
                zx = zoom_x_get(moji_byte);
                zy = zoom_y_get(moji_byte);
                f = mFont_style | ((tex_page << 20) | (ov << 16));
                g = f | (zy << 4);
                pFpi->flag = g | zx;
                pFpi->alpha = mDisp_alpha;
                pFpi->byte_num = moji_byte;
                pFpi->u0 = U0;
                pFpi->v0 = V0;
                pFpi->x0 = mFont_pos_x;
                pFpi->y0 = mFont_pos_y;
                pFpi->z0 = 0xfffffc;
                pFpi->ofs_x = 0;
                pFpi->ofs_y = 0;
                pFpi->list_no = list_no;
                if (mSelect_bg_cnt) {
                    if (mSelect_num > 0) {
                        mSel_info[mSelect_num - 1].end_x = mFont_pos_x + (short)(mLetter_span[moji_byte == 1 ? 1 : 0] + ((pData->mSpacing * ((pTi->mFont_width * moji_byte * zoom_x_get(moji_byte)) >> 3)) >> 7));
                        mSel_info[mSelect_num - 1].end_y = mFont_pos_y + ((pTi->mFont_height * zoom_y_get(moji_byte)) >> 3) + 2;
                    }
                    mSelect_bg_cnt--;
                    if ((mCommand_flag & 1) && mSelect_bg_cnt == 0) {
                        w = mSel_info[mSelect_num - 1].end_x - mSel_info[mSelect_num - 1].pos_x;
                        mSel_info[mSelect_num - 1].pos_x = mLine_center - (w >> 1) - 4;
                        mSel_info[mSelect_num - 1].end_x = mLine_center + (w >> 1);
                    }
                }
                mFont_prim_info_num++;
            }
            moji_width = mLetter_span[moji_byte == 1 ? 1 : 0] + ((pData->mSpacing * ((pTi->mFont_width * moji_byte * zoom_x_get(moji_byte)) >> 3)) >> 7);
            pData++;
        } else {
            switch (pData->mCharCode[0]) {
            case 50:
            case 51:
                pFpi->flag = mFont_style | (zoom_y_get(moji_byte) << 4) | zoom_x_get(moji_byte);
                pFpi->alpha = mDisp_alpha;
                pFpi->byte_num = 129;
                pFpi->code = pData->mCharCode[0];
                pFpi->x0 = mFont_pos_x;
                pFpi->y0 = mFont_pos_y;
                pFpi->z0 = 0xfffffc;
                pFpi->ofs_x = 0;
                pFpi->ofs_y = 0;
                pFpi->list_no = list_no;
                pFpi->v0 = pData->mVramCode;
                if (mSelect_bg_cnt) {
                    mSelect_bg_cnt--;
                    if (mSelect_num > 0) {
                        mSel_info[mSelect_num - 1].end_x = mFont_pos_x;
                        mSel_info[mSelect_num - 1].end_y = mFont_pos_y;
                    }
                }
                mFont_prim_info_num++;
                moji_byte = 0;
                pData++;
                mFont_pos_x += (short)(mLetter_span[0] + 24);
                goto tail;
            default:
                return pData;
            }
        }
        if (mCommand_flag & 0x80) {
            mFont_pos_x += (short)(moji_width >> 1);
            mRuby_count--;
            if (mRuby_count <= 0) {
                mCommand_flag &= ~0x80;
                mFont_pos_x = mRuby_back_pos_x;
                mFont_pos_y = mRuby_back_pos_y;
                mFont_zoom_x = mRuby_back_font_zoom_x;
                mFont_zoom_y = mRuby_back_font_zoom_y;
            }
        } else {
            mFont_pos_x += moji_width;
            if (mFont_style & 0x8000) {
                mFont_pos_x += (short)((pTi->mFont_height * zoom_y_get(moji_byte)) >> 7);
            }
            if (mFont_style & 0x4000) {
                mFont_pos_x += (short)((pTi->mFont_width * moji_byte * zoom_x_get(moji_byte)) >> 7);
            }
        }
    }
tail:
    h = (pTi->mFont_height * zoom_y_get(moji_byte)) >> 3;
    w = (pTi->mFont_width * zoom_x_get(moji_byte)) >> 3;
    x1 = mFont_pos_x + w;
    y0 = mFont_pos_y;
    if (mFont_pos_x < mMess_pos_x_min) {
        mMess_pos_x_min = mFont_pos_x;
    }
    if (mMess_pos_x_max < x1) {
        mMess_pos_x_max = x1;
    }
    h = y0 + h;
    if (y0 < mMess_pos_y_min) {
        mMess_pos_y_min = y0;
    }
    if (mMess_pos_y_max < h) {
        mMess_pos_y_max = h;
    }
    mMess_center_x = (mMess_pos_x_min + mMess_pos_x_max) >> 1;
    mMess_center_y = (mMess_pos_y_min + mMess_pos_y_max) >> 1;
    if (mCommand_flag & 1) {
        centering(mpCenter_stt_prim, &mpFont_prim_info[mFont_prim_info_num] - 1);
    }
    return pData;
}

#endif
