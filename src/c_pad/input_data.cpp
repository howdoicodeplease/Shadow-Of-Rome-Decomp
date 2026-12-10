#ifndef RECOVERED_C_PAD_INPUT_DATA_CPP
#define RECOVERED_C_PAD_INPUT_DATA_CPP

// Recovered from c_pad.cpp: classPAD::input_data at 0x12c830, 392 bytes.
// Increments/decrements now_num while up_key/down_key are held, then wraps
// or clamps it to [num_min, num_max]:
//   underflow: flag&2 -> num_min; flag&0x10 -> num_max + (now - num_min);
//              else -> num_max
//   overflow : flag&2 -> num_max; flag&0x10 -> num_min + (now - num_max - 1);
//              else -> num_min
// The key word comes from the virtual pad work at +0xeec (60-byte stride):
// flag bit 0 selects PAD_DATA (raw) or PAD_CUSTOM (mapped), and flag bits
// 2..3 select On (8), Trg (4) or Rep (0).  Both classes keep Rep at +0xc /
// +0x10 respectively, so a value of 0xc in the masked field means neither
// branch assigns key_ck -- the compares reproduce that skip.
//
// The source must index mPad_work_virtual[pad_id] directly in each arm.  A
// shared pointer local makes MWCC CSE the pad_id*60 computation; retail
// re-materialises it in each branch delay slot.

class PAD_DATA {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Chg;
    unsigned int Rep;
    unsigned char Rx, Ry, Lx, Ly, Lr, Ll, Lu, Ld;
    unsigned char Ru, Rr, Rd, Rl, L1, R1, L2, R2;
};

class PAD_CUSTOM {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Rep;
    unsigned int Chg;
};

class VIRTUAL_PAD_WORK {
public:
    PAD_DATA Data;
    PAD_CUSTOM Custom;
    unsigned int Original_pad_no;
};

class PAD_WORK {
public:
    unsigned char Info[0x1c];
    unsigned char Repeat[0x1c];
    unsigned char Vib[0xc0 - 0x38];
    PAD_DATA Data;
    unsigned char Custom[0xf8 - 0xe4];
    unsigned char Custom_info[0x1fc - 0xf8];
};

class classPAD {
public:
    unsigned char mPad_dma_buff[0x500];
    PAD_WORK mPad_work[5];
    VIRTUAL_PAD_WORK mPad_work_virtual[16];

    int input_data(int now_num, unsigned int up_key, unsigned int down_key,
                   int num_max, int num_min, int add_num,
                   unsigned char flag, unsigned int pad_id);
};

int classPAD::input_data(int now_num, unsigned int up_key,
                         unsigned int down_key, int num_max, int num_min,
                         int add_num, unsigned char flag, unsigned int pad_id)
{
    unsigned int key_ck;
    if (flag & 1) {
        if ((flag & 0xc) == 8)
            key_ck = mPad_work_virtual[pad_id].Data.On;
        else if ((flag & 0xc) == 4)
            key_ck = mPad_work_virtual[pad_id].Data.Trg;
        else if ((flag & 0xc) == 0)
            key_ck = mPad_work_virtual[pad_id].Data.Rep;
    } else {
        if ((flag & 0xc) == 8)
            key_ck = mPad_work_virtual[pad_id].Custom.On;
        else if ((flag & 0xc) == 4)
            key_ck = mPad_work_virtual[pad_id].Custom.Trg;
        else if ((flag & 0xc) == 0)
            key_ck = mPad_work_virtual[pad_id].Custom.Rep;
    }
    if (key_ck & up_key)
        now_num += add_num;
    if (key_ck & down_key)
        now_num -= add_num;
    if (now_num < num_min) {
        if (flag & 2)
            now_num = num_min;
        else if (flag & 0x10)
            now_num = num_max + (now_num - num_min);
        else
            now_num = num_max;
    } else if (num_max < now_num) {
        if (flag & 2)
            now_num = num_max;
        else if (flag & 0x10)
            now_num = num_min + (now_num - num_max - 1);
        else
            now_num = num_min;
    }
    return now_num;
}

#endif
