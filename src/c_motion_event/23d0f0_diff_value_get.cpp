// Recovered from c_motion_event.cpp: diff_value_get at 0x23d0f0, 580 bytes.
// big10 clean C

#ifndef RECOVERED_DIFF_VALUE_GET_CPP
#define RECOVERED_DIFF_VALUE_GET_CPP

// classMOTION_EVENT::diff_value_get  0x23d0f0  (580 bytes)
// from c_motion_event.cpp.  Reads three packed motion deltas from *pData
// (one byte, or two when bit 7 is set; bit 6 is the sign; a zero two-byte
// delta means a raw float follows) and applies them to value[0..2]:
// angles wrap into (-PI, PI); with cap_move_flag bit 1 a raw float gets
// the matching base offset added.

class classMOTION_EVENT {
public:
    unsigned char _pad_0[0x1c8];
    float mOffset[3];               // +0x1c8
    void diff_value_get(float *value, unsigned char **pData, unsigned char cap_move_flag, float rev_value);
};

static inline unsigned char get8(unsigned char **p) { unsigned char c = **p; (*p)++; return c; }

void classMOTION_EVENT::diff_value_get(float *value, unsigned char **pData, unsigned char cap_move_flag, float rev_value)
{
    int i;
    unsigned char work8;
    short work16;
    unsigned int work32;
    unsigned char minus_flg;
    unsigned char double_flg;
    unsigned char read_float_flag;

    for (i = 0; i < 3; value++, i++) {
        if (!(cap_move_flag & 1)) {
            work8 = get8(pData);
            minus_flg = (work8 & 0x40) != 0;
            if (work8 & 0x80) {
                work16 = (work8 & ~0xc0) << 8;
                work16 |= **pData;
                double_flg = 1;
                (*pData)++;
            } else {
                double_flg = 0;
                work16 = work8 & ~0xc0;
            }
            if (minus_flg)
                work16 = -work16;
            read_float_flag = 0;
            if (double_flg && work16 == 0)
                read_float_flag = 1;
        }
        if ((cap_move_flag & 1) || read_float_flag) {
            work32 = get8(pData);
            work32 |= get8(pData) << 8;
            work32 |= get8(pData) << 16;
            work32 |= get8(pData) << 24;
            *value = *(float *)&work32;
            if (cap_move_flag & 2)
                *value += mOffset[i];
        } else if (cap_move_flag & 4) {
            *value += work16 * rev_value;
            while (*value >= 3.1415927f)
                *value -= 6.2831855f;
            while (*value <= -3.1415927f)
                *value += 6.2831855f;
        } else {
            *value += work16 * rev_value;
        }
    }
}

#endif
