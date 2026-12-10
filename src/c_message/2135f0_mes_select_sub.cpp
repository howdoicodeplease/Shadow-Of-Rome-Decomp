// Recovered from c_message.cpp: mes_select_sub at 0x2135f0, 1012 bytes.
// big10 clean C

#ifndef RECOVERED_MES_SELECT_SUB_CPP
#define RECOVERED_MES_SELECT_SUB_CPP

// classMESSAGE::mes_select_sub at 0x2135f0 (c_message.cpp). Moves the
// choice cursor: finds the next and the previous choice, works out which
// pad direction points at each one from their screen positions (centre of
// the box for a letter-grid choice), and on a matching press steps there
// with the cursor sound.

struct SEL_INFO {
    unsigned char mType;            // +0x0
    unsigned char mNum;             // +0x1
    unsigned char _pad_2[2];
    short mX;                       // +0x4
    short mY;                       // +0x6
    short mX2;                      // +0x8
    short mY2;                      // +0xa
    unsigned short mParam;          // +0xc
    unsigned char _pad_e[2];
};

class classMESSAGE {
public:
    unsigned char _pad_0[0x4e7c];
    SEL_INFO mSel[8];               // +0x4e7c
    unsigned char _pad_4efc[8];
    unsigned char mSel_num;         // +0x4f04
    unsigned char mSel_no;          // +0x4f05
    unsigned char mes_select_sub(unsigned char now_no, unsigned int pad);
};

extern "C" void mess_se_call(unsigned short);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned char classMESSAGE::mes_select_sub(unsigned char now_no, unsigned int pad)
{
    unsigned int ret;
    unsigned int next_key;
    unsigned int prev_key;
    short pos_x_d;
    short pos_y_d;
    short pos_x0;
    short pos_y0;
    short pos_x1;
    short pos_y1;
    unsigned char next_no;
    unsigned char prev_no;

    ret = now_no;
    if (mSel_num > 1 && pad != 0) {

        next_no = now_no < mSel_num - 1 ? (unsigned char)(now_no + 1) : 0;
        pos_x0 = mSel[now_no].mX;
        pos_y0 = mSel[now_no].mY;
        pos_x1 = mSel[next_no].mX;
        pos_y1 = mSel[next_no].mY;
        pos_x_d = pos_x1 - pos_x0;
        pos_y_d = pos_y1 - pos_y0;
        if (mSel[now_no].mType == 59 && ABS(pos_x_d) > ABS(pos_y_d)) {
            pos_x0 += (short)((mSel[now_no].mX2 - mSel[now_no].mX) >> 1);
            pos_y0 += (short)((mSel[now_no].mY2 - mSel[now_no].mY) >> 1);
            pos_x1 += (short)((mSel[next_no].mX2 - mSel[next_no].mX) >> 1);
            pos_y1 += (short)((mSel[next_no].mY2 - mSel[next_no].mY) >> 1);
            pos_x_d = pos_x1 - pos_x0;
            pos_y_d = pos_y1 - pos_y0;
        }
        if (next_no == 0) {
            pos_x_d *= -1;
            pos_y_d *= -1;
        }
        if (ABS(pos_x_d) > ABS(pos_y_d)) {
            if (pos_x_d > 0) {
                next_key = 4;
            } else {
                next_key = 8;
            }
        } else {
            if (pos_y_d > 0) {
                next_key = 16;
            } else {
                next_key = 32;
            }
        }

        prev_no = now_no > 0 ? (unsigned char)(now_no - 1) : (unsigned char)(mSel_num - 1);
        pos_x0 = mSel[now_no].mX;
        pos_y0 = mSel[now_no].mY;
        pos_x1 = mSel[prev_no].mX;
        pos_y1 = mSel[prev_no].mY;
        pos_x_d = pos_x1 - pos_x0;
        pos_y_d = pos_y1 - pos_y0;
        if (mSel[now_no].mType == 59 && ABS(pos_x_d) > ABS(pos_y_d)) {
            pos_x0 += (short)((mSel[now_no].mX2 - mSel[now_no].mX) >> 1);
            pos_y0 += (short)((mSel[now_no].mY2 - mSel[now_no].mY) >> 1);
            pos_x1 += (short)((mSel[prev_no].mX2 - mSel[prev_no].mX) >> 1);
            pos_y1 += (short)((mSel[prev_no].mY2 - mSel[prev_no].mY) >> 1);
            pos_x_d = pos_x1 - pos_x0;
            pos_y_d = pos_y1 - pos_y0;
        }
        if (prev_no == mSel_num - 1) {
            pos_x_d *= -1;
            pos_y_d *= -1;
        }
        if (ABS(pos_x_d) > ABS(pos_y_d)) {
            if (pos_x_d > 0) {
                prev_key = 4;
            } else {
                prev_key = 8;
            }
        } else {
            if (pos_y_d > 0) {
                prev_key = 16;
            } else {
                prev_key = 32;
            }
        }

        if (pad & next_key) {
            ret = next_no;
            mess_se_call(2);
        } else if (pad & prev_key) {
            ret = prev_no;
            mess_se_call(2);
        }
    }
    return ret;
}

#endif
